#define _POSIX_C_SOURCE 200809L
#define PATTERN_CAPACITY 10
#define FILE_CAPACITY 5
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
  bool e, i, v, c, l, n, h, s, f, o;
  char** patterns;
  int pattern_count;
  int pattern_capacity;
  char** file_patterns;
  int file_count;
  int file_capacity;
} Flags;

typedef struct {
  bool matched;  // строка совпала (для -c)
  bool selected;
  int error;
} LineResult;

int flags_init(Flags* flags);
int parse_flags(int argc, char* argv[], Flags* flags);
void memory_free(Flags* flags);
int data_recording(char*** array, int* count, int* capacity, char* data);
int memory_allocation(char*** array, int count, int* capacity);
int load_patterns_from_files(Flags* flags);
int reading_from_file(FILE* f, char** string, size_t* len);
int open_file(FILE** f, char* file_name);
int compile_patterns(Flags* flags, regex_t** templates);
void reg_memory_free(int quantity, regex_t* sem_tem);
int run_search(int argc, char* argv[], Flags* flags, regex_t* sample_templates);
int process_file(char* filename, int file_count, Flags* flags, regex_t* sam_tem,
                 bool* found);
LineResult process_line(const char* string, int line_num, const char* filename,
                        int file_count, Flags* flags, regex_t* sam_tem);

int main(int argc, char* argv[]) {
  Flags flags;
  if (flags_init(&flags) != 0) {
    return 2;
  }

  if (parse_flags(argc, argv, &flags) != 0) {
    memory_free(&flags);
    return 2;
  }

  if (optind == argc || ((!flags.e && !flags.f) && optind + 1 == argc)) {
    fprintf(stderr, "Недостаточно аргументов.\n");
    memory_free(&flags);
    return 2;
  }

  if (!flags.e && !flags.f) {
    if (data_recording(&flags.patterns, &flags.pattern_count,
                       &flags.pattern_capacity, argv[optind]) != 0) {
      memory_free(&flags);
      return 2;
    }
    optind++;
  }

  if (load_patterns_from_files(&flags) != 0) {
    memory_free(&flags);
    return 2;
  }

  regex_t* sample_templates;
  if (compile_patterns(&flags, &sample_templates) != 0) {
    memory_free(&flags);
    return 2;
  }

  int return_code = run_search(argc, argv, &flags, sample_templates);

  reg_memory_free(flags.pattern_count, sample_templates);
  memory_free(&flags);

  return return_code;
}

int flags_init(Flags* flags) {
  *flags = (Flags){false};
  flags->pattern_capacity = PATTERN_CAPACITY;
  flags->patterns = calloc(flags->pattern_capacity, sizeof(char*));
  if (flags->patterns == NULL) {
    fprintf(stderr, "Ошибка выделения памяти\n");
    return 2;
  }

  flags->file_capacity = FILE_CAPACITY;
  flags->file_patterns = calloc(flags->file_capacity, sizeof(char*));
  if (flags->file_patterns == NULL) {
    fprintf(stderr, "Ошибка выделения памяти\n");
    free(flags->patterns);
    return 2;
  }
  return 0;
}

