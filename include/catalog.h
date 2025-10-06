#ifndef CATALOG_H
#define CATALOG_H

#include <stddef.h>

struct Book;      /* forward */
struct BookNode;  /* forward */

typedef struct Catalog {
    struct BookNode* head;
    size_t size;
} Catalog;

void  catalog_init(Catalog* c);
void  catalog_free(Catalog* c);
void  catalog_add_book(Catalog* c, struct Book* b);
struct Book* catalog_find_by_isbn(Catalog* c, const char* isbn);

/* --- НОВОЕ: безопасный доступ для обхода списка --- */
const struct BookNode* catalog_head(const Catalog* c);
const struct BookNode* booknode_next(const struct BookNode* n);
struct Book* booknode_book(const struct BookNode* n);

#endif /* CATALOG_H */
