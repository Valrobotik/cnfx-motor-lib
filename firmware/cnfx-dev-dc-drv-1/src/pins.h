#pragma once

#define CAN_TX_PIN PA12
#define CAN_RX_PIN PA11

#define SEL_0_PIN PB5
#define SEL_1_PIN PB6
#define SEL_2_PIN PB7

#define DC_1_SLEEP PA5
#define DC_1_IN1 PA6
#define DC_1_IN2 PA7

#define DC_2_SLEEP PA0
#define DC_2_IN1 PA1
// PA2 is also the default Serial TX on genericSTM32F103C8. Do not enable
// Serial on this board without remapping it; it would drive M2 IN2.
#define DC_2_IN2 PA2
