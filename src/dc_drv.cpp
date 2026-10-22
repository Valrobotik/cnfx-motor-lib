#include "cnfx_dc_drv/dc_drv.h"

namespace cnfx {
namespace dcdrv {

Motor::Motor(can::CanController& can, uint8_t node, uint8_t channel)
    : can_(&can), node_(node), channel_(channel) {}

bool Motor::set_speed(float percent) {
  t_command command = {};
  command.node = node_;
  command.channel = channel_;
  command.mode = Mode::PWM;
  command.value = percent;
  return can_->send(command);
}

bool Motor::set_pwm(float percent) { return set_speed(percent); }

bool Motor::stop() { return set_speed(0.0f); }

}  // namespace dcdrv
}  // namespace cnfx
