  .globl robot_led_set_colors
  .type robot_led_set_colors, @function

robot_led_set_colors:
    ; this segment sends exactly 1 bit
        ; r16 should be 00000001 for the pin we are writing to
        ; r17 will be the first color, then in the early nops load new color into r18, then during that set of 8 repetitions load next color into r17 for the last 8 repititions
        ; need to change a bunch of the nops later on to check when to escape the loop/function. need to think about this and what the exit condition is
        ; X should be replaced with an decreasing integer 7, 6, ..., 0 when this segment is copied and pasted 8 times, and is used to check each value of the r17/18
    ; should we move all 6 bytes to memory and use X/Y/Z pointers with pre/post in/decrement to load the new values into r17/r18...
    ; ... then use the register which holds the number of args to bound this "for" loop, as well as to check when to exit the loop between byte writing things

    ; R24 will contain memory address of the first color byte to be written. use MOVW with the X register to move R24:25 to R26:27, the use LD with post-increment
  push r16
  push r17

  ldi r16, 0b00000001 ; use this register to toggle PIND

  movw r26, r24 ; loads memory address of first LED byte to X pointer register
  ld r17, X+

first:
  out 0x0B, r16
  ld r18, X+
  sbrs r17, 7
  out 0x0B, r16 ; writing to PIND will TOGGLE it, this line or the next write to PIND will re-set the logic level back to low 
  nop
  sbrc r17, 7
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r17, 6
  out 0x0B, r16
  nop
  sbrc r17, 6
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r17, 5
  out 0x0B, r16
  nop
  sbrc r17, 5
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r17, 4
  out 0x0B, r16
  nop
  sbrc r17, 4
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r17, 3
  out 0x0B, r16
  nop
  sbrc r17, 3
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r17, 2
  out 0x0B, r16
  nop
  sbrc r17, 2
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r17, 1
  out 0x0B, r16
  nop
  sbrc r17, 1
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  dec r22 ; if this operation equals zero, zero-flag should be set. branch if z-flag is set should break the loop and return if it is the case
  sbrs r17, 0
  out 0x0B, r16
  nop
  sbrc r17, 0
  out 0x0B, r16
  nop
  brbc 1, second ; if zero bit in SREG is not set (i.e., still more colors), then transmit next bit
  nop

second:
  out 0x0B, r16
  ld r17, X+
  sbrs r18, 7
  out 0x0B, r16
  nop
  sbrc r18, 7
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r18, 6
  out 0x0B, r16
  nop
  sbrc r18, 6
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r18, 5
  out 0x0B, r16
  nop
  sbrc r18, 5
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r18, 4
  out 0x0B, r16
  nop
  sbrc r18, 4
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r18, 3
  out 0x0B, r16
  nop
  sbrc r18, 3
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r18, 2
  out 0x0B, r16
  nop
  sbrc r18, 2
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  nop
  sbrs r18, 1
  out 0x0B, r16
  nop
  sbrc r18, 1
  out 0x0B, r16
  nop
  nop
  nop

  out 0x0B, r16
  dec r22 ; if this operation equals zero, zero-flag should be set. branch if z-flag is set should break the loop and return if it is the case
  sbrs r18, 0
  out 0x0B, r16
  nop
  sbrc r18, 0
  out 0x0B, r16
  nop
  brbs 1, ending
  nop

ending:
  pop r17
  pop r16
  ret
