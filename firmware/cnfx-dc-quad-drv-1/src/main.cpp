#include <Arduino.h>

#include <cnfx_can/cnfx_can.h>
#include <cnfx_motor/messages.h>

#include "pins.h"

using cnfx::can::CanController;
using cnfx::can::read_node_id;
using cnfx::motor::Mode;
using cnfx::motor::t_command;

CanController can;
static uint8_t node_id;

static void apply(uint32_t in1, uint32_t in2, int percent) {
  const int speed = constrain(percent, -100, 100);
  const int duty = map(abs(speed), 0, 100, 0, 255);

  if (speed > 0) {
    analogWrite(in2, 0);
    analogWrite(in1, duty);
  } else if (speed < 0) {
    analogWrite(in1, 0);
    analogWrite(in2, duty);
  } else {
    analogWrite(in1, 0);
    analogWrite(in2, 0);
  }
}

static void on_command(const t_command& command) {
  if (command.node != node_id) {
    return;
  }
  if (command.mode != Mode::PWM) {
    return;
  }

  const int percent = static_cast<int>(command.value);
  switch (command.channel) {
    case 0:
      apply(DC_1_IN1, DC_1_IN2, percent);
      break;
    case 1:
      apply(DC_2_IN1, DC_2_IN2, percent);
      break;
    case 2:
      apply(DC_3_IN1, DC_3_IN2, percent);
      break;
    case 3:
      apply(DC_4_IN1, DC_4_IN2, percent);
      break;
    default:
      break;
  }
}

void setup() {
  can.begin();

  node_id = read_node_id(SEL_0_PIN, SEL_1_PIN, SEL_2_PIN);

  // Revision 01: PB15 is only a routing bridge on /IN1_3. Keep it as an input;
  // PB8 (TIM4_CH3) drives the DRV8837.
  pinMode(DC_4_IN1_UNUSED, INPUT);

  pinMode(DC_1_SLEEP, OUTPUT);
  pinMode(DC_1_IN1, OUTPUT);
  pinMode(DC_1_IN2, OUTPUT);
  digitalWrite(DC_1_SLEEP, HIGH);
  digitalWrite(DC_1_IN1, LOW);
  digitalWrite(DC_1_IN2, LOW);

  pinMode(DC_2_SLEEP, OUTPUT);
  pinMode(DC_2_IN1, OUTPUT);
  pinMode(DC_2_IN2, OUTPUT);
  digitalWrite(DC_2_SLEEP, HIGH);
  digitalWrite(DC_2_IN1, LOW);
  digitalWrite(DC_2_IN2, LOW);

  pinMode(DC_3_SLEEP, OUTPUT);
  pinMode(DC_3_IN1, OUTPUT);
  pinMode(DC_3_IN2, OUTPUT);
  digitalWrite(DC_3_SLEEP, HIGH);
  digitalWrite(DC_3_IN1, LOW);
  digitalWrite(DC_3_IN2, LOW);

  pinMode(DC_4_SLEEP, OUTPUT);
  pinMode(DC_4_IN1, OUTPUT);
  pinMode(DC_4_IN2, OUTPUT);
  digitalWrite(DC_4_SLEEP, HIGH);
  digitalWrite(DC_4_IN1, LOW);
  digitalWrite(DC_4_IN2, LOW);

  can.register_handler<t_command>(&on_command);
}

void loop() {
  can.poll();
}
