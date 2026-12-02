#ifndef TIMER_DATA_H
#define TIMER_DATA_H
#include <stdint.h>
typedef struct {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
} TimeData;
void take_second(TimeData *time);
#endif
