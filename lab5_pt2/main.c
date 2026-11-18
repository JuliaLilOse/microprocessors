/**
 * @file main.c
 * @author julialilley
 * @date 2026-11-18
 * @brief UART input and output, custom print functions or printf/scanf
 *
 * Set USE_CUSTOM_UART to 1 for the custom UART functions, or 0 for the
 * standard printf/scanf version used in the memory comparison.
 */

#define USE_CUSTOM_UART 0

#if USE_CUSTOM_UART

/* ---------- Custom UART print functions ---------- */

#include <avr/io.h>
#include <limits.h>

#define NAME_SIZE 32
#define NUMBER_SIZE 12

static void uart_init(void)
{
    UBRR0 = 16;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
}

static void uart_put_char(char character)
{
    while (!(UCSR0A & (1 << UDRE0))) {
    }

    UDR0 = character;
}

static char uart_get_char(void)
{
    while (!(UCSR0A & (1 << RXC0))) {
    }

    return UDR0;
}

static void uart_print(const char *text)
{
    while (*text != '\0') {
        uart_put_char(*text);
        text++;
    }
}

static void uart_print_uint(unsigned int value)
{
    char digits[sizeof(unsigned int) * 3 + 1];
    unsigned char count = 0;

    do {
        digits[count] = (char)('0' + (value % 10));
        value /= 10;
        count++;
    } while (value != 0);

    while (count > 0) {
        count--;
        uart_put_char(digits[count]);
    }
}

static void uart_print_int(int value)
{
    unsigned int magnitude;

    if (value < 0) {
        uart_put_char('-');
        magnitude = (unsigned int)(-(value + 1));
        magnitude++;
    } else {
        magnitude = (unsigned int)value;
    }

    uart_print_uint(magnitude);
}

static unsigned char uart_read_line(char *buffer, unsigned char size)
{
    static unsigned char skip_lf = 0;
    unsigned char length = 0;
    unsigned char excess = 0;

    for (;;) {
        char character = uart_get_char();

        if (skip_lf) {
            skip_lf = 0;
            if (character == '\n') {
                continue;
            }
        }

        if (character == '\r' || character == '\n') {
            buffer[length] = '\0';
            uart_print("\r\n");
            skip_lf = (character == '\r');
            return excess == 0;
        }

        if (character == '\b' || character == 127) {
            if (excess > 0) {
                excess--;
                uart_print("\b \b");
            } else if (length > 0) {
                length--;
                uart_print("\b \b");
            }
        } else if (length < size - 1 && excess == 0) {
            buffer[length] = character;
            length++;
            uart_put_char(character);
        } else {
            if (excess < 255) {
                excess++;
            }
            uart_put_char(character);
        }
    }
}

static unsigned char parse_int(const char *text, int *result)
{
    unsigned char negative = 0;
    unsigned char has_digit = 0;
    unsigned long value = 0;
    unsigned long limit;

    if (*text == '-' || *text == '+') {
        negative = (*text == '-');
        text++;
    }

    limit = negative ? (unsigned long)INT_MAX + 1UL : (unsigned long)INT_MAX;

    while (*text != '\0') {
        unsigned char digit;

        if (*text < '0' || *text > '9') {
            return 0;
        }

        digit = (unsigned char)(*text - '0');
        if (value > (limit - digit) / 10UL) {
            return 0;
        }

        value = value * 10UL + digit;
        has_digit = 1;
        text++;
    }

    if (!has_digit) {
        return 0;
    }

    if (negative) {
        *result = (value == (unsigned long)INT_MAX + 1UL)
                      ? INT_MIN
                      : -(int)value;
    } else {
        *result = (int)value;
    }

    return 1;
}

int main(void)
{
    char name[NAME_SIZE];
    char number_text[NUMBER_SIZE];
    int number;

    uart_init();
    uart_print("System Booted\r\n");

    for (;;) {
        uart_print("Hello there. What is your name?\r\n");
        uart_print("> ");
        if (!uart_read_line(name, sizeof(name))) {
            uart_print("Name is too long. Please try again.\r\n");
            continue;
        }

        uart_print("Alright ");
        uart_print(name);
        uart_print(", what is a number?\r\n> ");

        if (!uart_read_line(number_text, sizeof(number_text)) ||
            !parse_int(number_text, &number)) {
            uart_print("Please enter a valid integer.\r\n");
            continue;
        }

        uart_print("OK, ");
        uart_print(name);
        uart_print(", did you pick ");
        uart_print_int(number);
        uart_print("?\r\n");
        break;
    }

    for (;;) {
    }
}

#else

/* ---------- Standard printf/scanf version ---------- */

#include <stdio.h>
#include <avr/io.h>

static int uart_putchar(char character, FILE *stream)
{
    (void)stream;
    while (!(UCSR0A & (1 << UDRE0))) {
    }
    UDR0 = character;
    return 0;
}

static int uart_getchar(FILE *stream)
{
    char character;

    (void)stream;
    while (!(UCSR0A & (1 << RXC0))) {
    }
    character = UDR0;

    /* Echo the key back so the user can see what they type */
    if (character == '\r') {
        uart_putchar('\r', stream);
        uart_putchar('\n', stream);
    } else {
        uart_putchar(character, stream);
    }

    return character;
}

static FILE uart_output = FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);
static FILE uart_input = FDEV_SETUP_STREAM(NULL, uart_getchar, _FDEV_SETUP_READ);

static void init_uart(void)
{
    UBRR0 = 16;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    stdout = &uart_output;
    stdin = &uart_input;
}

int main(void)
{
    char name[32];
    int number;

    init_uart();
    printf("System Booted\r\n");
    printf("Hello there. What is your name?\r\n");
    if (scanf("%31s", name) != 1) {
        for (;;) {
        }
    }

    printf("Alright %s, what is a number?\r\n", name);
    if (scanf("%d", &number) == 1) {
        printf("OK, %s, did you pick %d?\r\n", name, number);
    } else {
        printf("Look %s - I said a number. Try again.\r\n", name);
    }

    for (;;) {
    }
}

#endif /* USE_CUSTOM_UART */
