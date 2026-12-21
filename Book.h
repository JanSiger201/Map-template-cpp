#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>

enum class BookStatus {
    OnBookshelf,
    Borrowed
};

class Book {
public:
    std::string author;
    std::string category;
    unsigned int pages;
    BookStatus status;

    Book(const std::string& author = "",
         const std::string& category = "",
         unsigned int pages = 0,
         BookStatus status = BookStatus::OnBookshelf);
};

std::ostream& operator<<(std::ostream& os, const Book& book);

#endif
