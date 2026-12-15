#include <avr/interrupt.h>
#include "include/timer.h"
#include "include/main_loop.h"
#include "include/timer_data.h"
#include "include/uart.h"
#include <stdlib.h>
#define F_CPU 16000000UL
#define BAUD 9600
#include "include/buzzer.h"
#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

int main(void) {
  // Initialize the global pointer that the ISR uses
  time_datas = malloc(sizeof(TimeDatas));
  if (time_datas == NULL) {
    while(1); // Halt on allocation failure
  }
  
  time_datas->count = 0;
  time_datas->size = 2;
  time_datas->time_datas = malloc(sizeof(TimeData *) * 2);
  if (time_datas->time_datas == NULL) {
    free(time_datas);
    while(1); // Halt on allocation failure
  }

  timer1_init(NULL);

  uart0_init();
  uart1_init();

  load_time_datas(time_datas);

  sei();

  main_loop(time_datas);

  dealloc_time_data(time_datas);
  free(time_datas);
  return 0;
}
