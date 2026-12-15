#include "../include/ProjectDefines.h"
#include "../include/buzzer.h"
#include "../include/timer_data.h"
#include "../include/uart.h"
#include <avr/eeprom.h>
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

/*
 * EEPROM layout:
 *   0      magic
 *   1      version
 *   2..3   number of timers (little endian)
 *   4..    timer records, 7 bytes each (no struct padding)
 */
#define EEPROM_MAGIC 0xA5
#define EEPROM_VERSION 2
#define EEPROM_MAGIC_ADDR 0
#define EEPROM_VERSION_ADDR 1
#define EEPROM_COUNT_ADDR 2
#define EEPROM_DATA_ADDR 4

typedef struct {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
  uint8_t tone_low;
  uint8_t tone_high;
  uint8_t duration_low;
  uint8_t duration_high;
} EepromTimeData;

#define EEPROM_MAX_TIMERS \
  ((E2END + 1 - EEPROM_DATA_ADDR) / (uint16_t)sizeof(EepromTimeData))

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
  char buffer[72];
  for (size_t i = 0; i < time_datas->count; i++) {
    snprintf(buffer, sizeof(buffer), "%u sek, %u min, %u timer | %u Hz, %u ms\r\n",
             time_datas->time_datas[i]->seconds,
             time_datas->time_datas[i]->minutes,
             time_datas->time_datas[i]->hours,
             time_datas->time_datas[i]->tone,
             time_datas->time_datas[i]->duration);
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

static uint16_t eeprom_read_count(void) {
  return (uint16_t)eeprom_read_byte((const uint8_t *)EEPROM_COUNT_ADDR) |
         ((uint16_t)eeprom_read_byte((const uint8_t *)(EEPROM_COUNT_ADDR + 1))
          << 8);
}

static void eeprom_write_count(uint16_t count) {
  eeprom_update_byte((uint8_t *)EEPROM_COUNT_ADDR, (uint8_t)(count & 0xFF));
  eeprom_update_byte((uint8_t *)(EEPROM_COUNT_ADDR + 1),
                     (uint8_t)(count >> 8));
}

bool save_time_datas(const TimeDatas *time_datas) {
  if (time_datas == NULL || time_datas->count > EEPROM_MAX_TIMERS) {
    return false;
  }

  /* Check the whole list first, so a bad entry cannot wipe a good save. */
  for (uint16_t i = 0; i < time_datas->count; i++) {
    if (time_datas->time_datas[i] == NULL) {
      return false;
    }
  }

  /* Invalidate the magic first: a power loss mid-write must not look valid. */
  eeprom_update_byte((uint8_t *)EEPROM_MAGIC_ADDR, 0x00);

  for (uint16_t i = 0; i < time_datas->count; i++) {
    uint8_t sreg = SREG;
    cli();
    TimeData snapshot = *time_datas->time_datas[i];
    SREG = sreg;

    EepromTimeData record = {
        .seconds = snapshot.seconds,
        .minutes = snapshot.minutes,
        .hours = snapshot.hours,
        .tone_low = (uint8_t)(snapshot.tone & 0xFF),
        .tone_high = (uint8_t)(snapshot.tone >> 8),
        .duration_low = (uint8_t)(snapshot.duration & 0xFF),
        .duration_high = (uint8_t)(snapshot.duration >> 8),
    };
    eeprom_update_block(
        &record, (void *)(uint16_t)(EEPROM_DATA_ADDR + i * sizeof(record)),
        sizeof(record));
  }

  eeprom_write_count(time_datas->count);
  eeprom_update_byte((uint8_t *)EEPROM_VERSION_ADDR, EEPROM_VERSION);
  eeprom_update_byte((uint8_t *)EEPROM_MAGIC_ADDR, EEPROM_MAGIC);
  return true;
}

bool load_time_datas(TimeDatas *time_datas) {
  if (time_datas == NULL) {
    return false;
  }
  if (eeprom_read_byte((const uint8_t *)EEPROM_MAGIC_ADDR) != EEPROM_MAGIC ||
      eeprom_read_byte((const uint8_t *)EEPROM_VERSION_ADDR) !=
          EEPROM_VERSION) {
    return false;
  }

  const uint16_t count = eeprom_read_count();
  if (count > EEPROM_MAX_TIMERS) {
    return false;
  }

  TimeData **new_list = NULL;
  if (count > 0) {
    new_list = malloc(sizeof(TimeData *) * count);
    if (new_list == NULL) {
      return false;
    }
  }

  uint16_t loaded = 0;
  for (; loaded < count; loaded++) {
    EepromTimeData record;
    eeprom_read_block(
        &record, (const void *)(uint16_t)(EEPROM_DATA_ADDR + loaded * sizeof(record)),
        sizeof(record));

    TimeData *time_data = malloc(sizeof(TimeData));
    if (time_data == NULL) {
      break;
    }
    *time_data = (TimeData){
        .seconds = record.seconds,
        .minutes = record.minutes,
        .hours = record.hours,
        .tone = (uint16_t)(record.tone_low |
                           ((uint16_t)record.tone_high << 8)),
        .duration = (uint16_t)(record.duration_low |
                               ((uint16_t)record.duration_high << 8)),
    };
    new_list[loaded] = time_data;
  }

  if (loaded != count) {
    for (uint16_t i = 0; i < loaded; i++) {
      free(new_list[i]);
    }
    free(new_list);
    return false;
  }

  /* Swap with interrupts off so the timer ISR never sees a half-freed list. */
  const uint8_t sreg = SREG;
  cli();
  if (time_datas->time_datas != NULL) {
    for (uint16_t i = 0; i < time_datas->count; i++) {
      free(time_datas->time_datas[i]);
    }
  }
  free(time_datas->time_datas);
  time_datas->time_datas = new_list;
  time_datas->count = count;
  time_datas->size = count;
  SREG = sreg;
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
  for (uint16_t i = 0; i < time_datas->count;) {
    take_second(time_datas->time_datas[i]);
    if (!is_timer_done(time_datas->time_datas[i])) {
      i++;
      continue;
    }

    TimeData *finished = time_datas->time_datas[i];
    if (finished->tone > 0 && finished->duration > 0) {
      buzzer_tone(finished->tone, finished->duration);
    }
    free(finished);

    /* Shift the remaining entries down and re-check the same index. */
    for (uint16_t j = i + 1; j < time_datas->count; j++) {
      time_datas->time_datas[j - 1] = time_datas->time_datas[j];
    }
    time_datas->count--;
  }
}
