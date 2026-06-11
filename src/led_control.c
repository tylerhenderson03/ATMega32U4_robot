#include "led_ctrl.h"

#include <avr/io.h>


/*
The robot_led_init() function should initialize the timer/counter0 into Fast
PWM mode with the appropriate frequency. Page 100 of the datasheet gives the
formula for this. The OC0B pin should be disabled when not in use.
*/
void robot_led_init(){
    DDRD ^= 0x01;
    PORTD &= 0xFE;
}

/*
The robot_led_set_colors() function writes the provided GRB color sequence
to the OC0B pin according to the WS2812B waveform specification. The n
parameter gives the length of the GRB_color_data array (in our case, this
will always be 6, but APIs should be somewhat generic).
*/
void robot_led_set_colors(uint8_t *GRB_color_data, uint16_t n){
    uint16_t num_led = n/3;
    for (int i = 0; i < num_led; i++){
        send_colors(GRB_color_data[3*i+0], GRB_color_data[3*i+1], GRB_color_data[3*i+2]);
    }
}