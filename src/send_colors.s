    .globl send_colors
    .type send_colors, @function
send_colors:
    in r18, 0x0b
    ori r18, 0x01
    mov r19, r18
    andi r19, 0xfe
    ldi r26, 24

color_loop:
    out 0x0b, r18
    rol r20
    sbrs r24, 7
    out 0x0b, r19
    rol r22
    sbrc r24, 7
    out 0x0b, r19
    rol r24
    subi r26, 1
    brne color_loop

    ret
    .size send_colors, .-send_colors
