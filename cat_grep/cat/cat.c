#define _POSIX_C_SOURCE 200809L
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef struct {
  bool b, E, n, s, T, v;
} Flags;

int print_data(FILE* f, Flags flags, int* lc, int* nelc, int* old_sign,
               int* empty_line);
int parse_flags(int argc, char* argv[], Flags* flags);
void print_caret(int c);
void print_meta(int c);

int main(int argc, char* argv[]) {
  int line_counter = 1;
  int non_empty_line_counter = 1;
  int old_sign = '\n';
  int empty_line = 0;

  FILE* f = stdin;
  int status = 0;
  Flags flags = {false};
  if (parse_flags(argc, argv, &flags) != 0) {
    return 1;
  }

  if (argc == optind) {
    int return_code =
        print_data(f, flags, &line_counter, &non_empty_line_counter, &old_sign,
                   &empty_line);
    if (return_code != 0) {
      fprintf(stderr, "Ошибка чтения ввода.\n");
      status = 1;
    }
  } else {
    for (int i = optind; i < argc; i++) {
      if (strcmp(argv[i], "-") == 0) {
        f = stdin;
        int return_code =
            print_data(f, flags, &line_counter, &non_empty_line_counter,
                       &old_sign, &empty_line);
        if (return_code != 0) {
          fprintf(stderr, "Ошибка чтения ввода.\n");
          status = 1;
        }
        continue;
      }
      f = fopen(argv[i], "r");
      if (f == NULL) {
        perror(argv[i]);
        status = 1;
        continue;
      }
      int return_code =
          print_data(f, flags, &line_counter, &non_empty_line_counter,
                     &old_sign, &empty_line);
      if (return_code != 0) {
        fprintf(stderr, "Ошибка чтения файла %s.\n", argv[i]);
        status = 1;
      }
      fclose(f);
    }
  }

  return status;
}

int print_data(FILE* f, Flags flags, int* lc, int* nelc, int* old_sign,
               int* empty_line) {
  int sign = 0;
  while ((sign = fgetc(f)) != EOF) {
    if (flags.s && (*old_sign == '\n' && sign == '\n')) {
      (*empty_line)++;
      if (*empty_line > 1) {
        *old_sign = sign;
        continue;
      }
    }

    if (flags.s && (*old_sign == '\n' && sign != '\n')) {
      *empty_line = 0;
    }

    if (flags.n && *old_sign == '\n') {
      printf("%6d\t", *lc);
      (*lc)++;
    }

    if (flags.b && *old_sign == '\n' && !(sign == '\n')) {
      printf("%6d\t", *nelc);
      (*nelc)++;
    }

    if (flags.v && (sign == 127 || (sign >= 0 && sign <= 8) ||
                    (sign >= 11 && sign <= 31))) {
      print_caret(sign);
      *old_sign = sign;
      continue;
    }

    if (flags.v && (sign >= 128 && sign <= 255)) {
      print_meta(sign);
      *old_sign = sign;
      continue;
    }

    if (flags.E && sign == '\r') {
      int next_sign = fgetc(f);

      if (next_sign == '\n') {
        putchar('^');
        putchar('M');
        sign = next_sign;
      } else if (next_sign != EOF) {
        ungetc(next_sign, f);
      }
    }

    if (flags.E && sign == '\n') {
      putchar('$');
    }

    if (flags.T && sign == '\t') {
      putchar('^');
      putchar('I');
      *old_sign = sign;
      continue;
    }

    putchar(sign);
    *old_sign = sign;
  }
  if (ferror(f)) {
    return 1;
  } else {
    return 0;
  }
}

int parse_flags(int argc, char* argv[], Flags* flags) {
  opterr = 0;
  int flag = 0;
  while ((flag = getopt(argc, argv, "beEnstTv")) != -1) {
    switch (flag) {
      case 'b':
        flags->b = true;
        if (flags->n == true) {
          flags->n = false;
        }
        break;
      case 'e':
        flags->E = true;
        flags->v = true;
        break;
      case 'E':
        flags->E = true;
        break;
      case 'n':
        if (flags->b == false) {
          flags->n = true;
        }
        break;
      case 's':
        flags->s = true;
        break;
      case 't':
        flags->T = true;
        flags->v = true;
        break;
      case 'T':
        flags->T = true;
        break;
      case 'v':
        flags->v = true;
        break;
      case '?':
        fprintf(stderr, "неизвестный ключ -%c\n", optopt);
        return 1;
    }
  }
  return 0;
}

void print_caret(int c) {
  putchar('^');
  putchar(c == 127 ? '?' : c + 64);
}

void print_meta(int c) {
  int new_c = c - 128;
  putchar('M');
  putchar('-');
  if (new_c == 127)
    print_caret(127);
  else if (new_c < 32)
    print_caret(new_c);
  else
    putchar(new_c);
}