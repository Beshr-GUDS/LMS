#ifndef MY_LIBRARY_H
#define MY_LIBRARY_H

#include <vector>
#include <map>
#include <string>
#include <memory>
#include "AbstractLibrary.h"
#include "BookRepository.h"
#include "Member.h"

/*
 * MyLibrary is the concrete implementation of AbstractLibrary.
 *
 * Relationships:
 *   - Composition with BookRepository: the repository is created and destroyed
 *     together with the library. It cannot exist independently.
 *   - Aggregation with Member objects: members exist independently of the library.
 *     The library holds pointers to members but does not own their lifetime.
 *   - Association between Members and Books: when a member borrows a book,
 *     both the member and the library track the loan. The connection is
 *     temporary and can be dissolved when the book is returned.
 */
class MyLibrary : public AbstractLibrary {
private:
    std::string libraryName;
    BookRepository repository;                        // Composition
    std::vector<Member*> members;                     // Aggregation
    std::map<int, std::vector<std::string>> loanLog;  // memberId -> list of ISBNs

    Member* findMemberById(int memberId);

public:
    MyLibrary(const std::string& name);

    // Member management
    void registerMember(Member* member);

    // Implement abstract interface
    void addBook(const std::string& title, const std::string& author,
                 const std::string& isbn) override;
    bool borrowBook(int memberId, const std::string& isbn) override;
    bool returnBook(int memberId, const std::string& isbn) override;

    // Reporting
    void listBooks() const;
    void listMembers() const;
    void printSummary() const;
};

#endif
