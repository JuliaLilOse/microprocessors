/**
 * @file main.c
 * @author julialilley
 * @date 2026-10-21
 * @brief generate a PWM waveform or clock that has different frequencies
 */
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRB |= (1 << 3);          // PB3 (OC2A) as output


   // clock divider = clk/8
   TCCR2B |= (1 << CS21);


   // waveform generation mode: PWM, phase correct (mode 1)
   TCCR2A |= (1 << WGM20);


   // non-inverting output on OC2A: clear on up-count match, set on down-count match
   TCCR2A |= (1 << COM2A1);


    OCR2A = 127;

    while (1) {
        OCR2A ++;
        _delay_ms(50);
    }

}
