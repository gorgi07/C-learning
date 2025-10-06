#include "catalog.h"
#include "book.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>

typedef struct BookNode {
    Book* book;
    struct BookNode* next;
} BookNode;

void catalog_init(Catalog* c) {
    c->head = NULL;
    c->size = 0;
}

void catalog_free(Catalog* c) {
    BookNode* cur = c->head;
    while (cur) {
        BookNode* nx = cur->next;
        book_destroyer(cur->book);
        free(cur);
        cur = nx;
    }
    c->head = NULL;
    c->size = 0;
}

void catalog_add_book(Catalog* c, Book* b) {
    BookNode* node = (BookNode*)malloc(sizeof(BookNode));
    if (!node) die_oom();
    node->book = b;
    node->next = NULL;

    if (!c->head) c->head = node;
    else {
        BookNode* t = c->head;
        while (t->next) t = t->next;
        t->next = node;
    }
    c->size++;
}

Book* catalog_find_by_isbn(Catalog* c, const char* isbn) {
    for (BookNode* n = (BookNode*)c->head; n; n = n->next) {
        if (strcmp(book_get_isbn(n->book), isbn) == 0) return n->book;
    }
    return NULL;
}

const struct BookNode* catalog_head(const Catalog* c) {
    return c ? (const BookNode*)c->head : NULL;
}

const struct BookNode* booknode_next(const struct BookNode* n) {
    return n ? ((const BookNode*)n)->next : NULL;
}

struct Book* booknode_book(const struct BookNode* n) {
    return n ? ((const BookNode*)n)->book : NULL;
}
