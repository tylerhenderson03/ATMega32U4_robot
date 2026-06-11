#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <stdlib.h>

#include <avr/io.h>
#include <util/delay.h>

#include "lcd_config.h"

#include "lcd.h"

#define ARRAY_LEN(x) (sizeof(x) / sizeof *(x))


/* Initialize SPI interface
 *
 * Read the Atmel spec sheet and LCD driver spec sheet
 */
static void
spi_init(void)
{
  /* Set MOSI and SCK output, all others input */
  DDRB |= (1<<PB3) | (1<<PB5);
  /* Enable SPI, Master, set clock rate fck/16 */
  SPCR = (1<<SPE)|(1<<MSTR)|(1<<SPR0)|(1<<SPR1);
  SPSR &= ~_BV(SPI2X);
}

/* Initialize the LED backlight.
 *
 * Look at Timer/Counter4 and the schematic */
static void
led_init(void)
{
  LED_DDR |= _BV(LED);

  TCCR4A |= _BV(COM4A1) | _BV(PWM4A);

  TCCR4B = _BV(CS40);

  OCR4C = 0xFF;
}

/* Write to the LCD via spi */
static void
spi_write(uint8_t c)
{
  /* Start transmission */
  SPDR = c;
  /* Wait for transmission complete */
  while(!(SPSR & (1<<SPIF)));
}

/* Interpret SPI bytes as commands */
static void
lcd_cmd(void)
{
  A0_PORT &= ~_BV(A0);
}

/* Interpret SPI bytes as image data */
static void
lcd_data(void)
{
  A0_PORT |= _BV(A0);
}

/* Initializes the LCD and Backlight,
 * but does not turn it on yet
 *
 * Review the LCD spec sheet for correct
 * initialization routine.
 */
void
lcd_init(void)
{
  // refer to page 23
  CS1_DDR |= _BV(CS1);
  SCL_DDR |= _BV(SCL);
  SI_DDR |= _BV(SI);
  A0_DDR |= _BV(A0);
  RST_DDR |= _BV(RST);
  CS1_PORT &= ~_BV(CS1); // Assert CS low

  spi_init();

  RST_PORT &= ~_BV(RST);
  _delay_us(30);
  RST_PORT |= _BV(RST);
  _delay_us(30);

  lcd_cmd();

  spi_write(BIAS_9);
  spi_write(ADC_SEL_NORMAL);
  spi_write(COM_OUT_NORMAL);
  spi_write(PWR_CTRL_SET(0x7));
  spi_write(VREG_RATIO(4));
  spi_write(VOL_MODE_SET_ENABLE);
  spi_write(VOL_MODE_SET(32));


  spi_write(VREG_RATIO(1));

  led_init();


}

/* Turn the display on */
void
lcd_on()
{
  lcd_cmd();
  spi_write(DISP_ON);
}

/* Turn the display off */
void
lcd_off()
{
  lcd_cmd();
  spi_write(DISP_OFF);
}

/* Set the backlight (LED) PWM duty cycle
 *
 * Review schematics... :) 
 */
void
lcd_led_set(uint8_t level)
{
  OCR4A = level;
}

/* Sets LCD volume (contrast) */
void
lcd_volume_set(uint8_t level)
{
  lcd_cmd();
  spi_write(VOL_MODE_SET_ENABLE);
  spi_write(VOL_MODE_SET(level));
}

/* Resets LCD; different from blanking/clearing */
void
lcd_reset(void)
{
  lcd_cmd();
  spi_write(RESET);
}

void
lcd_sleep(void)
{
  lcd_cmd();
  spi_write(SLEEP_MODE_SLEEP);
  spi_write(SLEEP_MODE_APPLY);
}

void
lcd_wake(void)
{
  lcd_cmd();
  spi_write(SLEEP_MODE_NORMAL);
  spi_write(SLEEP_MODE_APPLY);
}

/* Scrolls the LCD by setting the display start line */
void
lcd_scroll(uint8_t y)
{
  lcd_cmd();
  spi_write(DISP_START_LINE_SET(y));
}

/* Fills the LCD with the specified byte value */
void
lcd_fill(uint8_t c)
{
  lcd_data();
  for (size_t y = 0; y < LCD_PAGE_COUNT; ++y) {
    lcd_cmd();
    spi_write(PAGE_ADDR_SET(y));
    spi_write(COL_ADDR_SET_UPPER(0));
    spi_write(COL_ADDR_SET_LOWER(0));

    lcd_data();
    for (size_t x = 0; x < LCD_COLUMN_COUNT; ++x) {
      spi_write(c);
    }
  }
}

/* Clears the LCD */
void
lcd_clear(void)
{
  lcd_fill(0x00);
}

/* Dumps a text buffer to the LCD
 *
 * Text buffer = array of 8 strings
 *
 * Converts each character to a glyph for
 * printing
 */
void
lcd_flush_text(lcd_text_buffer_t const buf)
{

  for (size_t y = 0; y < LCD_PAGE_COUNT; ++y) {
    lcd_cmd();
    spi_write(PAGE_ADDR_SET(y));
    spi_write(COL_ADDR_SET_UPPER(0));
    spi_write(COL_ADDR_SET_LOWER(0));

    lcd_data();
    uint8_t column_count = 0;
    for(char* c = buf[y]; *c; ++c){
    /* ... */
      glyph_t const *g = ascii_to_glyph(*c);
      for (uint8_t col = 0; col < 8; ++col) {
        if (col < GLYPH_WIDTH){
          spi_write(g->cols[col]);
        }
        else{
          spi_write(0);
        }
        ++column_count;
      }
    }
    for(; column_count < 132; ++column_count){
      spi_write(0);
    }
  }
}

/* Dumps a pixel buffer to the LCD
 *
 * Pixel buffer = raw pixel data
 */
void
lcd_flush_pixels(lcd_pixel_buffer_t const buf)
{
  for (size_t y = 0; y < LCD_PAGE_COUNT; ++y) {
    lcd_cmd();
    spi_write(PAGE_ADDR_SET(y));
    spi_write(COL_ADDR_SET_UPPER(0));
    spi_write(COL_ADDR_SET_LOWER(0));

    lcd_data();
    for (size_t x = 0; x < LCD_COLUMN_COUNT; ++x) {
      uint8_t c = buf[y][x];
      spi_write(c);
    }
  }
}
