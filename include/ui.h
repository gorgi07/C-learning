#ifndef UI_H
#define UI_H

#include "catalog.h"

/* операции меню */
void op_add_book(Catalog* c);
void op_get_by_isbn(Catalog* c);
void op_search(Catalog* c);
void print_menu(void);

#endif /* UI_H */
