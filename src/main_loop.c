
#include "../include/time_parser.h"
#include "../include/timer.h"
#include "../include/uart.h"
#include <stddef.h>
#include <string.h>
void main_loop(TimeDatas *time_datas) {
  while (true) {
    String *input = uart_get_string();
    if (input == NULL) {
      return;
    }
    if (strcmp(input->str, "clear")) {
      clear_time_datas(time_datas);
    }
    if (strcmp(input->str, "add")) {
      String *time_as_string = uart_get_string();
      if (time_as_string == NULL) {
        continue;
      }
      TimeData *time_data = parse_Time(time_as_string->str);
      add_time_data(time_data);
    }
    if (strcmp(input->str, "print")) {
      for (size_t i = 0; i < time_datas->count; i++) {
        print_time_datas(time_datas);
      }
    }
  }
}
