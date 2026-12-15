#include "../include/time_parser.h"
#include "../include/timer.h"
#include "../include/uart.h"
#include <avr/io.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <util/delay.h>
void main_loop(TimeDatas *time_datas) {
  uart0_puts("System ready. Commands: clear, add, print, save, load\r\n");
  DDRD |= (1 << PD2); // PD2 som output
  PORTD |= (1 << PD2);
  while (true) {
    String *input = uart0_get_string();
    uart0_puts("\r\n");
    if (input == NULL) {
      return;
    }
    if (strcmp(input->str, "clear") == 0) {
      clear_time_datas(time_datas);
    } else if (strcmp(input->str, "add") == 0) {
      uart0_puts("give time to add\r\n");
      String *time_as_string = uart0_get_string();
      uart0_puts("\r\n");
      if (time_as_string != NULL) {
        TimeData *time_data = parse_Time(time_as_string->str);
        if (time_data != NULL) {
          add_time_data(time_data);
        } else {
          uart0_puts("incorrect time\r\n");
        }
        free(time_as_string->str);
        free(time_as_string);
      }
    } else if (strcmp(input->str, "print") == 0) {
      print_time_datas(time_datas);
    } else if (strcmp(input->str, "save") == 0) {
      if (save_time_datas(time_datas)) {
        uart0_puts("saved\r\n");
      } else {
        uart0_puts("save failed\r\n");
      }
    } else if (strcmp(input->str, "load") == 0) {
      if (load_time_datas(time_datas)) {
        uart0_puts("loaded\r\n");
      } else {
        uart0_puts("no saved data\r\n");
      }
    } else {
      uart0_puts("not a command\r\n");
    }
    free(input->str);
    free(input);
  }
}
