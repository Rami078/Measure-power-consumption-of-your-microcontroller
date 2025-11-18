#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <util/delay.h>

volatile uint8_t blink_flag = 0;

void timer1_init(void) {
    TCCR1A = 0;
    TCCR1B = (1 << WGM12);             // CTC mode

    OCR1A = 15624;                     // 1 second interval

    TIMSK1 = (1 << OCIE1A);            // Enable interrupt

    TCCR1B |= (1 << CS12) | (1 << CS10);  // Prescaler 1024
}

void setup(void) {
    DDRB |= (1 << PB0);                // LED output

    timer1_init();
    sei();

    set_sleep_mode(SLEEP_MODE_IDLE);   // Timer1 works in idle mode
}

void loop(void) {
    sleep_mode();

    if (blink_flag) {
        blink_flag = 0;
        PORTB |= (1 << PB0);
        _delay_ms(100);
        PORTB &= ~(1 << PB0);
    }
}

ISR(TIMER1_COMPA_vect) {
    blink_flag = 1;
}
