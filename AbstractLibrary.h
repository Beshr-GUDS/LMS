#ifndef ABSTRACT_LIBRARY_H
#define ABSTRACT_LIBRARY_H

#include <string>

class Book;
class Member;

/*
 * AbstractLibrary defines the general concept of a library.
 * It is not a tangible library itself, but provides the interface
 * that any concrete library implementation must follow.
 * All core operations are declared as pure virtual methods.
 */
class AbstractLibrary {
public:
    virtual ~AbstractLibrary() {}

    virtual void addBook(const std::string& title, const std::string& author,
                         const std::string& isbn) = 0;
    virtual bool borrowBook(int memberId, const std::string& isbn) = 0;
    virtual bool returnBook(int memberId, const std::string& isbn) = 0;
};

#endif
