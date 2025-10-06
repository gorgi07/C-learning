#include "ui.h"
#include "catalog.h"
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>



int main(void) {
    Catalog catalog;
    catalog_init(&catalog);

    for (;;) {
        print_menu();
        char* choice_line = read_line(NULL);
        trim_inplace(choice_line);
        int choice = atoi(choice_line);
        free(choice_line);

        switch (choice) {
        case 1: op_add_book(&catalog); break;
        case 2: op_get_by_isbn(&catalog); break;
        case 3: op_search(&catalog); break;
        case 4:
            catalog_free(&catalog);
            printf("Completion of work.\n");
            return 0;
        default:
            printf("Please enter a number 1-4.\n");
            break;
        }
    }
    return 0;
}
