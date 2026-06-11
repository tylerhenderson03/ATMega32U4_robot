#include "motor_ctrl.h"
#include <math.h>

#define BIAS_RIGHT 1
#define BIAS_LEFT 1

/*
The robot_motor_init() function should initialize the timer/counter1 to
Phase and Frequency Correct PWM mode operating at the specified frequency.
Page 128 of the datasheet gives the formula for this. OC1B and OC1C should
be enabled and set to an initial speed of 0.
*/
void robot_motor_init(float pwm_freq_Hz){
    // enable OC1B/PB6 and OC1C/PB7 as outputs(and PB4/PB5 for the MxB connections)
    DDRB |= (1 << PB4) | (1 << PB5) | (1 << PB6) | (1 << PB7);
    PORTB &= ~((1 << PB4) | (1 << PB5) | (1 << PB6) | (1 << PB7));

    // initializing t/c1 for p/f correct pwm with prescalar N = 1
    TCCR1A = (1 << WGM10) | (1 << COM1B1) | (1 << COM1C1) | (1 << COM1B0) | (1 << COM1C0);
    TCCR1B = (1 << WGM13) | (1 << CS10);

    // top value of the p/f correct pwm should be 0b0000000001100100 == 100
    // OCR1AH/L CALCULATE THIS WITH THE EQUATION IN THE DATA SHEET

    OCR1A = (16000000.0 / (2.0 * 1.0 * pwm_freq_Hz)); //800; //(16,000,000 / (2.0 * 1.0 * 10,000)) = 800

    OCR1B = (BIAS_RIGHT * OCR1A);
    OCR1C = (BIAS_LEFT * OCR1A);
}

/*
The robot_motor_adjust_bias() function allows setting of a biasing
coefficient for each motor. The biasing coefficient is a value in the range
[-1, 1] which is multiplied by the corresponding speed value when setting
the speed with robot_motor_set_speed().
*/
void robot_motor_adjust_bias(float bias_left, float bias_right){
    
}

/*
NOTE TO SELF: ROBOT'S LEFT MOTOR IS STRONGER THAN RIGHT -- VEERS RIGHT WHEN CONTINUING STRAIGHT
*/

/*
The robot_motor_set_speed() function sets the speed of each motor. The speed
values must be in the range [-1, 1].
*/
void robot_motor_set_speed(float speed_left, float speed_right){

    // OCR1B = fabs(speed_right)*BIAS_RIGHT * OCR1A;
    // OCR1C = fabs(speed_left)*BIAS_LEFT * OCR1A;

    // When ready to drive, hand control of PB6/PB7 to Timer1:   
    // TCCR1A |= (1 << COM1B1) | (1 << COM1C1); // non-inverting PWM
    
    // And set negatives low for forward drive
    if(speed_right > 0) {
        OCR1B = fabs(speed_right)*BIAS_RIGHT * OCR1A;
        PORTB |= (1 << PB4);
    } else {
        OCR1B = (OCR1A - fabs(speed_right)*BIAS_RIGHT * OCR1A);
        PORTB &= ~(1 << PB4);
    }

    if(speed_left > 0) {
        OCR1C = fabs(speed_left)*BIAS_LEFT * OCR1A;
        PORTB |= (1 << PB5);
    } else {
        OCR1C = (OCR1A - fabs(speed_left)*BIAS_LEFT * OCR1A);
        PORTB &= ~(1 << PB5);
    }
}