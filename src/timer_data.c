#include "../include/timer_data.h"

static void take_hour(TimeData *time) { time->hours--; }

bool is_timer_done(TimeData *time_data) {
  return time_data->seconds == 0 && time_data->minutes == 0 &&
         time_data->hours == 0;
}

static void take_minute(TimeData *time) {
  if (time->minutes == 0) {
    take_hour(time);
    time->minutes = 60;
  }
  time->minutes--;
}

void take_second(TimeData *time) {
  if (time->seconds == 0) {
    take_minute(time);
    time->seconds = 60;
  }
  time->seconds--;
}
