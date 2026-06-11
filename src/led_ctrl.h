#include <stdint.h>

#define LED_OFF 0, 0, 0
#define LED_YELLOW 50, 50, 0

void delay_cycles(uint16_t cycles);
void robot_led_init();

void robot_led_set_colors(uint8_t *GRB_color_data, uint16_t n);
void send_colors(uint8_t G_data, uint8_t R_data, uint8_t B_data);