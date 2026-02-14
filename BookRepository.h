#ifndef BOOK_REPOSITORY_H
#define BOOK_REPOSITORY_H

#include <vector>
#include <string>
#include "Book.h"

/*
 * BookRepository wraps a standard container (std::vector) and provides
 * domain-specific operations for managing the book collection.
 * It is owned by MyLibrary through composition (lifetime is tied to the library).
 */
class BookRepository {
private:
    std::vector<Book> books;

public:
    BookRepository();

    void addBook(const Book& book);
    Book* findByIsbn(const std::string& isbn);
    void listAllBooks() const;
    int totalBooks() const;
    int availableBooks() const;
};

#endif
