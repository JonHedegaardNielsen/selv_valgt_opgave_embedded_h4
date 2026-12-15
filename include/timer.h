#ifndef TIMER_H
#define TIMER_H
#include <stdbool.h>
#include "timer_data.h"

typedef struct {
  TimeData **time_datas;
  uint16_t count;
  uint16_t size;
} TimeDatas;

extern TimeDatas *time_datas;

void print_time_datas(const TimeDatas *const time_datas);
void dealloc_time_data(TimeDatas* time_datas);
bool add_time_data(TimeData *time_data);
void timer1_init(TimeData *time);
bool clear_time_datas(TimeDatas *time_datas);
bool save_time_datas(const TimeDatas *time_datas);
bool load_time_datas(TimeDatas *time_datas);
#endif