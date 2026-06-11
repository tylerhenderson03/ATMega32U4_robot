#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "led_ctrl.h"
#include "motor_ctrl.h"
#include "lcd/lcd.h"

// #include "led_ctrl/led_ctrl.h"

char line1[] = "Setting: 01";
char line2[] = "Blinker: -";
char line3[] = "Duration: 01";

lcd_text_buffer_t text_buffer = {line1, line2, line3, " ", "NIL", "NIL", "NIL", "NIL!"};

/*
The robot_led_init() function should initialize the timer/counter0 into Fast
PWM mode with the appropriate frequency. Page 100 of the datasheet gives the
formula for this. The OC0B pin should be disabled when not in use.
*/
void robot_led_init(){
    DDRD ^= 0x01;
    PORTD &= 0xFE;
}

void lcd_startup(){
  /* Initialize LCD */
  lcd_init();
  lcd_clear();

  /* Turn on LCD */
  lcd_on();

  /* Turn on LCD backlight to full brightness */
  lcd_led_set(0xFF);
}

void pd_startup(){
  /* Set up Port D for Input */
  DDRD = (1 << PD0) | (1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7);
  // PIND = ~((1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7)); /* Pull-up pins */ //- Tyler I am chanaging this to PORTD as I think its used for activating pull ups
  //Additionally instead of 0xff i think we should only toggle the button ones as we need the other one as output for the LED
  //I am also changing DDR to turn on the LED pin 
  PORTD = (1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7);
}

int shift_debounce(volatile uint8_t *port, uint8_t pin)
{
    uint16_t shift_reg = 0x55; // arbitrary starting value
    while (shift_reg != 0xff && shift_reg != 0x00) {
      shift_reg = (1 << shift_reg) & ((*port) & (1 << pin)) ? 1 : 0;
    }
    return (*port) & (1 << pin);
}

void begin_movement(int runtime, char blink_mode, double motion){
  lcd_text_buffer_t text_buffer = {"beginning selected movement"};
  lcd_flush_text(text_buffer);


  // reset COM1A port to be operating in "forward operation"
  // TCCR1A ^= ((1 << COM1B1) | (1 << COM1B0) | (1 << COM1C1) | (1 << COM1C0)); // if ts isn't working, just copy the code from motor_ctrl.c for setting TCCR1A

}

int cycle_duration(int duration){
  if(duration > 6){
    duration = 1;
  }
  int runtime;

  if(duration == 1){
    // lcd_text_buffer_t text_buffer = {"movement duration:", "1" "second"}; 
    line3[10] = '0';
    line3[11] = '1';
    // lcd_flush_text(text_buffer);
    runtime = 1;
  }
  else if(duration == 2){
    // lcd_text_buffer_t text_buffer = {"movement duration: 2 ", "seconds"};
    line3[10] = '0';
    line3[11] = '2';
    // lcd_flush_text(text_buffer);
    runtime = 2;
  }
  else if(duration == 3){
    // lcd_text_buffer_t text_buffer = {"movement duration: 4 ", "seconds"};
    line3[10] = '0';
    line3[11] = '4';
    // lcd_flush_text(text_buffer);
    runtime = 4;
  }
  else if(duration == 4){
    // lcd_text_buffer_t text_buffer = {"movement duration: 8 ", "seconds"};
    line3[10] = '0';
    line3[11] = '8';
    // lcd_flush_text(text_buffer);
    runtime = 8;
  }
  else if(duration == 5){
    // lcd_text_buffer_t text_buffer = {"movement duration: 16 ", "seconds"};
    line3[10] = '1';
    line3[11] = '6';
    // lcd_flush_text(text_buffer);
    runtime = 16;
  }
  else if (duration == 6){
    // lcd_text_buffer_t text_buffer = {"movement duration: 32 ", "seconds"};
    line3[10] = '3';
    line3[11] = '2';
    // lcd_flush_text(text_buffer);
    runtime = 32;
  }
  return runtime;
}

char cycle_blinkers(int blinker){
  if(blinker > 3){
    blinker = 1;
  }
  char blink_mode;

  if(blinker == 1){
    // lcd_text_buffer_t text_buffer = {"blinker direction: ", "-", " "};
    line2[9] = '-';
    // lcd_flush_text(text_buffer);
    // change color appropriately
    blink_mode = '-';
  }
  else if(blinker == 2){
    // lcd_text_buffer_t text_buffer = {"blinker direction: ", "L", " "};
    line2[9] = 'L';
    // lcd_flush_text(text_buffer);
    // change color appropriately
    blink_mode = 'L';
  }
  else if(blinker == 3){
    // lcd_text_buffer_t text_buffer = {"blinker direction: ", "R", " "};
    line2[9] = 'R';
    // lcd_flush_text(text_buffer);
    // change color appropriately
    blink_mode = 'R';
  }
  return blink_mode;
}

