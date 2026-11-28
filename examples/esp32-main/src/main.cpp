#include <Arduino.h>

#include <cnfx_can/cnfx_can.h>
#include <cnfx_motor/motor.h>

using cnfx::can::CanController;
using cnfx::motor::Mode;
using cnfx::motor::Motor;

// Must match the SEL jumpers on the dc-drv board.
#define DC_DRV_NODE 1

static const uint32_t STEP_MS = 2000;

CanController can;
Motor left(can, DC_DRV_NODE, 0);
Motor right(can, DC_DRV_NODE, 1);

static uint32_t last_step = 0;
static uint8_t step = 0;

static void apply_step(uint8_t index) {
  switch (index) {
    case 0:
      Serial.println("forward");
      {
        const bool left_ok = left.set(Mode::PWM, 50);
        const bool right_ok = right.set(Mode::PWM, 50);
        if (!left_ok || !right_ok) {
          Serial.println("forward tx failed");
        }
      }
      break;
    case 1:
      Serial.println("spin");
      left.set(Mode::PWM, 30);
      right.set(Mode::PWM, -30);
      break;
    case 2:
      Serial.println("stop");
      {
        const bool left_ok = left.set(Mode::PWM, 0);
        const bool right_ok = right.set(Mode::PWM, 0);
        if (!left_ok || !right_ok) {
          Serial.println("stop tx failed");
        }
      }
      break;
    case 3:
      Serial.println("reverse");
      left.set(Mode::PWM, -50);
      right.set(Mode::PWM, -50);
      break;
  }
}

void setup() {
  Serial.begin(115200);
  // CB-1 CAN pins: RX = GPIO47, TX = GPIO48.
  if (!can.begin(GPIO_NUM_47, GPIO_NUM_48)) {
    Serial.println("CAN init failed");
  }
  apply_step(step);
  last_step = millis();
}

void loop() {
  can.poll();

  if (millis() - last_step >= STEP_MS) {
    last_step = millis();
    step = (step + 1) % 4;
    apply_step(step);
  }
}
