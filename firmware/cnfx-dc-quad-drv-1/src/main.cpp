#include <Arduino.h>

#include <cnfx_can/cnfx_can.h>
#include <cnfx_motor/messages.h>

#include "pins.h"

using cnfx::can::CanController;
using cnfx::can::read_node_id;
using cnfx::motor::Mode;
using cnfx::motor::t_command;

static constexpr uint8_t CHANNEL_COUNT = 4;
static const uint32_t SLEEP_PINS[CHANNEL_COUNT] = {DC_1_SLEEP, DC_2_SLEEP,
                                                   DC_3_SLEEP, DC_4_SLEEP};
static const uint32_t IN1_PINS[CHANNEL_COUNT] = {DC_1_IN1, DC_2_IN1, DC_3_IN1,
                                                 DC_4_IN1};
static const uint32_t IN2_PINS[CHANNEL_COUNT] = {DC_1_IN2, DC_2_IN2, DC_3_IN2,
                                                 DC_4_IN2};

CanController can;
static uint8_t node_id;

static void apply(uint8_t channel, int percent) {
  const int speed = constrain(percent, -100, 100);
  const int duty = map(abs(speed), 0, 100, 0, 255);

  const uint32_t in1_pin = IN1_PINS[channel];
  const uint32_t in2_pin = IN2_PINS[channel];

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

static void on_command(const t_command& command) {
  if (command.node != node_id) {
    return;
  }
  if (command.mode != Mode::PWM) {
    return;
  }
  if (command.channel >= CHANNEL_COUNT) {
    return;
  }

  apply(command.channel, static_cast<int>(command.value));
}

void setup() {
  can.begin();

  node_id = read_node_id(SEL_0_PIN, SEL_1_PIN, SEL_2_PIN);

  // Revision 01: PB15 is only a routing bridge on /IN1_3. Keep it as an input;
  // PB8 (TIM4_CH3) drives the DRV8837.
  pinMode(DC_4_IN1_UNUSED, INPUT);

  for (uint8_t i = 0; i < CHANNEL_COUNT; ++i) {
    pinMode(SLEEP_PINS[i], OUTPUT);
    pinMode(IN1_PINS[i], OUTPUT);
    pinMode(IN2_PINS[i], OUTPUT);
    digitalWrite(SLEEP_PINS[i], HIGH);
    digitalWrite(IN1_PINS[i], LOW);
    digitalWrite(IN2_PINS[i], LOW);
  }

  can.register_handler<t_command>(&on_command);
}

void loop() {
  can.poll();
}
