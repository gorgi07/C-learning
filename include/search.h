#ifndef SEARCH_H
#define SEARCH_H

#include <stdbool.h>
#include "catalog.h"   /* чтобы знать typedef Catalog */
#include "book.h"      /* чтобы знать Book (для поля в результате) */

typedef struct {
    Book* book;
    int   score;
    bool  any_in_annotation;
    char** ann_kw;
    int   ann_kw_count;
} SearchResult;

char** parse_unique_keywords(const char* line, int* out_count);
SearchResult* catalog_search(const Catalog* c, char** keywords, int kw_count, int* out_nres);
void          search_result_free_array(SearchResult* arr, int n);

#endif /* SEARCH_H */
