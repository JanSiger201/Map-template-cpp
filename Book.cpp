#include "Book.h"

Book::Book(const std::string& author,
           const std::string& category,
           unsigned int pages,
           BookStatus status)
    : author(author), category(category), pages(pages), status(status) {}

std::ostream& operator<<(std::ostream& os, const Book& book) {
    os << "Author: " << book.author
       << ", Category: " << book.category
       << ", Pages: " << book.pages
       << ", Status: "
       << (book.status == BookStatus::OnBookshelf ? "on the bookshelf" : "borrowed");
    return os;
}
