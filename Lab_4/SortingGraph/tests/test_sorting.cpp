#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <functional>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#include "sortgraph/Book.h"
#include "sortgraph/Sorting.h"

using namespace sortgraph;

TEST_CASE("Shell sort: целочисленные массивы и vector", "[sorting]") {
    SECTION("пустой, одиночный и короткий ввод") {
        std::vector<int> empty;
        shellSort(empty);
        REQUIRE(empty.empty());

        std::vector<int> single{42};
        shellSort(single);
        REQUIRE(single == std::vector<int>{42});

        int pair[] = {2, 1};
        shellSort(pair);
        REQUIRE(pair[0] == 1);
        REQUIRE(pair[1] == 2);
    }

    SECTION("точный массив из задания") {
        int values[] = {5, -1, 3, 3, 0};
        shellSort(values);
        REQUIRE(values[0] == -1);
        REQUIRE(values[1] == 0);
        REQUIRE(values[2] == 3);
        REQUIRE(values[3] == 3);
        REQUIRE(values[4] == 5);
    }

    SECTION("vector по возрастанию совпадает с std::sort") {
        std::vector<int> values{9, -3, 7, 0, 7, 42, -15, 3};
        std::vector<int> expected = values;
        std::sort(expected.begin(), expected.end());
        shellSort(values);
        REQUIRE(values == expected);
    }

    SECTION("vector по убыванию с std::greater") {
        std::vector<int> values{9, -3, 7, 0, 7, 42, -15, 3};
        std::vector<int> expected = values;
        std::sort(expected.begin(), expected.end(), std::greater<>{});
        shellSort(values, std::greater<>{});
        REQUIRE(values == expected);
    }

    SECTION("vector<std::string>") {
        std::vector<std::string> words{"груша", "яблоко", "арбуз", "банан"};
        shellSort(words);
        REQUIRE(words == std::vector<std::string>{"арбуз", "банан", "груша", "яблоко"});
    }
}

TEST_CASE("Shell sort: пользовательский тип Book", "[sorting]") {
    std::vector<Book> books{
        {"Структуры данных", "Кормен", 2013},
        {"Физика", "Ландау", 2009},
        {"Математика", "Колмогоров", 2008},
        {"Алгоритмы", "Кнут", 1968},
    };
    shellSort(books);
    REQUIRE(books.at(0).title() == "Алгоритмы");
    REQUIRE(books.at(1).title() == "Математика");
    REQUIRE(books.at(2).title() == "Физика");
    REQUIRE(books.at(3).title() == "Структуры данных");

    std::vector<Book> sameYear{
        {"Яблоко", "Автор", 2010},
        {"Апельсин", "Автор", 2010},
        {"Груша", "Автор", 2005},
    };
    shellSort(sameYear);
    REQUIRE(sameYear.at(0).title() == "Груша");
    REQUIRE(sameYear.at(1).title() == "Апельсин");
    REQUIRE(sameYear.at(2).title() == "Яблоко");

    std::vector<Book> expected = books;
    std::sort(expected.begin(), expected.end());
    REQUIRE(books == expected);
}

TEST_CASE("LSD Radix sort: целые числа", "[sorting]") {
    SECTION("точный массив из задания") {
        int values[] = {170, -45, 75, -90, 802, 24, 2, 66, -45};
        lsdRadixSort(values);
        const std::vector<int> expected{-90, -45, -45, 2, 24, 66, 75, 170, 802};
        REQUIRE(std::vector<int>(std::begin(values), std::end(values)) == expected);
    }

    SECTION("пустой и одиночный ввод") {
        std::vector<int> empty;
        lsdRadixSort(empty);
        REQUIRE(empty.empty());

        std::vector<int> single{-7};
        lsdRadixSort(single);
        REQUIRE(single == std::vector<int>{-7});
    }

    SECTION("отрицательные значения, дубликаты и границы байтов") {
        std::vector<int> values{255, 0, -1, 256, 65535, -65536, 128, -128, 255};
        std::vector<int> expected = values;
        std::stable_sort(expected.begin(), expected.end());
        lsdRadixSort(values);
        REQUIRE(values == expected);
    }

    SECTION("беззнаковые значения с ключом по умолчанию") {
        std::vector<unsigned> values{255u, 0u, 256u, 1u, 65535u};
        std::vector<unsigned> expected = values;
        std::stable_sort(expected.begin(), expected.end());
        lsdRadixSort(values);
        REQUIRE(values == expected);
    }
}

TEST_CASE("LSD Radix sort: ключ и устойчивость для Book", "[sorting]") {
    const std::vector<Book> input{
        {"Третья", "Автор", 2013},
        {"Первая", "Автор", 2009},
        {"Нулевая", "Автор", 2008},
        {"Вторая", "Автор", 2013},
    };

    std::vector<Book> radix = input;
    lsdRadixSort(radix, [](const Book& book) { return book.year(); });

    std::vector<Book> stableExpected = input;
    std::stable_sort(stableExpected.begin(), stableExpected.end(),
                     [](const Book& lhs, const Book& rhs) { return lhs.year() < rhs.year(); });
    REQUIRE(radix == stableExpected);
    REQUIRE(radix.at(0).title() == "Нулевая");
    REQUIRE(radix.at(1).title() == "Первая");
    REQUIRE(radix.at(2).year() == 2013);
    REQUIRE(radix.at(3).year() == 2013);
    REQUIRE(radix.at(2).title() == "Третья");
    REQUIRE(radix.at(3).title() == "Вторая");

    std::vector<Book> shell = input;
    shellSort(shell);
    REQUIRE(shell.at(0).title() == "Нулевая");
    REQUIRE(shell.at(1).title() == "Первая");
    REQUIRE(shell.at(2).title() == "Вторая");
    REQUIRE(shell.at(3).title() == "Третья");
}

TEST_CASE("Book: поля, сравнение и вывод", "[sorting]") {
    Book first("Алгоритмы", "Кнут", 1968);
    REQUIRE(first.title() == "Алгоритмы");
    REQUIRE(first.author() == "Кнут");
    REQUIRE(first.year() == 1968);

    const Book same("Алгоритмы", "Кнут", 1968);
    const Book otherYear("Алгоритмы", "Кнут", 1969);
    const Book otherTitle("Алгоритмы и структуры данных", "Кнут", 1968);

    REQUIRE(first == same);
    REQUIRE_FALSE(first == otherYear);
    REQUIRE_FALSE(first == otherTitle);
    REQUIRE(first < otherYear);
    REQUIRE_FALSE(otherYear < first);
    REQUIRE(first < otherTitle);
    REQUIRE_FALSE(first < same);
    REQUIRE_FALSE(same < first);
    REQUIRE_FALSE(otherYear < first);

    std::ostringstream out;
    out << first;
    REQUIRE(out.str() == "Алгоритмы (Кнут, 1968)");
}
