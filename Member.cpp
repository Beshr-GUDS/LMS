#include "Member.h"
#include <algorithm>

// --- Base Member ---

Member::Member(const std::string& name, int memberId, int maxBooks)
    : name(name), memberId(memberId), maxBooks(maxBooks) {}

Member::~Member() {}

std::string Member::getName() const { return name; }
int Member::getMemberId() const { return memberId; }
int Member::getMaxBooks() const { return maxBooks; }
const std::vector<Book*>& Member::getBorrowedBooks() const { return borrowedBooks; }
int Member::getBorrowedCount() const { return static_cast<int>(borrowedBooks.size()); }

bool Member::borrowBook(Book* book) {
    if (getBorrowedCount() >= maxBooks) {
        std::cout << "  [Error] " << name << " has reached the borrowing limit ("
                  << maxBooks << " books)." << std::endl;
        return false;
    }
    if (!book->isAvailable()) {
        std::cout << "  [Error] \"" << book->getTitle() << "\" is not available right now."
                  << std::endl;
        return false;
    }
    borrowedBooks.push_back(book);
    book->setAvailable(false);
    std::cout << "  [OK] " << name << " borrowed \"" << book->getTitle() << "\"."
              << std::endl;
    return true;
}

bool Member::returnBook(Book* book) {
    auto it = std::find(borrowedBooks.begin(), borrowedBooks.end(), book);
    if (it == borrowedBooks.end()) {
        std::cout << "  [Error] " << name << " does not have \""
                  << book->getTitle() << "\"." << std::endl;
        return false;
    }
    borrowedBooks.erase(it);
    book->setAvailable(true);
    std::cout << "  [OK] " << name << " returned \"" << book->getTitle() << "\"."
              << std::endl;
    return true;
}

void Member::printInfo() const {
    std::cout << "  " << getMemberType() << " | Name: " << name
              << " | ID: " << memberId
              << " | Borrowed: " << getBorrowedCount()
              << "/" << maxBooks << std::endl;
    if (!borrowedBooks.empty()) {
        std::cout << "    Currently holding:" << std::endl;
        for (const auto* book : borrowedBooks) {
            std::cout << "      - " << book->getTitle() << std::endl;
        }
    }
}


// --- RegularMember ---

RegularMember::RegularMember(const std::string& name, int memberId)
    : Member(name, memberId, 3) {}

std::string RegularMember::getMemberType() const { return "Regular"; }


// --- PremiumMember ---

PremiumMember::PremiumMember(const std::string& name, int memberId)
    : Member(name, memberId, 5) {}

std::string PremiumMember::getMemberType() const { return "Premium"; }
