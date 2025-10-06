#ifndef BOOK_H
#define BOOK_H

typedef struct Book {
    char* title;
    char* author;
    char* annotation;
    char* isbn;
    char* pub_date;
} Book;

Book* book_create(char* title, char* author, char* annotation, char* isbn, char* pub_date);
void        book_destroyer(Book* b);

const char* book_get_title(const Book* b);
const char* book_get_author(const Book* b);
const char* book_get_annotation(const Book* b);
const char* book_get_isbn(const Book* b);
const char* book_get_pub_date(const Book* b);

void book_set_title(Book* b, const char* v);
void book_set_author(Book* b, const char* v);
void book_set_annotation(Book* b, const char* v);
void book_set_isbn(Book* b, const char* v);
void book_set_pub_date(Book* b, const char* v);

void book_print_full(Book* b);
void book_print_brief(Book* b);

#endif /* BOOK_H */
