#include "storage.h"

#include <string.h>

#include "board_config.h"

// STM32F0 HAL (for flash erase/program)
#include "stm32f0xx_hal.h"

namespace {

static const uint32_t PAGE_SIZE = FLASH_PAGE_SIZE;
static const uint32_t STORAGE_PAGE_COUNT = REMOTE_COUNT;
static const uint32_t STORAGE_BASE_ADDR =
    FLASH_BASE + FLASH_TOTAL_BYTES - (STORAGE_PAGE_COUNT * PAGE_SIZE);
static const uint32_t HEADER_OFFSET = 0;

static const uint32_t COMMAND_BYTES = COMMAND_COUNT * sizeof(IrCommand);
static const uint32_t USED_BYTES_PAGE0 = EEPROM_HEADER_BYTES + COMMAND_BYTES;
static const uint32_t USED_BYTES_PAGE = COMMAND_BYTES;
static const uint32_t MAX_USED_BYTES =
    (USED_BYTES_PAGE0 > USED_BYTES_PAGE) ? USED_BYTES_PAGE0 : USED_BYTES_PAGE;

static uint8_t g_pageBuffer[MAX_USED_BYTES];

uint32_t pageBase(uint8_t remoteIndex) {
  return STORAGE_BASE_ADDR + (remoteIndex * PAGE_SIZE);
}

uint32_t commandOffset(uint8_t remoteIndex, uint8_t cmdIndex) {
  const uint32_t header = (remoteIndex == 0) ? EEPROM_HEADER_BYTES : 0;
  return header + (cmdIndex * sizeof(IrCommand));
}

uint32_t usedBytesForRemote(uint8_t remoteIndex) {
  return (remoteIndex == 0) ? USED_BYTES_PAGE0 : USED_BYTES_PAGE;
}

void flashUnlock() {
  HAL_FLASH_Unlock();
}

void flashLock() {
  HAL_FLASH_Lock();
}

bool flashErasePage(uint32_t pageAddress) {
  FLASH_EraseInitTypeDef erase = {};
  erase.TypeErase = FLASH_TYPEERASE_PAGES;
  erase.PageAddress = pageAddress;
  erase.NbPages = 1;

  uint32_t pageError = 0;
  return (HAL_FLASHEx_Erase(&erase, &pageError) == HAL_OK);
}

bool flashProgramWord(uint32_t address, uint32_t data) {
  return (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, address, data) == HAL_OK);
}

bool flashWritePage(uint32_t pageAddress, const uint8_t *data, uint32_t bytes) {
  const uint32_t aligned = (bytes + 3U) & ~3U;
  for (uint32_t offset = 0; offset < aligned; offset += 4) {
    uint32_t word = 0xFFFFFFFF;
    const uint32_t remaining = (offset >= bytes) ? 0U : (bytes - offset);
    if (remaining >= sizeof(word)) {
      memcpy(&word, data + offset, sizeof(word));
    } else if (remaining > 0) {
      memcpy(&word, data + offset, remaining);
    }
    if (!flashProgramWord(pageAddress + offset, word)) {
      return false;
    }
  }
  return true;
}

void flashReadPage(uint32_t pageAddress, uint8_t *out, uint32_t bytes) {
  memcpy(out, reinterpret_cast<const void *>(pageAddress), bytes);
}

uint16_t readMagic() {
  uint16_t magic = 0;
  memcpy(&magic, reinterpret_cast<const void *>(pageBase(0) + HEADER_OFFSET),
         sizeof(magic));
  return magic;
}

void writeHeader(uint8_t lastRemote) {
  uint32_t word = 0xFFFFFFFF;
  uint16_t magic = EEPROM_MAGIC;
  memcpy(&word, &magic, sizeof(magic));
  word |= (static_cast<uint32_t>(lastRemote) << 16);
  // top byte left as 0xFF (reserved)
  flashProgramWord(pageBase(0) + HEADER_OFFSET, word);
}

}  // namespace

void storageInit() {
  if (readMagic() == EEPROM_MAGIC) {
    return;
  }

  flashUnlock();
  for (uint8_t r = 0; r < REMOTE_COUNT; ++r) {
    flashErasePage(pageBase(r));
  }
  writeHeader(0);
  flashLock();
}

bool storageIsValid() {
  return readMagic() == EEPROM_MAGIC;
}

bool storageLoadCommand(uint8_t remoteIndex, uint8_t cmdIndex,
                        IrCommand &out) {
  if (remoteIndex >= REMOTE_COUNT || cmdIndex >= COMMAND_COUNT) {
    return false;
  }
  const uint32_t addr =
      pageBase(remoteIndex) + commandOffset(remoteIndex, cmdIndex);
  memcpy(&out, reinterpret_cast<const void *>(addr), sizeof(out));
  if (out.type == IR_CMD_DECODED) {
    return out.protocol != 0 && out.bits > 0;
  }
  if (out.type == IR_CMD_RAW) {
    return out.len > 0 && out.len <= RAW_MAX_LEN;
  }
  return false;
}

void storageSaveCommand(uint8_t remoteIndex, uint8_t cmdIndex,
                        const IrCommand &cmd) {
  if (remoteIndex >= REMOTE_COUNT || cmdIndex >= COMMAND_COUNT) {
    return;
  }

  const uint32_t base = pageBase(remoteIndex);
  const uint32_t used = usedBytesForRemote(remoteIndex);
  flashReadPage(base, g_pageBuffer, used);

  const uint32_t off = commandOffset(remoteIndex, cmdIndex);
  memcpy(g_pageBuffer + off, &cmd, sizeof(cmd));

  flashUnlock();
  if (flashErasePage(base)) {
    flashWritePage(base, g_pageBuffer, used);
  }
  flashLock();
}

uint8_t storageLoadLastRemote() {
  uint32_t word = 0xFFFFFFFF;
  memcpy(&word, reinterpret_cast<const void *>(pageBase(0) + HEADER_OFFSET),
         sizeof(word));
  uint8_t last = static_cast<uint8_t>((word >> 16) & 0xFF);
  if (last >= REMOTE_COUNT) {
    last = 0;
  }
  return last;
}

void storageSaveLastRemote(uint8_t remoteIndex) {
  if (remoteIndex >= REMOTE_COUNT) {
    return;
  }

  const uint32_t base = pageBase(0);
  const uint32_t used = usedBytesForRemote(0);
  flashReadPage(base, g_pageBuffer, used);

  uint32_t word = 0xFFFFFFFF;
  uint16_t magic = EEPROM_MAGIC;
  memcpy(&word, &magic, sizeof(magic));
  word |= (static_cast<uint32_t>(remoteIndex) << 16);
  memcpy(g_pageBuffer + HEADER_OFFSET, &word, sizeof(word));

  flashUnlock();
  if (flashErasePage(base)) {
    flashWritePage(base, g_pageBuffer, used);
  }
  flashLock();
}
