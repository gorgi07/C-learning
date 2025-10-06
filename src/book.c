#include "book.h"
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Book* book_create(char* title, char* author, char* annotation, char* isbn, char* pub_date) {
    Book* b = (Book*)calloc(1, sizeof(Book));
    if (!b) die_oom();
    b->title = my_strdup(title ? title : "");
    b->author = my_strdup(author ? author : "");
    b->annotation = my_strdup(annotation ? annotation : "");
    b->isbn = my_strdup(isbn ? isbn : "");
    b->pub_date = my_strdup(pub_date ? pub_date : "");
    return b;
}

void book_destroyer(Book* b) {
    if (!b) return;
    free(b->title);
    free(b->author);
    free(b->annotation);
    free(b->isbn);
    free(b->pub_date);
    free(b);
}

/* getters */
const char* book_get_title(const Book* b) { return b ? b->title : ""; }
const char* book_get_author(const Book* b) { return b ? b->author : ""; }
const char* book_get_annotation(const Book* b) { return b ? b->annotation : ""; }
const char* book_get_isbn(const Book* b) { return b ? b->isbn : ""; }
const char* book_get_pub_date(const Book* b) { return b ? b->pub_date : ""; }

/* setters */
void book_set_title(Book* b, const char* v) { if (!b) return; free(b->title);      b->title = my_strdup(v ? v : ""); }
void book_set_author(Book* b, const char* v) { if (!b) return; free(b->author);     b->author = my_strdup(v ? v : ""); }
void book_set_annotation(Book* b, const char* v) { if (!b) return; free(b->annotation); b->annotation = my_strdup(v ? v : ""); }
void book_set_isbn(Book* b, const char* v) { if (!b) return; free(b->isbn);       b->isbn = my_strdup(v ? v : ""); }
void book_set_pub_date(Book* b, const char* v) { if (!b) return; free(b->pub_date);   b->pub_date = my_strdup(v ? v : ""); }

/* print */
void book_print_full(Book* b) {
    if (!b) return;
    printf("Title            : %s\n", b->title);
    printf("Author           : %s\n", b->author);
    printf("ISBN             : %s\n", b->isbn);
    printf("Publication date : %s\n", b->pub_date);
    printf("Annotation       : %s\n", b->annotation);
}

void book_print_brief(Book* b) {
    if (!b) return;
    printf("«%s» — %s | ISBN: %s | Date: %s", b->title, b->author, b->isbn, b->pub_date);
}
