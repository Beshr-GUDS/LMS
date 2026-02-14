#include "Book.h"

Book::Book(const std::string& title, const std::string& author, const std::string& isbn)
    : title(title), author(author), isbn(isbn), available(true) {}

// Getters
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
std::string Book::getIsbn() const { return isbn; }
bool Book::isAvailable() const { return available; }

// Setters
void Book::setTitle(const std::string& title) { this->title = title; }
void Book::setAuthor(const std::string& author) { this->author = author; }
void Book::setIsbn(const std::string& isbn) { this->isbn = isbn; }
void Book::setAvailable(bool available) { this->available = available; }

// Display
void Book::printInfo() const {
    std::cout << "  Title:  " << title
              << " | Author: " << author
              << " | ISBN: " << isbn
              << " | " << (available ? "Available" : "Borrowed")
              << std::endl;
}
