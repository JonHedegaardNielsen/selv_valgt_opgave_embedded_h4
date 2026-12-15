#include "../include/ProjectDefines.h"
#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

// f = frekvens i Hz. 0 = stilhed.
void  buzzer_tone(unsigned int frequency, unsigned int duration) {
  unsigned long period = 1000000UL / frequency;
  unsigned long halfPeriod = period / 2;
  unsigned long cycles = (unsigned long)frequency * duration / 1000;

  DDRB |= (1 << PB0);
  for (unsigned long i = 0; i < cycles; i++) {
    PORTB |= (1 << PB0);

    for (unsigned long j = 0; j < halfPeriod; j++)
      _delay_us(1);

    PORTB &= ~(1 << PB0);

    for (unsigned long j = 0; j < halfPeriod; j++)
      _delay_us(1);
  }
  DDRB &= ~(1 << PB0);
}
