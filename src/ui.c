#include "ui.h"
#include "utils.h"
#include "book.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>


void op_add_book(Catalog* c) {
    char* title = read_line("Enter a title: ");          trim_inplace(title);
    while (!title || !*title) { free(title); puts("The title cannot be empty. Please re-enter."); title = read_line("Enter a title: "); trim_inplace(title); }

    char* author = read_line("Enter the author: ");      trim_inplace(author);
    while (!author || !*author) { free(author); puts("The author cannot be empty. Please re-enter."); author = read_line("Enter the author: "); trim_inplace(author); }

    char* isbn = read_line("Enter ISBN (numbers only): "); trim_inplace(isbn);
    while (!is_all_digits(isbn)) { free(isbn); puts("ISBN must contain only numbers. Please re-enter."); isbn = read_line("Enter ISBN (numbers only): "); trim_inplace(isbn); }

    char* pub_date = read_line("Enter the publication date (YYYY-MM-DD format): "); trim_inplace(pub_date);
    while (!validate_date_yyyy_mm_dd(pub_date)) { free(pub_date); puts("Invalid date format (Date must exist). Please retry."); pub_date = read_line("Enter the publication date (YYYY-MM-DD format): "); trim_inplace(pub_date); }

    char* annotation = read_line("Enter annotation (one line): "); trim_inplace(annotation);
    if (!annotation) annotation = my_strdup("");

    Book* existing = catalog_find_by_isbn(c, isbn);
    if (existing) {
        printf("A book with this ISBN already exists:\n");
        book_print_full(existing);
        printf("\nReplace the data with the entered ones? (y/n): ");
        int ch = 0; do { ch = getchar(); } while (ch == '\n' || ch == '\r');
        int d; while ((d = getchar()) != '\n' && d != EOF) {}

        if (ch == 'y' || ch == 'Y') {
            book_set_title(existing, title);
            book_set_author(existing, author);
            book_set_annotation(existing, annotation);
            book_set_pub_date(existing, pub_date);
            printf("Data updated successfully.\n");
        }
        else {
            printf("Data update cancelled.\n");
        }
    }
    else {
        Book* b = book_create(title, author, annotation, isbn, pub_date);
        catalog_add_book(c, b);
        printf("The book has been added to the catalogue.\n");
    }

    free(title); free(author); free(annotation); free(isbn); free(pub_date);
}

void op_get_by_isbn(Catalog* c) {
    char* isbn = read_line("Enter ISBN: "); trim_inplace(isbn);
    Book* b = catalog_find_by_isbn(c, isbn);
    if (b) { printf("\nBook information:\n"); book_print_full(b); }
    else { printf("Book with ISBN '%s' not found.\n", isbn); }
    free(isbn);
}

void op_search(Catalog* c) {
    char* line = read_line("Enter keywords (separated by spaces): "); trim_inplace(line);

    int kw_count = 0;
    char** keywords = parse_unique_keywords(line, &kw_count);
    if (!keywords || kw_count == 0) {
        printf("Keywords not recognized.\n");
        free(line);
        if (keywords) { for (int i = 0; i < kw_count; ++i) free(keywords[i]); free(keywords); }
        return;
    }

    int nres = 0;
    SearchResult* res = catalog_search(c, keywords, kw_count, &nres);

    if (!res || nres == 0) {
        printf("No matches found.\n");
    }
    else {
        printf("Results (in descending order of number of matching keywords):\n");
        for (int i = 0; i < nres; ++i) {
            printf("%d) ", i + 1);
            book_print_brief(res[i].book);
            printf(" | Coincidences: %d", res[i].score);
            if (res[i].any_in_annotation) {
                printf(" | Matches in the annotation: ");
                for (int k = 0; k < res[i].ann_kw_count; ++k)
                    printf("%s%s", res[i].ann_kw[k], (k + 1 < res[i].ann_kw_count ? ", " : ""));
            }
            printf("\n");
        }
    }

    search_result_free_array(res, nres);
    for (int i = 0; i < kw_count; ++i) free(keywords[i]);
    free(keywords);
    free(line);
}

void print_menu(void) {
    printf("\n===== BOOK CATALOG =====\n");
    printf("1. Add a book to the catalog\n");
    printf("2. Get book information by ISBN\n");
    printf("3. Find a book by keywords\n");
    printf("4. Exit\n");
    printf("> ");
}
