#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>
#include <iostream>
#include "Book.h"

class Member {
protected:
    std::string name;
    int memberId;
    std::vector<Book*> borrowedBooks;
    int maxBooks;

public:
    Member(const std::string& name, int memberId, int maxBooks);
    virtual ~Member();

    // Getters
    std::string getName() const;
    int getMemberId() const;
    int getMaxBooks() const;
    const std::vector<Book*>& getBorrowedBooks() const;
    int getBorrowedCount() const;

    // Borrow and return operations
    bool borrowBook(Book* book);
    bool returnBook(Book* book);

    // Display
    void printInfo() const;
    virtual std::string getMemberType() const = 0;
};


class RegularMember : public Member {
public:
    RegularMember(const std::string& name, int memberId);
    std::string getMemberType() const override;
};


class PremiumMember : public Member {
public:
    PremiumMember(const std::string& name, int memberId);
    std::string getMemberType() const override;
};

#endif
