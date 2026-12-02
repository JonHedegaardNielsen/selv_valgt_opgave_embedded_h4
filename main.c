#include "include/timer.h"
#include "include/timer_data.h"
#include <stdlib.h>
#define F_CPU 16000000UL
#include "include/buzzer.h"
#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

int main(void) {
  TimeDatas time_datas = {
      .count = 0, .size = 2, .time_datas = malloc(sizeof(TimeData *) * 2)};
  while (1) {
  }
  dealloc_time_data(&time_datas);
}