double cycle_speeds(int speed){
  if(speed > 5){
    speed = 1;
  }
  double motion;
  if(speed == 1){
    // lcd_text_buffer_t text_buffer = {"speed setting: ", "1", " "};
    line1[9] = '0';
    line1[10] = '1';
    // lcd_flush_text(text_buffer);
    motion = 0.25; // set robot speed to 0.25
  }
  else if(speed == 2){
    // lcd_text_buffer_t text_buffer = {"speed setting: ", "2", " "};
    line1[9] = '0';
    line1[10] = '2';
    // lcd_flush_text(text_buffer);
    motion = 0.5; // set robot speed to 0.5
  }
  else if(speed == 3){
    // lcd_text_buffer_t text_buffer = {"speed setting: ", "3" , " "};
    line1[9] = '0';
    line1[10] = '3';
    // lcd_flush_text(text_buffer);
    motion = 0.75; // set robot speed to 0.75
  }
  else if(speed == 4){
    // lcd_text_buffer_t text_buffer = {"speed setting: ", "4", " "};
    line1[9] = '0';
    line1[10] = '4';
    // lcd_flush_text(text_buffer);
    motion = 1.0; // set robot speed to 1.0
  }
  else if(speed == 5){
    // lcd_text_buffer_t text_buffer = {"speed setting: ", "R", " "};
    line1[9] = ' ';
    line1[10] = 'R';
    // lcd_flush_text(text_buffer);
    motion = 0.25; // set robot speed to 0.25 in reverse (set speed to 0.25, then set COMnx to 3 for reverse, 2 for normal
    TCCR1A |= ((1 << COM1B1) | (1 << COM1B0) | (1 << COM1C1) | (1 << COM1C0));
  }
  return motion;
}

int main() {
  lcd_startup();

  pd_startup();

  robot_led_init();

  lcd_flush_text(text_buffer);


  /* Initialize Timer/Counter with top value of 100 */
  robot_motor_init(80000);

  // robot_motor_set_speed(0.1, 0.1);
  // robot_motor_set_speed(1, 1);

  // temp/counter variables to step through when initializing settings
  int begin = 1, duration = 1, blinker = 1, speed = 1;
  
  // variables to track the actual movement to be done by the robot, and ultimately to 
  int runtime = 0;
  char blink_mode = ' ';
  double motion = 0.0;
  lcd_text_buffer_t text_buffer = {line1, line2, line3, " ", "NIL", "NIL", "NIL", "NIL!"};

  for(;;){
    robot_motor_set_speed(1, 1);
    uint8_t GRB_WHITE[6] = {0x67, 0x67, 0x67, 0x67, 0x67, 0x67};
    robot_led_set_colors(GRB_WHITE, 6);
    _delay_ms(1000); 
    robot_motor_set_speed(0, 0);

    _delay_ms(1000); 
  
    robot_motor_set_speed(-1, -1);
    _delay_ms(1000); 
    robot_motor_set_speed(0, 0);

    _delay_ms(1000); 

    robot_motor_set_speed(1, 0.5);
    _delay_ms(1000); 
    robot_motor_set_speed(0, 0);

    _delay_ms(1000);

    robot_motor_set_speed(0.5, 1);
    _delay_ms(1000); 
    robot_motor_set_speed(0, 0);

    _delay_ms(1000);

  
    int i;
    for(i = 0; i < runtime; i++){
      _delay_ms(1000); // time with color
    }
    // set robot speed to 0



    // // Remove lcd_clear() to prevent flickering; flush_text overwrites the screen anyway
    // lcd_flush_text(text_buffer);
    
    // // Reduce delay to 100ms so the loop runs 10 times a second (responsive UI)
    // _delay_ms(100);

    // // Check S1 (PD4) - Check if Bit 4 is 0
    // if(PIND == 0b11101111){ 
    //   shift_debounce(&PIND, 4);
    //   // begin_movement(runtime, blink_mode, motion);
    //   lcd_clear();
    //   lcd_text_buffer_t text_buffer = {"begin movement"};
    //   lcd_flush_text(text_buffer);
    //   _delay_ms(500); // Debounce delay
    // }
    // // Check S2 (PD5) - Check if Bit 5 is 0
    // else if(PIND == 0b11011111){ 
    //   shift_debounce(&PIND, 5);
    //   // runtime = cycle_duration(duration);
    //   // duration++;
    //   lcd_clear();
    //   lcd_text_buffer_t text_buffer = {"increase duration"};
    //   lcd_flush_text(text_buffer);
    //   _delay_ms(200); // Simple debounce so it doesn't cycle too fast
    // }
    // // Check S3 (PD6) - Check if Bit 6 is 0
    // else if(PIND == 0b10111111){ 
    //   shift_debounce(&PIND, 6);
    //   // blink_mode = cycle_blinkers(blinker);
    //   // blinker++;
    //   lcd_clear();
    //   lcd_text_buffer_t text_buffer = {"change blinker"};
    //   lcd_flush_text(text_buffer);
    //   _delay_ms(200);
    // }
    // // Check S4 (PD7) - Check if Bit 7 is 0
    // else if(PIND == 0b01111111){ 
    //   shift_debounce(&PIND, 7);
    //   // motion = cycle_speeds(speed);
    //   // speed++;
    //   lcd_clear();
    //   lcd_text_buffer_t text_buffer = {"increase speed"};
    //   lcd_flush_text(text_buffer);
    //   _delay_ms(200);
    // }
  }
}
