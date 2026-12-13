avr-gcc -mmcu=atmega328pb -Os -o main.elf main.c src/uart.c src/timer.c src/buzzer.c src/input.c src/main_loop.c src/string_parse.c src/timer_data.c  src/time_parser.c
avr-objcopy -O ihex -R .eeprom main.elf main.hex
avrdude -c xplainedmini \
              -p m328pb \
              -U flash:w:main.hex:i
