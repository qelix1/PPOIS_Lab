#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "sortgraph/Graph.h"

using namespace sortgraph;

namespace {

using StringGraph = UndirectedGraph<std::string>;
using StringEdge = StringGraph::edge_type;

StringGraph makePath() {
    StringGraph graph;
    graph.addVertex("D");
    graph.addVertex("C");
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addEdge("B", "C");
    graph.addEdge("A", "B");
    graph.addEdge("C", "D");
    return graph;
}

template<class Iterator>
std::vector<typename std::iterator_traits<Iterator>::value_type> collect(Iterator first,
                                                                         Iterator last) {
    return std::vector<typename std::iterator_traits<Iterator>::value_type>(first, last);
}

} // namespace

TEST_CASE("Граф: вершины, рёбра, степени и поиск", "[graph]") {
    StringGraph graph;
    REQUIRE(graph.empty());
    REQUIRE(graph.vertexCount() == 0);
    REQUIRE(graph.edgeCount() == 0);

    REQUIRE(graph.addVertex("D"));
    REQUIRE(graph.addVertex("C"));
    REQUIRE(graph.addVertex("A"));
    REQUIRE(graph.addVertex("B"));
    REQUIRE_FALSE(graph.addVertex("A"));
    REQUIRE_FALSE(graph.empty());
    REQUIRE(graph.vertexCount() == 4);
    REQUIRE(collect(graph.begin(), graph.end()) ==
            (std::vector<std::string>{"A", "B", "C", "D"}));

    REQUIRE(graph.addEdge("B", "C"));
    REQUIRE(graph.addEdge("A", "B"));
    REQUIRE(graph.addEdge("C", "D"));
    REQUIRE_FALSE(graph.addEdge("C", "B"));
    REQUIRE(graph.edgeCount() == 3);
    REQUIRE(collect(graph.edgesBegin(), graph.edgesEnd()) ==
            (std::vector<StringEdge>{{"A", "B"}, {"B", "C"}, {"C", "D"}}));

    REQUIRE(graph.containsVertex("A"));
    REQUIRE_FALSE(graph.containsVertex("Z"));
    REQUIRE(graph.containsEdge("A", "B"));
    REQUIRE(graph.containsEdge("B", "A"));
    REQUIRE_FALSE(graph.containsEdge("A", "C"));
    REQUIRE_FALSE(graph.containsEdge("A", "Z"));

    REQUIRE(graph.degree("A") == 1);
    REQUIRE(graph.degree("B") == 2);
    REQUIRE(graph.degree("C") == 2);
    REQUIRE(graph.degree("D") == 1);
    REQUIRE(graph.edgeDegree("A", "B") == 1);
    REQUIRE(graph.edgeDegree("B", "C") == 2);
    REQUIRE(graph.edgeDegree("C", "D") == 1);

    REQUIRE_FALSE(graph.removeEdge("A", "C"));
    REQUIRE_FALSE(graph.removeVertex("Z"));
    REQUIRE(graph.removeEdge("C", "D"));
    REQUIRE_FALSE(graph.removeEdge("C", "D"));
    REQUIRE(graph.edgeCount() == 2);

    REQUIRE(graph.removeVertex("D"));
    REQUIRE_FALSE(graph.removeVertex("D"));
    REQUIRE(graph.vertexCount() == 3);
}

