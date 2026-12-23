#include <stdarg.h>

#include "s21_string.h"

int s21_sprintf(char* buffer, const char* format, ...) {
  va_list args;
  va_start(args, format);
  int len = 0;
  while (*format != '\0') {
    if (*format == '%') {
      format++;
      switch (*format) {
        case 's': {
          char* str = va_arg(args, char*);
          while (*str != '\0') {
            *buffer++ = *str++;
            len++;
          }
          format++;
          continue;
        }
        case 'd': {
          int number = va_arg(args, int);
          unsigned int num;
          char buf[50] = {0};
          if (number < 0) {
            num = 0 - (unsigned int)number;
          } else {
            num = number;
          }
          if (num == 0) {
            *buffer++ = '0';
            len++;
            format++;
            continue;
          }
          s21_size i = 0;
          for (; num > 0; i++) {
            buf[i] = '0' + (num % 10);
            num /= 10;
          }
          if (number < 0) {
            *buffer++ = '-';
            len++;
          }
          for (s21_size r = 0; r < i; r++) {
            *buffer++ = buf[i - 1 - r];
            len++;
          }
          format++;
          continue;
        }
        case 'u': {
          unsigned int number = va_arg(args, unsigned int);
          char buf[50] = {0};
          if (number == 0) {
            *buffer++ = '0';
            len++;
            format++;
            continue;
          }
          unsigned int i = 0;
          for (; number > 0; i++) {
            buf[i] = '0' + (number % 10);
            number /= 10;
          }
          for (s21_size r = 0; r < i; r++) {
            *buffer++ = buf[i - 1 - r];
            len++;
          }
          format++;
          continue;
        }
        case 'c': {
          char ch = (char)va_arg(args, int);
          *buffer++ = ch;
          len++;
          format++;
          continue;
        }

        default:
          break;
      }
    }
    *buffer++ = *format++;
    len++;
  }
  *buffer = '\0';
  return len;
}