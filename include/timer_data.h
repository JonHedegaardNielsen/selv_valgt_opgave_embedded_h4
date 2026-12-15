#ifndef TIMER_DATA_H
#define TIMER_DATA_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
  uint16_t tone;     /* alarmfrekvens i Hz, 0 = ingen lyd */
  uint16_t duration; /* alarmvarighed i ms */
} TimeData;

void take_second(TimeData *time);
bool is_timer_done(TimeData *time_data);

#endif
