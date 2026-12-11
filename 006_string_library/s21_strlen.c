#include "s21_string.h"

s21_size s21_strlen(const char* c) {
  s21_size len = 0;
  while ((*c) != '\0') {
    len++;
    c++;
  }
  return len;
}