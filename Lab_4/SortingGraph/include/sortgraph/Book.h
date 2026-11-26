#ifndef SORTGRAPH_BOOK_H
#define SORTGRAPH_BOOK_H

#include <iosfwd>
#include <string>

namespace sortgraph {

/// Книга — пользовательский тип для демонстрации обобщённой сортировки.
class Book {
public:
    /// Создаёт книгу с указанными названием, автором и годом издания.
    Book(std::string title, std::string author, int year);

    /// Возвращает название книги.
    const std::string& title() const noexcept;
    /// Возвращает автора книги.
    const std::string& author() const noexcept;
    /// Возвращает год издания.
    int year() const noexcept;

    /// Сравнивает книги по всем трём полям.
    bool operator==(const Book& other) const;
    /// Упорядочивает книги по году, затем по названию, затем по автору.
    bool operator<(const Book& other) const;

private:
    std::string title_;
    std::string author_;
    int year_;
};

/// Печатает книгу в виде «название (автор, год)» без перевода строки.
std::ostream& operator<<(std::ostream& out, const Book& book);

} // namespace sortgraph

#endif
