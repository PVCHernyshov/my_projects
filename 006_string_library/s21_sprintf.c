#include <stdarg.h>
#include <stdbool.h>

#include "s21_string.h"

typedef struct {
  bool plus;
  bool minus;
  bool space;
  bool zero;
  bool hash;
  bool h;
  bool l;
  bool L;
  int width;
  int precision;
} Flags;

int s21_sprintf(char* buffer, const char* format, ...) {
  va_list args;
  va_start(args, format);
  int len = 0;
  while (*format != '\0') {
    if (*format == '%') {
      Flags flags = {false};
      flags.width = 0;
      flags.precision = -1;
      format++;
      while (*format == '-' || *format == '+' || *format == ' ' ||
             *format == '0' || *format == '#') {
        switch (*format) {
          case '-': {
            flags.minus = true;
          } break;
          case '+': {
            flags.plus = true;
          } break;
          case ' ': {
            flags.space = true;
          } break;
          case '0': {
            flags.zero = true;
          } break;
          case '#': {
            flags.hash = true;
          } break;
        }
        format++;
      }
      while (*format >= '0' && *format <= '9') {
        flags.width = flags.width * 10 + (*format - '0');
        format++;
      }
      if (*format == '*') {
        flags.width = va_arg(args, int);
        format++;
      }

      switch (*format) {
        case 's': {
          char* str = va_arg(args, char*);
          if (str == S21_NULL) {
            str = "(null)";
          }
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
        case '%': {
          *buffer++ = '%';
          len++;
          format++;
          continue;
        }
      }
    }
    *buffer++ = *format++;
    len++;
  }
  *buffer = '\0';
  return len;
}