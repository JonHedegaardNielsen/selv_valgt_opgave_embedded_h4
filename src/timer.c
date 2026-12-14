#include "../include/ProjectDefines.h"
#include "../include/buzzer.h"
#include "../include/timer_data.h"
#include "../include/uart.h"
#include <avr/interrupt.h>
#include <avr/io.h>

#include "../include/timer.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define TIMER1_PRESCALER 1024UL
#define TIMER1_COMPARE_VALUE ((F_CPU / TIMER1_PRESCALER) - 1UL)
void dealloc_time_data(TimeDatas *time_datas) {
  for (size_t i = 0; i < time_datas->count; i++) {
    free(time_datas->time_datas[i]);
  }
  free(time_datas->time_datas);
}

bool clear_time_datas(TimeDatas *time_datas) {
  for (size_t i = 0; i < time_datas->count; i++) {
    free(time_datas->time_datas[i]);
  }
  TimeData **temp = realloc(time_datas->time_datas, sizeof(TimeData *) * 2);
  if (temp == NULL) {
    return false;
  }
  time_datas->time_datas = temp;
  time_datas->count = 0;
  time_datas->size = 2;
  return true;
}

void print_time_datas(const TimeDatas *const time_datas) {
  char buffer[32];
  for (size_t i = 0; i < time_datas->count; i++) {
    snprintf(buffer, 32, "%uS:%uM:%uH\r\n", time_datas->time_datas[i]->seconds,
             time_datas->time_datas[i]->minutes,
             time_datas->time_datas[i]->hours);
    uart0_puts(buffer);
  }
}
TimeDatas *time_datas;

bool add_time_data(TimeData *time_data) {
  if (time_datas->count == time_datas->size) {
    const uint16_t new_size = time_datas->size == 0 ? 2 : time_datas->size * 2;
    TimeData **const temp =
        realloc(time_datas->time_datas, new_size * sizeof(TimeData *));
    if (temp == NULL) {
      return false;
    }
    time_datas->time_datas = temp;
    time_datas->size = new_size;
  }
  time_datas->time_datas[time_datas->count] = time_data;
  time_datas->count++;
  return true;
}
bool remove_time_data(uint16_t index) {
  if (index >= time_datas->count) {
    return false;
  }
  for (size_t i = index + 1; i < time_datas->count; i++) {
    time_datas[i - 1] = time_datas[i];
  }

  time_datas->time_datas[time_datas->count] = NULL;
  time_datas->count--;
  return true;
}

void timer1_init(TimeData *time) {
  TCCR1A = 0x00; // CTC mode (WGM12 sættes i TCCR1B)
  /* Assign, don't OR: buzzer_init() may already have set CS11. */
  TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10); // CTC, 1024 prescaler
  TCNT1 = 0;                                         // start forfra
  TIFR1 = (1 << OCF1A);         // ryd evt. ventende compare-flag
  OCR1A = TIMER1_COMPARE_VALUE; // tid = 1 sekund
  TIMSK1 |= (1 << OCIE1A);      // interrupt når OCR1A nås
}

ISR(TIMER1_COMPA_vect) {
  for (uint16_t i = 0; time_datas->count > i; i++) {
    take_second(time_datas->time_datas[i]);
    if (is_timer_done(time_datas->time_datas[i])) {
      buzzer_tone(time_datas->time_datas[i]->tone, 500);
      buzzer_tone(200, 10000);
      time_datas->time_datas[i] = NULL;
      time_datas->count--;
      free(time_datas->time_datas[i]);
    }
  }
}