TEST_CASE("Граф: итераторы вершин и рёбер", "[graph]") {
    StringGraph graph = makePath();
    const StringGraph& constant = graph;

    SECTION("вершины вперёд и назад") {
        REQUIRE(collect(graph.begin(), graph.end()) ==
                (std::vector<std::string>{"A", "B", "C", "D"}));
        REQUIRE(collect(graph.rbegin(), graph.rend()) ==
                (std::vector<std::string>{"D", "C", "B", "A"}));
        REQUIRE(collect(constant.begin(), constant.end()) ==
                (std::vector<std::string>{"A", "B", "C", "D"}));
        REQUIRE(collect(constant.rbegin(), constant.rend()) ==
                (std::vector<std::string>{"D", "C", "B", "A"}));
        REQUIRE(collect(constant.cbegin(), constant.cend()) ==
                (std::vector<std::string>{"A", "B", "C", "D"}));
        REQUIRE(collect(constant.crbegin(), constant.crend()) ==
                (std::vector<std::string>{"D", "C", "B", "A"}));
    }

    SECTION("шаги итератора вершин") {
        auto vertex = graph.begin();
        REQUIRE(*vertex == "A");
        REQUIRE(vertex->size() == 1);
        auto incremented = vertex++;
        REQUIRE(*incremented == "A");
        REQUIRE(*vertex == "B");
        auto decremented = vertex--;
        REQUIRE(*decremented == "B");
        REQUIRE(*vertex == "A");
        ++vertex;
        REQUIRE(*vertex == "B");
        --vertex;
        REQUIRE(*vertex == "A");
    }

    SECTION("рёбра вперёд и назад") {
        REQUIRE(collect(graph.edgesBegin(), graph.edgesEnd()) ==
                (std::vector<StringEdge>{{"A", "B"}, {"B", "C"}, {"C", "D"}}));
        REQUIRE(collect(graph.edgesRbegin(), graph.edgesRend()) ==
                (std::vector<StringEdge>{{"C", "D"}, {"B", "C"}, {"A", "B"}}));
        REQUIRE(collect(constant.edgesCbegin(), constant.edgesCend()) ==
                (std::vector<StringEdge>{{"A", "B"}, {"B", "C"}, {"C", "D"}}));
        REQUIRE(collect(constant.edgesCrbegin(), constant.edgesCrend()) ==
                (std::vector<StringEdge>{{"C", "D"}, {"B", "C"}, {"A", "B"}}));

        auto edge = graph.edgesBegin();
        REQUIRE(edge->second == "B");
        auto next = edge++;
        REQUIRE(next->first == "A");
        REQUIRE(edge->first == "B");
        auto previous = edge--;
        REQUIRE(previous->first == "B");
        REQUIRE(edge->first == "A");
    }

    SECTION("инцидентные рёбра B") {
        REQUIRE(collect(graph.incidentEdgesBegin("B"), graph.incidentEdgesEnd("B")) ==
                (std::vector<StringEdge>{{"A", "B"}, {"B", "C"}}));
        REQUIRE(collect(graph.incidentEdgesRbegin("B"), graph.incidentEdgesRend("B")) ==
                (std::vector<StringEdge>{{"B", "C"}, {"A", "B"}}));
        REQUIRE(collect(constant.incidentEdgesCbegin("B"), constant.incidentEdgesCend("B")) ==
                (std::vector<StringEdge>{{"A", "B"}, {"B", "C"}}));
        REQUIRE(collect(constant.incidentEdgesCrbegin("B"), constant.incidentEdgesCrend("B")) ==
                (std::vector<StringEdge>{{"B", "C"}, {"A", "B"}}));

        auto incident = graph.incidentEdgesBegin("B");
        REQUIRE(incident->first == "A");
        auto firstIncident = incident++;
        REQUIRE(firstIncident->second == "B");
        REQUIRE(incident->first == "B");
        auto back = incident--;
        REQUIRE(back->first == "B");
        REQUIRE(incident->first == "A");
    }

    SECTION("смежные вершины B") {
        REQUIRE(collect(graph.adjacentVerticesBegin("B"), graph.adjacentVerticesEnd("B")) ==
                (std::vector<std::string>{"A", "C"}));
        REQUIRE(collect(graph.adjacentVerticesRbegin("B"), graph.adjacentVerticesRend("B")) ==
                (std::vector<std::string>{"C", "A"}));
        REQUIRE(collect(constant.adjacentVerticesCbegin("B"), constant.adjacentVerticesCend("B")) ==
                (std::vector<std::string>{"A", "C"}));
        REQUIRE(collect(constant.adjacentVerticesCrbegin("B"),
                        constant.adjacentVerticesCrend("B")) ==
                (std::vector<std::string>{"C", "A"}));

        auto adjacent = graph.adjacentVerticesBegin("B");
        REQUIRE(*adjacent == "A");
        REQUIRE(adjacent->size() == 1);
        auto firstAdjacent = adjacent++;
        REQUIRE(*firstAdjacent == "A");
        REQUIRE(*adjacent == "C");
        auto back = adjacent--;
        REQUIRE(*back == "C");
        REQUIRE(*adjacent == "A");
    }

    SECTION("одинокая вершина") {
        StringGraph single;
        single.addVertex("A");
        REQUIRE(single.incidentEdgesBegin("A") == single.incidentEdgesEnd("A"));
        REQUIRE(single.adjacentVerticesBegin("A") == single.adjacentVerticesEnd("A"));
        REQUIRE(single.degree("A") == 0);
    }
}

TEST_CASE("Граф: удаление по итераторам", "[graph]") {
    StringGraph graph = makePath();

    auto target = std::find(graph.begin(), graph.end(), std::string("C"));
    REQUIRE(target != graph.end());
    auto nextVertex = graph.removeVertex(target);
    REQUIRE(*nextVertex == "D");
    REQUIRE(collect(graph.begin(), graph.end()) ==
            (std::vector<std::string>{"A", "B", "D"}));
    REQUIRE(graph.vertexCount() == 3);
    REQUIRE(graph.edgeCount() == 1);
    REQUIRE(collect(graph.edgesBegin(), graph.edgesEnd()) ==
            (std::vector<StringEdge>{{"A", "B"}}));

    auto nextEdge = graph.removeEdge(graph.edgesBegin());
    REQUIRE(nextEdge == graph.edgesEnd());
    REQUIRE(graph.edgeCount() == 0);

    auto last = std::find(graph.begin(), graph.end(), std::string("D"));
    REQUIRE(last != graph.end());
    auto endVertex = graph.removeVertex(last);
    REQUIRE(endVertex == graph.end());
    REQUIRE(collect(graph.begin(), graph.end()) == (std::vector<std::string>{"A", "B"}));
}

