#include "cnfx_dc_drv/dc_drv_node.h"

#include <Arduino.h>

namespace cnfx {
namespace dcdrv {

DcDrvNode* DcDrvNode::instance_ = nullptr;

DcDrvNode::DcDrvNode(can::CanController& can)
    : can_(&can), config_(), started_(false) {}

bool DcDrvNode::begin(const DcDrvNodeConfig& config) {
  config_ = config;

  for (uint8_t i = 0; i < 2; ++i) {
    pinMode(config_.motors[i].sleep_pin, OUTPUT);
    pinMode(config_.motors[i].in1_pin, OUTPUT);
    pinMode(config_.motors[i].in2_pin, OUTPUT);
    digitalWrite(config_.motors[i].sleep_pin, HIGH);
    digitalWrite(config_.motors[i].in1_pin, LOW);
    digitalWrite(config_.motors[i].in2_pin, LOW);
  }

  instance_ = this;
  started_ = can_->register_handler<t_command>(&DcDrvNode::on_command);
  return started_;
}

void DcDrvNode::on_command(const t_command& command) {
  if (!instance_ || !instance_->started_) {
    return;
  }
  instance_->handle(command);
}

void DcDrvNode::handle(const t_command& command) {
  if (command.node != config_.node) {
    return;
  }
  if (command.mode != Mode::PWM) {
    return;
  }

  if (command.channel >= 2) {
    return;
  }
  apply(command.channel, static_cast<int>(command.value));
}

void DcDrvNode::apply(uint8_t channel, int percent) {
  const int speed = constrain(percent, -100, 100);
  const int duty = map(abs(speed), 0, 100, 0, 255);

  uint32_t in1_pin = config_.motors[channel].in1_pin;
  uint32_t in2_pin = config_.motors[channel].in2_pin;
  if (config_.motors[channel].invert) {
    const uint32_t tmp = in1_pin;
    in1_pin = in2_pin;
    in2_pin = tmp;
  }

  if (speed > 0) {
    analogWrite(in2_pin, 0);
    analogWrite(in1_pin, duty);
  } else if (speed < 0) {
    analogWrite(in1_pin, 0);
    analogWrite(in2_pin, duty);
  } else {
    analogWrite(in1_pin, 0);
    analogWrite(in2_pin, 0);
  }
}

}  // namespace dcdrv
}  // namespace cnfx
