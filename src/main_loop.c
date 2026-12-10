
#include "../include/time_parser.h"
#include "../include/timer.h"
#include "../include/uart.h"
#include <stddef.h>
#include <string.h>
void main_loop(TimeDatas *time_datas) {
  while (true) {
    String *input = uart0_get_string();
    if (input == NULL) {
      return;
    }
    if (strcmp(input->str, "clear") == 0) {
      clear_time_datas(time_datas);
    } else if (strcmp(input->str, "add") == 0) {
      String *time_as_string = uart1_get_string();
      if (time_as_string == NULL) {
        continue;
      }
      TimeData *time_data = parse_Time(time_as_string->str);
      if (time_data != NULL) {
        add_time_data(time_data);
      }
    } else if (strcmp(input->str, "print") == 0) {
      print_time_datas(time_datas);
    }
  }
}
