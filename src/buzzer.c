#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

void buzzer_init(void)
{
    DDRB   |= (1 << PB1);                    // PB1 som output
    PORTB  &= ~(1 << PB1);                   // Pinnen lav fra start
    TCCR1A  = 0;                             // Afkobl OC1A helt (COM1A1:0 = 00)
    TCCR1B  = (1 << WGM12) | (1 << CS11);    // CTC, prescaler 8, timeren kører men styrer ikke pinnen
    OCR1A   = 0;
}

// f = frekvens i Hz. 0 = stilhed.
void buzzer_tone(uint16_t f)
{
    if (f == 0) {
        TCCR1A &= ~(1 << COM1A0);           // Afkobl timer fra pinnen
        PORTB  &= ~(1 << PB2);              // Hold pinnen lav
    } else {
        OCR1A  = (F_CPU / (2UL * 8UL * f)) - 1;
        TCCR1A |= (1 << COM1A0);            // Toggle OC1A ved compare match
    }
}
