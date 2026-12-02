
#include "../include/timer_data.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
TimeData *parse_Time(char string[]) {
  char *hour_token = strtok(string, ":");
  char *minutes_token = strtok(NULL, ":");
  char *seconds_token = strtok(NULL, ":");
  if (hour_token == NULL || minutes_token == NULL || seconds_token == NULL) {
    return NULL;
  }
  char *hour_succes_string;
  char *minutes_succes_string;
  char *seconds_succes_string;
  uint16_t hours = strtol(string, &hour_succes_string, 10);
  uint16_t minutes = strtol(string, &minutes_succes_string, 10);
  uint16_t seconds = strtol(string, &seconds_succes_string, 10);
  if (*hour_succes_string != '\0' || *minutes_succes_string != '\0' ||
      *seconds_succes_string != '\0') {
    return NULL;
  }
  TimeData *timedata = malloc(sizeof(TimeData));
  *timedata =
      (TimeData){.hours = hours, .minutes = minutes, .seconds = seconds};
  return timedata;
}
