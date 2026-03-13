#include "app.h"

#include "board_config.h"
#include "buttons.h"
#include "ir_io.h"
#include "leds.h"
#include "storage.h"

enum AppState : uint8_t {
  STATE_IDLE = 0,
  STATE_LEARNING_WAIT_IR,
  STATE_LEARNING_WAIT_BUTTON
};

static AppState g_state = STATE_IDLE;
static uint8_t g_activeRemote = 0;
static uint32_t g_learningStartMs = 0;
static IrCommand g_pendingCmd = {};

static void enterIdle() {
  g_state = STATE_IDLE;
  ledsSetActive(g_activeRemote);
}

static void enterLearningWaitIr() {
  g_state = STATE_LEARNING_WAIT_IR;
  g_learningStartMs = millis();
}

static void enterLearningWaitButton() {
  g_state = STATE_LEARNING_WAIT_BUTTON;
}

void appSetup() {
  Serial.begin(115200);
  ledsInit();
  buttonsInit();
  irInit();
  storageInit();

  ledsStartupAnimation();
  g_activeRemote = storageLoadLastRemote();
  ledsSetActive(g_activeRemote);
}

void appLoop() {
  buttonsPoll();

  if (buttonPressed(BTN_CHANGE_REMOTE)) {
    g_activeRemote = (g_activeRemote + 1) % REMOTE_COUNT;
    storageSaveLastRemote(g_activeRemote);
    if (g_state == STATE_IDLE) {
      ledsSetActive(g_activeRemote);
    }
  }

  if (buttonPressed(BTN_TOGGLE_LEARNING)) {
    if (g_state == STATE_IDLE) {
      enterLearningWaitIr();
    } else {
      enterIdle();
    }
  }

  switch (g_state) {
    case STATE_IDLE: {
      for (uint8_t i = 0; i < COMMAND_COUNT; ++i) {
        if (buttonPressed(static_cast<ButtonId>(BTN_LEARN_0 + i))) {
          IrCommand cmd = {};
          if (storageLoadCommand(g_activeRemote, i, cmd)) {
            irSend(cmd);
          }
        }
      }
      break;
    }
    case STATE_LEARNING_WAIT_IR: {
      ledsBlinkActive(false);
      if (millis() - g_learningStartMs > LEARNING_TIMEOUT_MS) {
        enterIdle();
        break;
      }
      if (irReceive(g_pendingCmd)) {
        enterLearningWaitButton();
      }
      break;
    }
    case STATE_LEARNING_WAIT_BUTTON: {
      ledsBlinkActive(true);
      for (uint8_t i = 0; i < COMMAND_COUNT; ++i) {
        if (buttonPressed(static_cast<ButtonId>(BTN_LEARN_0 + i))) {
          storageSaveCommand(g_activeRemote, i, g_pendingCmd);
          enterLearningWaitIr();
          break;
        }
      }
      break;
    }
    default:
      enterIdle();
      break;
  }
}
