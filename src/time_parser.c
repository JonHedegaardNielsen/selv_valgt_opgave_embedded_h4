
#include "../include/timer_data.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <stdint.h>
#include <stdlib.h>

// Reads 1 or 2 decimal digits into *out and advances *p past them.
static int parse_time_field(const char **p, uint8_t *out) {
    int value = 0;
    int digits = 0;

    while (digits < 2 && **p >= '0' && **p <= '9') {
        value = value * 10 + (**p - '0');
        (*p)++;
        digits++;
    }

    if (digits == 0) return 0;
    *out = (uint8_t)value;
    return 1;
}

// Consumes a ':' if present. Returns 0 without advancing otherwise.
static int expect_colon(const char **p) {
    if (**p != ':') return 0;
    (*p)++;
    return 1;
}

TimeData *parse_Time(const char *string) {
    if (string == NULL) return NULL;

    // Accepts H:M:S, HH:M:S, H:MM:SS, HH:MM:SS (1 or 2 digits per field).
    const char *p = string;
    uint8_t hours, minutes, seconds;

    if (!parse_time_field(&p, &seconds) || !expect_colon(&p) ||
        !parse_time_field(&p, &minutes) || !expect_colon(&p) ||
        !parse_time_field(&p, &hours) || *p != '\0') {
        return NULL;
    }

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
