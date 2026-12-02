#include <stdbool.h>
#include <stdint.h>
typedef struct {
  uint8_t seconds;
  uint8_t minutes;
  uint8_t hours;
  uint16_t tone;
} TimeData;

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
