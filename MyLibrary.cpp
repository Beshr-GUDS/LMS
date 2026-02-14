#include "MyLibrary.h"
#include <iostream>
#include <algorithm>

MyLibrary::MyLibrary(const std::string& name) : libraryName(name) {}

Member* MyLibrary::findMemberById(int memberId) {
    for (auto* member : members) {
        if (member->getMemberId() == memberId) {
            return member;
        }
    }
    return nullptr;
}

void MyLibrary::registerMember(Member* member) {
    // Check if member is already registered
    if (findMemberById(member->getMemberId()) != nullptr) {
        std::cout << "  [Error] Member with ID " << member->getMemberId()
                  << " is already registered." << std::endl;
        return;
    }
    members.push_back(member);
    std::cout << "  [OK] Registered " << member->getMemberType() << " member: "
              << member->getName() << " (ID: " << member->getMemberId() << ")"
              << std::endl;
}

void MyLibrary::addBook(const std::string& title, const std::string& author,
                        const std::string& isbn) {
    Book newBook(title, author, isbn);
    repository.addBook(newBook);
}

bool MyLibrary::borrowBook(int memberId, const std::string& isbn) {
    Member* member = findMemberById(memberId);
    if (member == nullptr) {
        std::cout << "  [Error] No member found with ID " << memberId << "."
                  << std::endl;
        return false;
    }

    Book* book = repository.findByIsbn(isbn);
    if (book == nullptr) {
        std::cout << "  [Error] No book found with ISBN " << isbn << "."
                  << std::endl;
        return false;
    }

    // Delegate the actual borrowing to the member (checks limits and availability)
    if (member->borrowBook(book)) {
        // Also track the loan on the library side
        loanLog[memberId].push_back(isbn);
        return true;
    }
    return false;
}

bool MyLibrary::returnBook(int memberId, const std::string& isbn) {
    Member* member = findMemberById(memberId);
    if (member == nullptr) {
        std::cout << "  [Error] No member found with ID " << memberId << "."
                  << std::endl;
        return false;
    }

    Book* book = repository.findByIsbn(isbn);
    if (book == nullptr) {
        std::cout << "  [Error] No book found with ISBN " << isbn << "."
                  << std::endl;
        return false;
    }

    // Delegate the return to the member
    if (member->returnBook(book)) {
        // Remove from the library-side loan log
        auto& loans = loanLog[memberId];
        auto it = std::find(loans.begin(), loans.end(), isbn);
        if (it != loans.end()) {
            loans.erase(it);
        }
        return true;
    }
    return false;
}

void MyLibrary::listBooks() const {
    std::cout << "\n--- Book Catalog (" << libraryName << ") ---" << std::endl;
    repository.listAllBooks();
}

void MyLibrary::listMembers() const {
    std::cout << "\n--- Registered Members (" << libraryName << ") ---" << std::endl;
    if (members.empty()) {
        std::cout << "  (No members registered)" << std::endl;
        return;
    }
    for (const auto* member : members) {
        member->printInfo();
    }
}

void MyLibrary::printSummary() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  Library: " << libraryName << std::endl;
    std::cout << "  Total books:     " << repository.totalBooks() << std::endl;
    std::cout << "  Available books: " << repository.availableBooks() << std::endl;
    std::cout << "  Members:         " << members.size() << std::endl;
    std::cout << "========================================" << std::endl;
}
