#include <iostream>
#include "MyLibrary.h"

int main() {
    std::cout << "============================================" << std::endl;
    std::cout << "   Library Management System - C++ Demo" << std::endl;
    std::cout << "============================================\n" << std::endl;

    // --- Step 1: Create the library ---
    MyLibrary library("City Central Library");

    // --- Step 2: Add books to the collection ---
    std::cout << "[Adding books]" << std::endl;
    library.addBook("A Game of Thrones", "George R.R. Martin", "978-0553573404");
    library.addBook("A Clash of Kings", "George R.R. Martin", "978-0553579901");
    library.addBook("A Storm of Swords", "George R.R. Martin", "978-0553106633");
    library.addBook("The Fellowship of the Ring", "J.R.R. Tolkien", "978-0547928210");
    library.addBook("The Two Towers", "J.R.R. Tolkien", "978-0547928203");
    library.addBook("The Return of the King", "J.R.R. Tolkien", "978-0547928197");

    // Try adding a duplicate ISBN
    std::cout << "\n[Testing duplicate ISBN]" << std::endl;
    library.addBook("A Game of Thrones", "George R.R. Martin", "978-0553573404");

    // --- Step 3: Register members ---
    std::cout << "\n[Registering members]" << std::endl;
    RegularMember alice("Alice Johnson", 101);
    RegularMember bob("Bob Smith", 102);
    PremiumMember carol("Carol Williams", 201);

    library.registerMember(&alice);
    library.registerMember(&bob);
    library.registerMember(&carol);

    // Try registering a duplicate member
    std::cout << "\n[Testing duplicate member registration]" << std::endl;
    library.registerMember(&alice);

    // --- Step 4: Show initial state ---
    library.printSummary();
    library.listBooks();
    library.listMembers();

    // --- Step 5: Borrow books ---
    std::cout << "\n[Borrowing books]" << std::endl;

    // Alice (Regular, limit 3) borrows two books
    library.borrowBook(101, "978-0553573404");  // A Game of Thrones
    library.borrowBook(101, "978-0553579901");  // A Clash of Kings

    // Bob (Regular, limit 3) borrows one book
    library.borrowBook(102, "978-0547928210");  // Fellowship of the Ring

    // Carol (Premium, limit 5) borrows three books
    library.borrowBook(201, "978-0553106633");  // A Storm of Swords
    library.borrowBook(201, "978-0547928203");  // The Two Towers
    library.borrowBook(201, "978-0547928197");  // The Return of the King

    // --- Step 6: Show state after borrowing ---
    library.printSummary();
    library.listBooks();
    library.listMembers();

    // --- Step 7: Test borrowing limits ---
    std::cout << "\n[Testing borrowing limits for Regular member]" << std::endl;
    library.borrowBook(101, "978-0553106633");  // Already borrowed by Carol
    // Alice borrows her third book (at limit)
    // First need a free book - return one from Carol
    std::cout << "\n[Carol returns a book]" << std::endl;
    library.returnBook(201, "978-0553106633");

    // Now Alice takes it as her 3rd
    std::cout << "\n[Alice borrows her 3rd book (at limit)]" << std::endl;
    library.borrowBook(101, "978-0553106633");

    // Alice tries a 4th - should fail
    std::cout << "\n[Alice tries to exceed her limit]" << std::endl;
    library.borrowBook(101, "978-0547928197");  // Already borrowed by Carol

    // --- Step 8: Test returning books ---
    std::cout << "\n[Returning books]" << std::endl;
    library.returnBook(101, "978-0553573404");  // Alice returns Game of Thrones
    library.returnBook(102, "978-0547928210");  // Bob returns Fellowship

    // Try returning a book not borrowed
    std::cout << "\n[Testing return of non-borrowed book]" << std::endl;
    library.returnBook(102, "978-0553573404");  // Bob never had this

    // --- Step 9: Test with non-existent member and book ---
    std::cout << "\n[Testing error handling]" << std::endl;
    library.borrowBook(999, "978-0553573404");  // Non-existent member
    library.borrowBook(101, "000-0000000000");  // Non-existent ISBN

    // --- Step 10: Final state ---
    library.printSummary();
    library.listBooks();
    library.listMembers();

    std::cout << "\n[Demo complete]" << std::endl;
    return 0;
}
