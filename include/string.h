
#ifndef STRING_H
#define STRING_H
#include <stdint.h>
typedef struct {
  char *str;
  uint16_t length;
  uint16_t size;
} String;
#endif
