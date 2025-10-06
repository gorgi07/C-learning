#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <stdbool.h>

#if defined(_MSC_VER)
__declspec(noreturn)
#endif
void die_oom(void);

char* my_strdup(const char* s);
char* read_line(const char* prompt);
void  trim_inplace(char* s);

/* Строковые помощники */
char* tolower_dup(const char* s);
bool  contains_icase(const char* hay, const char* needle);

/* Валидации/нормализация */
char* normalize_word(const char* start, size_t len);
bool  is_all_digits(const char* s);
bool  validate_date_yyyy_mm_dd(const char* s);

#endif /* UTILS_H */
