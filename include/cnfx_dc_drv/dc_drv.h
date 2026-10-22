#pragma once

#include <cnfx_can/can_controller.h>

#include "messages.h"

namespace cnfx {
namespace dcdrv {

class Motor {
 public:
  Motor(can::CanController& can, uint8_t node, uint8_t channel);

  bool set_speed(float percent);
  bool set_pwm(float percent);
  bool stop();

 private:
  can::CanController* can_;
  uint8_t node_;
  uint8_t channel_;
};

}  // namespace dcdrv
}  // namespace cnfx
