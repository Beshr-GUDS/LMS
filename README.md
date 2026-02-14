# Library Management System

A simplified Library Management System built in C++ demonstrating core Object-Oriented Programming concepts.

## OOP Concepts Demonstrated

- **Encapsulation:** `Book` class with private attributes and getter/setter methods
- **Inheritance:** `Member` base class with `RegularMember` (3-book limit) and `PremiumMember` (5-book limit) subclasses
- **Abstraction:** `AbstractLibrary` with pure virtual methods (`addBook`, `borrowBook`, `returnBook`)
- **Composition:** `MyLibrary` owns a `BookRepository` (same lifetime)
- **Aggregation:** `MyLibrary` holds pointers to `Member` objects (independent lifetime)
- **Association:** Temporary borrowing link between members and books, tracked on both sides

## Files

| File | Description |
|------|-------------|
| `Book.h / Book.cpp` | Book class with encapsulated attributes |
| `Member.h / Member.cpp` | Member hierarchy (Regular and Premium) |
| `BookRepository.h / BookRepository.cpp` | Wrapper around std::vector for book storage |
| `AbstractLibrary.h` | Abstract library interface |
| `MyLibrary.h / MyLibrary.cpp` | Concrete library implementation |
| `main.cpp` | Demo with test scenarios |

## How to Compile and Run

```bash
g++ -std=c++17 -Wall -o library_system Book.cpp Member.cpp BookRepository.cpp MyLibrary.cpp main.cpp
./library_system
```
