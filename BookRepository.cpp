#include "BookRepository.h"
#include <iostream>

BookRepository::BookRepository() {}

void BookRepository::addBook(const Book& book) {
    // Check for duplicate ISBN before adding
    for (const auto& existing : books) {
        if (existing.getIsbn() == book.getIsbn()) {
            std::cout << "  [Error] A book with ISBN " << book.getIsbn()
                      << " already exists in the repository." << std::endl;
            return;
        }
    }
    books.push_back(book);
    std::cout << "  [OK] Added \"" << book.getTitle() << "\" to the repository."
              << std::endl;
}

Book* BookRepository::findByIsbn(const std::string& isbn) {
    for (auto& book : books) {
        if (book.getIsbn() == isbn) {
            return &book;
        }
    }
    return nullptr;
}

void BookRepository::listAllBooks() const {
    if (books.empty()) {
        std::cout << "  (No books in the repository)" << std::endl;
        return;
    }
    for (const auto& book : books) {
        book.printInfo();
    }
}

int BookRepository::totalBooks() const {
    return static_cast<int>(books.size());
}

int BookRepository::availableBooks() const {
    int count = 0;
    for (const auto& book : books) {
        if (book.isAvailable()) {
            count++;
        }
    }
    return count;
}
