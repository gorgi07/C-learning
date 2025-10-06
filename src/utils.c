#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void die_oom(void) {
    fprintf(stderr, "[ERROR] Not enough memory.\n");
    exit(EXIT_FAILURE);
}

char* my_strdup(const char* s) {
    if (!s) return NULL;
    size_t n = strlen(s);
    char* p = (char*)malloc(n + 1);
    if (!p) die_oom();
    memcpy(p, s, n + 1);
    return p;
}

char* read_line(const char* prompt) {
    if (prompt) { printf("%s", prompt); fflush(stdout); }
    size_t cap = 128, len = 0;
    char* buf = (char*)malloc(cap);
    if (!buf) die_oom();

    int ch;
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (len + 1 >= cap) {
            cap *= 2;
            char* tmp = (char*)realloc(buf, cap);
            if (!tmp) { free(buf); die_oom(); }
            buf = tmp;
        }
        buf[len++] = (char)ch;
    }
    buf[len] = '\0';
    return buf;
}

void trim_inplace(char* s) {
    if (!s) return;
    size_t n = strlen(s);
    size_t i = 0;
    while (i < n && isspace((unsigned char)s[i])) i++;
    size_t j = n;
    while (j > i && isspace((unsigned char)s[j - 1])) j--;
    if (i > 0) memmove(s, s + i, j - i);
    s[j - i] = '\0';
}

char* tolower_dup(const char* s) {
    size_t n = strlen(s);
    char* out = (char*)malloc(n + 1);
    if (!out) die_oom();
    for (size_t i = 0; i < n; ++i) out[i] = (char)tolower((unsigned char)s[i]);
    out[n] = '\0';
    return out;
}

bool contains_icase(const char* hay, const char* needle) {
    if (!hay || !needle || !*needle) return false;
    char* h = tolower_dup(hay);
    char* n = tolower_dup(needle);
    bool found = strstr(h, n) != NULL;
    free(h); free(n);
    return found;
}

char* normalize_word(const char* start, size_t len) {
    if (!start || len == 0) return NULL;
    size_t a = 0, b = len;
    while (a < b && !isalnum((unsigned char)start[a])) a++;
    while (b > a && !isalnum((unsigned char)start[b - 1])) b--;
    if (b <= a) return NULL;
    size_t out_len = b - a;
    char* out = (char*)malloc(out_len + 1);
    if (!out) die_oom();
    for (size_t i = 0; i < out_len; ++i)
        out[i] = (char)tolower((unsigned char)start[a + i]);
    out[out_len] = '\0';
    return out;
}

static bool is_leap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

bool is_all_digits(const char* s) {
    if (!s || !*s) return false;
    for (const unsigned char* p = (const unsigned char*)s; *p; ++p)
        if (!isdigit(*p)) return false;
    return true;
}

bool validate_date_yyyy_mm_dd(const char* s) {
    if (!s) return false;
    if (strlen(s) != 10) return false;
    if (s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)s[i])) return false;
    }
    int year = (s[0] - '0') * 1000 + (s[1] - '0') * 100 + (s[2] - '0') * 10 + (s[3] - '0');
    int month = (s[5] - '0') * 10 + (s[6] - '0');
    int day = (s[8] - '0') * 10 + (s[9] - '0');

    if (year <= 0) return false;
    if (month < 1 || month > 12) return false;
    static const int mdays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    int maxd = mdays[month - 1];
    if (month == 2 && is_leap(year)) maxd = 29;
    return day >= 1 && day <= maxd;
}
