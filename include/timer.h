#ifndef TIMER_H
#define TIMER_H

#include "timer_data.h"
typedef struct {
  TimeData **time_datas;
  uint16_t count;
  uint16_t size;
} TimeDatas;

void dealloc_time_data(TimeDatas* time_datas);
bool add_time_data(TimeData *time_data);
void timer1_init(TimeData *time);
bool clear_time_datas(TimeDatas *time_datas);
#endif
