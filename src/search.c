#include "search.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* локальный компаратор */
static int cmp_search_result(const void* a, const void* b) {
    const SearchResult* x = (const SearchResult*)a;
    const SearchResult* y = (const SearchResult*)b;
    if (x->score != y->score) return (y->score - x->score);
    const char* xt = book_get_title(x->book);
    const char* yt = book_get_title(y->book);
    return strcmp(xt, yt);
}

void search_result_free_array(SearchResult* arr, int n) {
    if (!arr) return;
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < arr[i].ann_kw_count; ++k) free(arr[i].ann_kw[k]);
        free(arr[i].ann_kw);
    }
    free(arr);
}

char** parse_unique_keywords(const char* line, int* out_count) {
    *out_count = 0;
    if (!line) return NULL;

    size_t cap = 8;
    char** words = (char**)malloc(cap * sizeof(char*));
    if (!words) die_oom();

    const char* p = line;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p) break;

        const char* start = p;
        while (*p && !isspace((unsigned char)*p)) p++;
        size_t len = (size_t)(p - start);

        char* w = normalize_word(start, len);
        if (!w) continue;

        bool dup = false;
        for (int i = 0; i < *out_count; ++i)
            if (strcmp(words[i], w) == 0) { dup = true; break; }

        if (!dup) {
            if ((size_t)(*out_count) >= cap) {
                cap *= 2;
                char** tmp = (char**)realloc(words, cap * sizeof(char*));
                if (!tmp) { free(w); for (int j = 0; j < *out_count; ++j) free(words[j]); free(words); die_oom(); }
                words = tmp;
            }
            words[*out_count] = w;
            (*out_count)++;
        }
        else {
            free(w);
        }
    }

    if (*out_count == 0) { free(words); return NULL; }
    return words;
}

SearchResult* catalog_search(const Catalog* c, char** keywords, int kw_count, int* out_nres) {
    *out_nres = 0;
    if (!keywords || kw_count == 0 || c->size == 0) return NULL;

    SearchResult* tmp = (SearchResult*)calloc(c->size, sizeof(SearchResult));
    if (!tmp) die_oom();
    int used = 0;

    for (const struct BookNode* n = catalog_head(c); n; n = booknode_next(n)) {
        Book* b = booknode_book(n);
        int score = 0;
        bool any_ann = false;

        char** ann_list = NULL;
        int ann_count = 0;
        int ann_cap = 0;

        for (int i = 0; i < kw_count; ++i) {
            const char* kw = keywords[i];

            bool matched = false;
            if (contains_icase(book_get_title(b), kw))        matched = true;
            else if (contains_icase(book_get_author(b), kw))  matched = true;
            else if (contains_icase(book_get_isbn(b), kw))    matched = true;

            if (contains_icase(book_get_annotation(b), kw)) {
                matched = true;
                any_ann = true;

                if (ann_count >= ann_cap) {
                    ann_cap = ann_cap == 0 ? 4 : ann_cap * 2;
                    char** tmpa = (char**)realloc(ann_list, ann_cap * sizeof(char*));
                    if (!tmpa) {
                        for (int z = 0; z < ann_count; ++z) free(ann_list[z]);
                        free(ann_list);
                        free(tmp);
                        die_oom();
                    }
                    ann_list = tmpa;
                }
                ann_list[ann_count++] = my_strdup(kw);
            }

            if (matched) score++;
        }

        if (score > 0) {
            tmp[used].book = b;
            tmp[used].score = score;
            tmp[used].any_in_annotation = any_ann;
            tmp[used].ann_kw = ann_list;
            tmp[used].ann_kw_count = ann_count;
            used++;
        }
        else {
            for (int z = 0; z < ann_count; ++z) free(ann_list[z]);
            free(ann_list);
        }
    }

    if (used == 0) { free(tmp); return NULL; }

    qsort(tmp, (size_t)used, sizeof(SearchResult), cmp_search_result);

    SearchResult* out = (SearchResult*)malloc(sizeof(SearchResult) * (size_t)used);
    if (!out) { search_result_free_array(tmp, used); die_oom(); }
    memcpy(out, tmp, sizeof(SearchResult) * (size_t)used);
    free(tmp);

    *out_nres = used;
    return out;
}
