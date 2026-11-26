#include <algorithm>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "sortgraph/Book.h"
#include "sortgraph/Graph.h"
#include "sortgraph/Sorting.h"

using namespace sortgraph;

namespace {

/// Печатает элементы диапазона через пробел.
template<class Range>
void printRange(const Range& range) {
    bool first = true;
    for (const auto& value : range) {
        if (!first) {
            std::cout << ' ';
        }
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}

/// Печатает меню демонстрации.
void showMenu() {
    std::cout << "\n=== Лабораторная 4: сортировка и граф ===\n"
              << "1. Shell sort: массив и vector<Book>\n"
              << "2. LSD Radix sort: массив и vector<Book>\n"
              << "3. Неориентированный граф\n"
              << "0. Выход\n"
              << "Выбор: ";
}

/// Демонстрирует сортировку Шелла на массиве и пользовательском типе.
void shellSortDemo() {
    int numbers[] = {5, -1, 3, 3, 0};
    shellSort(numbers);
    std::cout << "Массив после Shell sort: ";
    printRange(numbers);

    std::vector<Book> books{
        {"Структуры данных", "Кормен", 2013},
        {"Физика", "Ландау", 2009},
        {"Математика", "Колмогоров", 2008},
        {"Алгоритмы", "Кнут", 2013},
    };
    shellSort(books);
    std::cout << "Книги после Shell sort:\n";
    for (const Book& book : books) {
        std::cout << "  " << book << '\n';
    }
}

/// Демонстрирует поразрядную сортировку LSD на массиве и пользовательском типе.
void radixSortDemo() {
    int numbers[] = {170, -45, 75, -90, 802, 24, 2, 66, -45};
    lsdRadixSort(numbers);
    std::cout << "Массив после LSD Radix sort: ";
    printRange(numbers);

    std::vector<Book> books{
        {"Структуры данных", "Кормен", 2013},
        {"Физика", "Ландау", 2009},
        {"Математика", "Колмогоров", 2008},
        {"Алгоритмы", "Кнут", 2013},
    };
    lsdRadixSort(books, [](const Book& book) { return book.year(); });
    std::cout << "Книги после LSD Radix sort по году:\n";
    for (const Book& book : books) {
        std::cout << "  " << book << '\n';
    }
}

/// Демонстрирует операции и итераторы неориентированного графа.
void graphDemo() {
    UndirectedGraph<std::string> graph;
    for (const char* name : {"D", "C", "A", "B"}) {
        graph.addVertex(name);
    }
    graph.addEdge("B", "C");
    graph.addEdge("A", "B");
    graph.addEdge("C", "D");

    std::cout << "Граф: " << graph << '\n'
              << "Вершин: " << graph.vertexCount() << ", рёбер: " << graph.edgeCount() << '\n'
              << "Степень B: " << graph.degree("B")
              << ", степень ребра A-B: " << graph.edgeDegree("A", "B") << '\n';

    std::cout << "Рёбра, инцидентные B: ";
    for (auto it = graph.incidentEdgesBegin("B"); it != graph.incidentEdgesEnd("B"); ++it) {
        std::cout << '(' << it->first << ',' << it->second << ") ";
    }
    std::cout << "\nТе же рёбра в обратном порядке: ";
    for (auto it = graph.incidentEdgesRbegin("B"); it != graph.incidentEdgesRend("B"); ++it) {
        std::cout << '(' << it->first << ',' << it->second << ") ";
    }

    std::cout << "\nСмежные с B: ";
    for (auto it = graph.adjacentVerticesBegin("B"); it != graph.adjacentVerticesEnd("B"); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << "\nСмежные с B в обратном порядке: ";
    for (auto it = graph.adjacentVerticesRbegin("B"); it != graph.adjacentVerticesRend("B"); ++it) {
        std::cout << *it << ' ';
    }

    const UndirectedGraph<std::string>& constant = graph;
    std::cout << "\nКонстантные смежные с B: ";
    for (auto it = constant.adjacentVerticesCbegin("B");
         it != constant.adjacentVerticesCend("B"); ++it) {
        std::cout << *it << ' ';
    }
    std::cout << "\nКонстантные рёбра B в обратном порядке: ";
    for (auto it = constant.incidentEdgesCrbegin("B");
         it != constant.incidentEdgesCrend("B"); ++it) {
        std::cout << '(' << it->first << ',' << it->second << ") ";
    }
    std::cout << '\n';

    UndirectedGraph<std::string> copy = graph;
    std::cout << "Копия равна исходному графу: " << (copy == graph ? "да" : "нет") << '\n';

    graph.removeEdge(graph.edgesBegin());
    std::cout << "После удаления первого ребра: " << graph << '\n';

    auto target = std::find(graph.begin(), graph.end(), std::string("C"));
    graph.removeVertex(target);
    std::cout << "После удаления вершины C: " << graph << '\n';
}

} // namespace

int main() {
    std::cout << "Демонстрация обобщённой сортировки и неориентированного графа.\n";
    while (true) {
        showMenu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректный ввод: ожидается номер пункта меню.\n";
            continue;
        }
        if (choice == 0) {
            break;
        }
        try {
            switch (choice) {
            case 1:
                shellSortDemo();
                break;
            case 2:
                radixSortDemo();
                break;
            case 3:
                graphDemo();
                break;
            default:
                std::cout << "Неизвестный пункт меню.\n";
                break;
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
    return 0;
}
