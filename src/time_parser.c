
#include "../include/timer_data.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
TimeData *parse_Time(char string[]) {
  char new_string[16];
  strcpy(new_string, string);
  char *seconds_token = strtok(new_string, ":");
  char *minutes_token = strtok(NULL, ":");
  char *hours_token = strtok(NULL, ":");
  if (seconds_token == NULL || minutes_token == NULL || hours_token == NULL) {
    return NULL;
  }
  char *seconds_succes_string;
  char *minutes_succes_string;
  char *hours_succes_string;
  uint16_t seconds = strtol(seconds_token, &seconds_succes_string, 10);
  uint16_t minutes = strtol(minutes_token, &minutes_succes_string, 10);
  uint16_t hours = strtol(hours_token, &hours_succes_string, 10);
  if (*seconds_succes_string != '\0' || *minutes_succes_string != '\0' ||
      *hours_succes_string != '\0') {
    return NULL;
  }
  TimeData *timedata = malloc(sizeof(TimeData));
  if (timedata == NULL){
    return NULL;
  }
  *timedata = (TimeData){.seconds = (uint8_t)seconds, .minutes = (uint8_t)minutes, .hours = (uint8_t)hours};
  return timedata;
}
