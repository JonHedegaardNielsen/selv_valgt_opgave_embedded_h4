#include "../include/time_parser.h"
#include "../include/timer.h"
#include "../include/uart.h"
#include <avr/io.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <util/delay.h>

static bool parse_u16(const char *str, uint16_t *out) {
  if (str == NULL || *str == '\0') {
    return false;
  }
  uint32_t value = 0;
  for (const char *p = str; *p != '\0'; p++) {
    if (*p < '0' || *p > '9') {
      return false;
    }
    value = value * 10UL + (uint32_t)(*p - '0');
    if (value > 0xFFFFUL) {
      return false;
    }
  }
  *out = (uint16_t)value;
  return true;
}

static bool read_u16(const char *prompt, uint16_t *out) {
  uart0_puts(prompt);
  String *input = uart0_get_string();
  uart0_puts("\r\n");
  if (input == NULL) {
    return false;
  }
  bool ok = parse_u16(input->str, out);
  free(input->str);
  free(input);
  return ok;
}

void main_loop(TimeDatas *time_datas) {
  uart0_puts("System klar. Kommandoer: clear, add, print, save, load\r\n");
  while (true) {
    String *input = uart0_get_string();
    uart0_puts("\r\n");
    if (input == NULL) {
      return;
    }
    if (strcmp(input->str, "clear") == 0) {
      clear_time_datas(time_datas);
    } else if (strcmp(input->str, "add") == 0) {
      uart0_puts("angiv tid som sekunder:minutter:timer (fx 10:30:1)\r\n");
      String *time_as_string = uart0_get_string();
      uart0_puts("\r\n");
      if (time_as_string != NULL) {
        TimeData *time_data = parse_Time(time_as_string->str);
        free(time_as_string->str);
        free(time_as_string);
        if (time_data == NULL) {
          uart0_puts("forkert tid\r\n");
        } else {
          uint16_t tone = 0;
          uint16_t duration = 0;
          if (!read_u16("angiv tone i Hz (0 = ingen lyd)\r\n", &tone)) {
            uart0_puts("forkert tone\r\n");
            free(time_data);
          } else if (!read_u16("angiv varighed i ms\r\n", &duration) ||
                     duration == 0) {
            uart0_puts("forkert varighed\r\n");
            free(time_data);
          } else {
            time_data->tone = tone;
            time_data->duration = duration;
            if (!add_time_data(time_data)) {
              uart0_puts("kunne ikke tilføje timer\r\n");
              free(time_data);
            }
          }
        }
      }
    } else if (strcmp(input->str, "print") == 0) {
      print_time_datas(time_datas);
    } else if (strcmp(input->str, "save") == 0) {
      if (save_time_datas(time_datas)) {
        uart0_puts("gemt\r\n");
      } else {
        uart0_puts("gemning mislykkedes\r\n");
      }
    } else if (strcmp(input->str, "load") == 0) {
      if (load_time_datas(time_datas)) {
        uart0_puts("indlæst\r\n");
      } else {
        uart0_puts("ingen gemte data\r\n");
      }
    } else {
      uart0_puts("ikke en kommando\r\n");
    }
    free(input->str);
    free(input);
  }
}