int parse_flags(int argc, char* argv[], Flags* flags) {
  opterr = 0;
  int c = 0;
  while ((c = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (c) {
      case 'o':
        flags->o = true;
        break;
      case 'i':
        flags->i = true;
        break;
      case 'v':
        flags->v = true;
        break;
      case 'c':
        flags->c = true;
        break;
      case 'l':
        flags->l = true;
        break;
      case 'n':
        flags->n = true;
        break;
      case 'h':
        flags->h = true;
        break;
      case 's':
        flags->s = true;
        break;
      case 'f': {
        flags->f = true;
        if (data_recording(&flags->file_patterns, &flags->file_count,
                           &flags->file_capacity, optarg) != 0) {
          return 2;
        }

      } break;
      case 'e': {
        flags->e = true;
        if (data_recording(&flags->patterns, &flags->pattern_count,
                           &flags->pattern_capacity, optarg) != 0) {
          return 2;
        }

      } break;
      case '?':
        if (optopt == 'e' || optopt == 'f') {
          fprintf(stderr, "Отсутствует обязательный аргумент для -%c\n",
                  optopt);
          return 2;
        } else {
          fprintf(stderr, "Неизвестный ключ -%c\n", optopt);
          return 2;
        }
    }
  }

  return 0;
}

void memory_free(Flags* flags) {
  for (int i = 0; i < flags->pattern_count; i++) {
    free(flags->patterns[i]);
  }
  for (int i = 0; i < flags->file_count; i++) {
    free(flags->file_patterns[i]);
  }

  free(flags->patterns);
  free(flags->file_patterns);
}

int data_recording(char*** array, int* count, int* capacity, char* data) {
  if (memory_allocation(array, *count, capacity) != 0) {
    return 2;
  }
  char* new_entry = strdup(data);
  if (new_entry == NULL) {
    fprintf(stderr, "Запись не удалась.\n");
    return 2;
  }
  (*array)[*count] = new_entry;
  (*count)++;
  return 0;
}

int memory_allocation(char*** array, int count, int* capacity) {
  if (count + 1 > *capacity) {
    int new_capacity = *capacity * 2;
    char** new_array = realloc(*array, new_capacity * sizeof(char*));
    if (new_array == NULL) {
      fprintf(stderr, "Ошибка выделения памяти.\n");
      return 2;
    }
    *array = new_array;
    *capacity = new_capacity;
  }
  return 0;
}

int load_patterns_from_files(Flags* flags) {
  for (int i = 0; i < flags->file_count; i++) {
    FILE* f = NULL;
    int return_code = open_file(&f, flags->file_patterns[i]);
    if (return_code != 0) {
      fprintf(stderr, "Не верное имя файла или файл отсутствует.\n");
      return return_code;
    }

    char* string = NULL;
    size_t len = 0;
    while ((return_code = reading_from_file(f, &string, &len)) == 0) {
      return_code = data_recording(&flags->patterns, &flags->pattern_count,
                                   &flags->pattern_capacity, string);
      if (return_code != 0) {
        fclose(f);
        free(string);
        return return_code;
      }
    }
    fclose(f);
    free(string);
  }
  return 0;
}

int reading_from_file(FILE* f, char** string, size_t* len) {
  int return_code = 0;
  if (getline(string, len, f) == -1) {
    if (feof(f)) {
      return_code = 1;
    } else {
      return_code = 2;
    }
    return return_code;
  }
  (*string)[strcspn((*string), "\n")] = '\0';
  return 0;
}

int open_file(FILE** f, char* file_name) {
  *f = fopen(file_name, "r");
  if (*f == NULL) {
    return 2;
  }
  return 0;
}

int compile_patterns(Flags* flags, regex_t** semp_temp) {
  *semp_temp = NULL;
  if (flags->pattern_count != 0) {
    *semp_temp = malloc(flags->pattern_count * sizeof(regex_t));
    if (*semp_temp == NULL) {
      fprintf(stderr, "Ошибка выделения памяти.\n");
      return 2;
    }

    for (int i = 0; i < flags->pattern_count; i++) {
      int return_code = regcomp(&(*semp_temp)[i], flags->patterns[i],
                                flags->i ? REG_ICASE : 0);
      if (return_code != 0) {
        fprintf(stderr, "Ошибка компиляции шаблона.\n");
        reg_memory_free(i, *semp_temp);
        *semp_temp = NULL;
        return 2;
      }
    }
  }
  return 0;
}

void reg_memory_free(int quantity, regex_t* sem_tem) {
  for (int i = 0; i < quantity; i++) {
    regfree(&sem_tem[i]);
  }
  free(sem_tem);
}

int run_search(int argc, char* argv[], Flags* flags, regex_t* sam_tem) {
  int status = 0;
  bool found = false;
  int file_count = argc - optind;
  for (int i = optind; i < argc; i++) {
    int return_code = process_file(argv[i], file_count, flags, sam_tem, &found);
    if (return_code == 2) status = 2;
  }
  if (status == 2) return 2;
  return found ? 0 : 1;
}

int process_file(char* filename, int file_count, Flags* flags, regex_t* sam_tem,
                 bool* found) {
  FILE* f = NULL;
  if (open_file(&f, filename) != 0) {
    if (!flags->s) {
      fprintf(stderr, "Не верное имя файла или файл отсутствует.\n");
    }
    return 2;
  }

  int count_lines_file = 0;
  int matched = 0;
  char* string = NULL;
  size_t len = 0;
  int return_code = 0;
  while ((return_code = reading_from_file(f, &string, &len)) == 0) {
    count_lines_file++;
    LineResult lr = process_line(string, count_lines_file, filename, file_count,
                                 flags, sam_tem);
    if (lr.error != 0) {
      fclose(f);
      free(string);
      return 2;
    }
    if (lr.matched) matched++;
    if (lr.selected) *found = true;
    if (flags->l && lr.selected) break;
  }
  fclose(f);
  free(string);

  if (flags->c && !flags->l) {
    if (file_count > 1 && !flags->h) {
      printf("%s:", filename);
    }
    if (flags->v) {
      printf("%d\n", count_lines_file - matched);
      if ((count_lines_file - matched) > 0) *found = true;
    } else {
      printf("%d\n", matched);
      if (matched > 0) *found = true;
    }
  }
  return 0;
}

LineResult process_line(const char* string, int line_num, const char* filename,
                        int file_count, Flags* flags, regex_t* sam_tem) {
  LineResult result = {false, false, 0};
  bool not_found = true;

  if (flags->o && !flags->c && !flags->l && !flags->v) {
    int last_match = -1;
    for (int r = 0; r < flags->pattern_count; r++) {
      if (regexec(&sam_tem[r], string, 0, NULL, 0) == 0) {
        last_match = r;
      }
    }
    if (last_match >= 0) {
      not_found = false;
      result.matched = true;
      result.selected = true;
      const char* cursor = string;
      regmatch_t match;
      while (regexec(&sam_tem[last_match], cursor, 1, &match, 0) == 0) {
        int len = match.rm_eo - match.rm_so;
        if (len > 0) {
          if (file_count > 1 && !flags->h) printf("%s:", filename);
          if (flags->n) printf("%d:", line_num);
          printf("%.*s\n", len, cursor + match.rm_so);
        }
        cursor += match.rm_eo;
        if (match.rm_eo == 0) break;
      }
    }
  } else {
    for (int r = 0; r < flags->pattern_count; r++) {
      int rc = regexec(&sam_tem[r], string, 0, NULL, 0);
      if (rc == 0) {
        not_found = false;
        result.matched = true;
        break;
      }
      if (rc != REG_NOMATCH) {
        result.error = 2;
        return result;
      }
    }
    bool selected = flags->v ? not_found : !not_found;
    if (selected) {
      result.selected = true;
      if (flags->l) {
        printf("%s\n", filename);
      } else if (!flags->c) {
        if (file_count > 1 && !flags->h) printf("%s:", filename);
        if (flags->n) printf("%d:", line_num);
        printf("%s\n", string);
      }
    }
  }
  return result;
}