TEST_CASE("Граф: копирование, сравнение и очистка", "[graph]") {
    StringGraph graph = makePath();
    StringGraph copy = graph;
    REQUIRE(copy == graph);
    REQUIRE_FALSE(copy != graph);

    copy.addVertex("E");
    REQUIRE(copy != graph);
    REQUIRE(graph < copy);
    REQUIRE(copy > graph);
    REQUIRE(graph <= copy);
    REQUIRE(copy >= graph);
    REQUIRE_FALSE(copy < graph);
    REQUIRE(graph <= graph);
    REQUIRE(graph >= graph);

    StringGraph& self = copy;
    self = copy;
    REQUIRE(copy.vertexCount() == 5);

    copy = graph;
    REQUIRE(copy == graph);
    copy.clear();
    REQUIRE(copy.empty());
    REQUIRE(copy.vertexCount() == 0);
    REQUIRE(copy.edgeCount() == 0);

    StringGraph emptyGraph;
    REQUIRE(emptyGraph == StringGraph{});
    REQUIRE_FALSE(emptyGraph < StringGraph{});
}

TEST_CASE("Граф: ошибки", "[graph]") {
    StringGraph graph = makePath();

    try {
        graph.addEdge("A", "Z");
        FAIL("ожидалось исключение об отсутствующей вершине");
    } catch (const std::out_of_range& error) {
        REQUIRE(std::string(error.what()) == "UndirectedGraph: vertex not found");
    }

    REQUIRE_THROWS_AS(graph.addEdge("Z", "A"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.addEdge("Z", "Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.addEdge("A", "A"), std::invalid_argument);
    REQUIRE_THROWS_AS(graph.degree("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.edgeDegree("Z", "A"), std::out_of_range);

    try {
        graph.edgeDegree("A", "D");
        FAIL("ожидалось исключение об отсутствующем ребре");
    } catch (const std::out_of_range& error) {
        REQUIRE(std::string(error.what()) == "UndirectedGraph: edge not found");
    }

    try {
        graph.addEdge("B", "B");
        FAIL("ожидалось исключение о петле");
    } catch (const std::invalid_argument& error) {
        REQUIRE(std::string(error.what()) == "UndirectedGraph: self-loops are not supported");
    }

    REQUIRE_THROWS_AS(graph.incidentEdgesBegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.incidentEdgesEnd("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.incidentEdgesRbegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.incidentEdgesRend("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.adjacentVerticesBegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.adjacentVerticesEnd("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.adjacentVerticesRbegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(graph.adjacentVerticesRend("Z"), std::out_of_range);

    const StringGraph& constant = graph;
    REQUIRE_THROWS_AS(constant.incidentEdgesCbegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.incidentEdgesCend("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.incidentEdgesCrbegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.incidentEdgesCrend("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.adjacentVerticesCbegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.adjacentVerticesCend("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.adjacentVerticesCrbegin("Z"), std::out_of_range);
    REQUIRE_THROWS_AS(constant.adjacentVerticesCrend("Z"), std::out_of_range);
}

TEST_CASE("Граф: текстовое представление", "[graph]") {
    StringGraph graph = makePath();
    std::ostringstream out;
    out << graph;
    REQUIRE(out.str() == "V: A B C D | E: (A,B) (B,C) (C,D)");

    StringGraph emptyGraph;
    std::ostringstream emptyOut;
    emptyOut << emptyGraph;
    REQUIRE(emptyOut.str() == "V: | E:");
}

TEST_CASE("Граф: целочисленный тип", "[graph]") {
    UndirectedGraph<int> graph;
    REQUIRE(graph.addVertex(3));
    REQUIRE(graph.addVertex(1));
    REQUIRE(graph.addVertex(2));
    REQUIRE(collect(graph.begin(), graph.end()) == (std::vector<int>{1, 2, 3}));
    REQUIRE(graph.addEdge(3, 1));
    REQUIRE(graph.addEdge(2, 3));
    REQUIRE(graph.degree(3) == 2);
    REQUIRE(graph.edgeDegree(1, 3) == 1);
    REQUIRE(collect(graph.adjacentVerticesBegin(3), graph.adjacentVerticesEnd(3)) ==
            (std::vector<int>{1, 2}));

    std::ostringstream out;
    out << graph;
    REQUIRE(out.str() == "V: 1 2 3 | E: (1,3) (2,3)");
}
