#include "sortgraph/Book.h"

#include <ostream>
#include <tuple>
#include <utility>

namespace sortgraph {

Book::Book(std::string title, std::string author, int year)
    : title_(std::move(title)), author_(std::move(author)), year_(year) {}

const std::string& Book::title() const noexcept {
    return title_;
}

const std::string& Book::author() const noexcept {
    return author_;
}

int Book::year() const noexcept {
    return year_;
}

bool Book::operator==(const Book& other) const {
    return std::tie(title_, author_, year_) == std::tie(other.title_, other.author_, other.year_);
}

bool Book::operator<(const Book& other) const {
    return std::tie(year_, title_, author_) < std::tie(other.year_, other.title_, other.author_);
}

std::ostream& operator<<(std::ostream& out, const Book& book) {
    return out << book.title() << " (" << book.author() << ", " << book.year() << ')';
}

} // namespace sortgraph
