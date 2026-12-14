
#include "../include/timer_data.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

TimeData *parse_Time(const char *string) {
  if (string == NULL) return NULL;

  // Require exactly HH:MM:SS, with two digits per field.
  if (strlen(string) != 8 ||
      string[2] != ':' || string[5] != ':' ||
      string[0] < '0' || string[0] > '9' ||
      string[1] < '0' || string[1] > '9' ||
      string[3] < '0' || string[3] > '9' ||
      string[4] < '0' || string[4] > '9' ||
      string[6] < '0' || string[6] > '9' ||
      string[7] < '0' || string[7] > '9') {
    return NULL;
  }

  uint8_t hours   = (string[6] - '0') * 10 + (string[7] - '0');
  uint8_t minutes = (string[3] - '0') * 10 + (string[4] - '0');
  uint8_t seconds = (string[0] - '0') * 10 + (string[1] - '0');


  if (minutes > 59 || seconds > 59) return NULL;

  TimeData *timedata = malloc(sizeof *timedata);
  if (timedata == NULL) return NULL;

  *timedata = (TimeData){
    .hours = hours,
    .minutes = minutes,
    .seconds = seconds
  };

  return timedata;
}
