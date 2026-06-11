    .globl delay_cycles
    .type delay_cycles, @function
delay_cycles:
loop:
    nop
    nop
    nop
    nop
    subi r24, 1
    brne loop

    ret
    .size delay_cycles, .-delay_cycles

