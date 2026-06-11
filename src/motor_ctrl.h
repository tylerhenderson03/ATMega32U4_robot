#include <avr/io.h>
#include <stdint.h>

// data line for LED module(s)
#define WSLD PD0

// left motor controls
#define M1A PB6 
#define M1B PB4

// right motor controls
#define M2A PB7
#define M2B PB5

// SCL && SDA respectively
#define IO22 PD0
#define IO21 PD1


void robot_motor_init(float pwm_freq_Hz);
void robot_motor_adjust_bias(float bias_left, float bias_right);
void robot_motor_set_speed(float speed_left, float speed_right);