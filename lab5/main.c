/**
 * @file main.c
 * @author julialilley
 * @date 2026-11-18
 * @brief Main function
 */

#include <avr/io.h>
#include <avr/sfr_defs.h> // for loop_until_bit_is_set()
#include <util/delay.h>

void init_uart(void) {
    UCSR0B |= (1 << RXEN0) | (1 << TXEN0); // Enable receiver and transmitter
    UBRR0 = 16; // set baud rate to 57.6K for 16MHz clock
}

void write_char(char c) {
    // Wait for UDR0 to be ready for writing
    loop_until_bit_is_set(UCSR0A, UDRE0);

    // Write data byte
    UDR0 = c; // Set USART Data Register value to value of char c
}

char check_char(void) {
    // Check if data is ready for reading (RXC0 = Receive Complete)
    return (UCSR0A & (1 << RXC0));
}

char read_char(void) {
    // Wait for data to arrive
    loop_until_bit_is_set(UCSR0A, RXC0);

    // Return received data
    return UDR0;
}

int main(void) {
    init_uart();

    // STEP 11: echo every received character back
    while (1) {
        write_char(read_char());
    }

    return 0;
}
// A in: 0100 0001 = 0x41 
// shows reverse of the bits (LSB first) = 1000 0010 
// 10 bits are sent: 1 start bit, 8 data bits, 1 stop bit 