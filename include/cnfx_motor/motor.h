#pragma once

#include <cnfx_can/can_controller.h>

#include "messages.h"

namespace cnfx {
namespace motor {

class Motor {
 public:
  Motor(can::CanController& can, uint8_t node, uint8_t channel);

  // mode selects the unit of value: PWM in percent, SPEED in rad/s,
  // POSITION in rad, TORQUE in N*m.
  bool set(Mode mode, float value);

 private:
  can::CanController* can_;
  uint8_t node_;
  uint8_t channel_;
};

}  // namespace motor
}  // namespace cnfx
