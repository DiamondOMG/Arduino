#include "power_module.h"
#include "config.h"
#include <Arduino.h>

void pvdSetup() {
  __HAL_RCC_PWR_CLK_ENABLE();

  PWR_PVDTypeDef pvdConfig;
  pvdConfig.PVDLevel = PVD_LEVEL;
  pvdConfig.Mode = PWR_PVD_MODE_IT_FALLING; // interrupt เมื่อ VDD ตกต่ำกว่า threshold
  HAL_PWR_ConfigPVD(&pvdConfig);
  HAL_PWR_EnablePVD();

  HAL_NVIC_SetPriority(PVD_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(PVD_IRQn);
}

void enterStandby() {
  digitalWrite(PUMP_PIN, LOW); // ปิดปั๊มก่อน standby
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU | PWR_FLAG_SB);
  HAL_PWR_EnterSTANDBYMode();
}

// PVD interrupt handler — override weak symbol จาก startup
extern "C" void PVD_IRQHandler(void) {
  HAL_PWR_PVD_IRQHandler();
}

// HAL callback เมื่อ PVD ตรวจจับแรงดันตก
extern "C" void HAL_PWR_PVDCallback(void) {
  enterStandby();
}
