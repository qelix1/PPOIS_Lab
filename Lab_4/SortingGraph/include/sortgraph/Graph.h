#ifndef SORTGRAPH_GRAPH_H
#define SORTGRAPH_GRAPH_H

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <list>
#include <memory>
#include <ostream>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace sortgraph {

/// Неориентированный граф на упорядоченных списках вершин и рёбер.
/// Вершины хранятся строго по возрастанию, рёбра — лексикографически,
/// кратные рёбра и петли не допускаются.
template<class T>
class UndirectedGraph {
public:
    using value_type = T;
    using vertex_type = T;
    using edge_type = std::pair<T, T>;
    using size_type = std::size_t;

private:
    /// Эквивалентность по operator<: результат false в обе стороны.
    static bool equivalent(const T& lhs, const T& rhs) {
        return !(lhs < rhs) && !(rhs < lhs);
    }

    /// Проверяет, что ребро инцидентно вершине.
    static bool isIncident(const edge_type& edge, const T& vertex) {
        return equivalent(edge.first, vertex) || equivalent(edge.second, vertex);
    }

    /// Каноническая запись ребра: (min(lhs, rhs), max(lhs, rhs)).
    static edge_type canonical(const T& lhs, const T& rhs) {
        return rhs < lhs ? edge_type{rhs, lhs} : edge_type{lhs, rhs};
    }

    /// Итератор только для чтения поверх std::list.
    template<class ListIt>
    class readonly_iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = typename std::iterator_traits<ListIt>::value_type;
        using difference_type = typename std::iterator_traits<ListIt>::difference_type;
        using reference = const value_type&;
        using pointer = const value_type*;

        readonly_iterator() = default;
        explicit readonly_iterator(ListIt position) : position_(position) {}

        reference operator*() const { return *position_; }
        pointer operator->() const { return std::addressof(*position_); }

        readonly_iterator& operator++() {
            ++position_;
            return *this;
        }
        readonly_iterator operator++(int) {
            readonly_iterator copy = *this;
            ++position_;
            return copy;
        }
        readonly_iterator& operator--() {
            --position_;
            return *this;
        }
        readonly_iterator operator--(int) {
            readonly_iterator copy = *this;
            --position_;
            return copy;
        }

        friend bool operator==(const readonly_iterator& lhs, const readonly_iterator& rhs) {
            return lhs.position_ == rhs.position_;
        }
        friend bool operator!=(const readonly_iterator& lhs, const readonly_iterator& rhs) {
            return !(lhs == rhs);
        }

        /// Нижележащий итератор списка — для удаления по итератору.
        ListIt base() const { return position_; }

    private:
        ListIt position_{};
    };

    /// Двунаправленный итератор по рёбрам, инцидентным заданной вершине.
    template<class ListIt>
    class incident_iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using reference = const edge_type&;
        using pointer = const edge_type*;

        incident_iterator() = default;
        incident_iterator(ListIt position, ListIt end, const T* origin)
            : position_(position), end_(end), origin_(origin) {}

        reference operator*() const { return *position_; }
        pointer operator->() const { return std::addressof(*position_); }

        incident_iterator& operator++() {
            ++position_;
            while (position_ != end_ && !UndirectedGraph::isIncident(*position_, *origin_)) {
                ++position_;
            }
            return *this;
        }
        incident_iterator operator++(int) {
            incident_iterator copy = *this;
            ++*this;
            return copy;
        }
        incident_iterator& operator--() {
            --position_;
            while (!UndirectedGraph::isIncident(*position_, *origin_)) {
                --position_;
            }
            return *this;
        }
        incident_iterator operator--(int) {
            incident_iterator copy = *this;
            --*this;
            return copy;
        }

        friend bool operator==(const incident_iterator& lhs, const incident_iterator& rhs) {
            return lhs.position_ == rhs.position_;
        }
        friend bool operator!=(const incident_iterator& lhs, const incident_iterator& rhs) {
            return !(lhs == rhs);
        }

    private:
        ListIt position_{};
        ListIt end_{};
        const T* origin_ = nullptr;
    };

    /// Двунаправленный итератор по вершинам, смежным заданной вершине.
    template<class ListIt>
    class adjacent_iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = const T&;
        using pointer = const T*;

        adjacent_iterator() = default;
        adjacent_iterator(ListIt position, ListIt end, const T* origin)
            : position_(position), end_(end), origin_(origin) {}

        reference operator*() const {
            return UndirectedGraph::equivalent(position_->first, *origin_) ? position_->second
                                                                           : position_->first;
        }
        pointer operator->() const { return std::addressof(**this); }

        adjacent_iterator& operator++() {
            ++position_;
            while (position_ != end_ && !UndirectedGraph::isIncident(*position_, *origin_)) {
                ++position_;
            }
            return *this;
        }
        adjacent_iterator operator++(int) {
            adjacent_iterator copy = *this;
            ++*this;
            return copy;
        }
        adjacent_iterator& operator--() {
            --position_;
            while (!UndirectedGraph::isIncident(*position_, *origin_)) {
                --position_;
            }
            return *this;
        }
        adjacent_iterator operator--(int) {
            adjacent_iterator copy = *this;
            --*this;
            return copy;
        }

        friend bool operator==(const adjacent_iterator& lhs, const adjacent_iterator& rhs) {
            return lhs.position_ == rhs.position_;
        }
        friend bool operator!=(const adjacent_iterator& lhs, const adjacent_iterator& rhs) {
            return !(lhs == rhs);
        }

    private:
        ListIt position_{};
        ListIt end_{};
        const T* origin_ = nullptr;
    };

public:
    using vertex_iterator = readonly_iterator<typename std::list<T>::iterator>;
    using const_vertex_iterator = readonly_iterator<typename std::list<T>::const_iterator>;
    using edge_iterator = readonly_iterator<typename std::list<edge_type>::iterator>;
    using const_edge_iterator = readonly_iterator<typename std::list<edge_type>::const_iterator>;
    using incident_edge_iterator = incident_iterator<typename std::list<edge_type>::iterator>;
    using const_incident_edge_iterator =
        incident_iterator<typename std::list<edge_type>::const_iterator>;
    using adjacent_vertex_iterator = adjacent_iterator<typename std::list<edge_type>::iterator>;
    using const_adjacent_vertex_iterator =
        adjacent_iterator<typename std::list<edge_type>::const_iterator>;

    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;
    using reverse_incident_edge_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator =
        std::reverse_iterator<const_incident_edge_iterator>;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator =
        std::reverse_iterator<const_adjacent_vertex_iterator>;

    /// Создаёт пустой граф.
    UndirectedGraph() = default;
    /// Копирует граф вместе со всеми вершинами и рёбрами.
    UndirectedGraph(const UndirectedGraph&) = default;
    /// Присваивает копию графа.
    UndirectedGraph& operator=(const UndirectedGraph&) = default;
    ~UndirectedGraph() = default;

    /// Проверяет, что в графе нет вершин.
    bool empty() const noexcept { return vertices_.empty(); }

    /// Удаляет все вершины и рёбра.
    void clear() noexcept {
        edges_.clear();
        vertices_.clear();
    }

    /// Возвращает количество вершин.
    size_type vertexCount() const noexcept { return vertices_.size(); }
    /// Возвращает количество рёбер.
    size_type edgeCount() const noexcept { return edges_.size(); }

    /// Проверяет присутствие вершины.
    bool containsVertex(const T& vertex) const {
        const auto it = lowerVertex(vertex);
        return it != vertices_.end() && !(vertex < *it);
    }

    /// Проверяет присутствие ребра; порядок концов не важен.
    bool containsEdge(const T& u, const T& v) const {
        if (equivalent(u, v) || !containsVertex(u) || !containsVertex(v)) {
            return false;
        }
        return lowerEdge(u, v) != edges_.end();
    }

    /// Возвращает степень вершины — число инцидентных рёбер.
    size_type degree(const T& vertex) const {
        requireVertex(vertex);
        return static_cast<size_type>(
            std::count_if(edges_.begin(), edges_.end(),
                          [&vertex](const edge_type& edge) { return isIncident(edge, vertex); }));
    }

    /// Возвращает степень ребра — число смежных ему других рёбер.
    size_type edgeDegree(const T& u, const T& v) const {
        requireVertex(u);
        requireVertex(v);
        if (lowerEdge(u, v) == edges_.end()) {
            throw std::out_of_range("UndirectedGraph: edge not found");
        }
        return degree(u) + degree(v) - 2;
    }

    /// Добавляет вершину; false, если такая вершина уже есть.
    bool addVertex(const T& vertex) {
        auto it = std::lower_bound(vertices_.begin(), vertices_.end(), vertex);
        if (it != vertices_.end() && !(vertex < *it)) {
            return false;
        }
        vertices_.insert(it, vertex);
        return true;
    }

    /// Добавляет ребро; false, если такое ребро уже есть.
    bool addEdge(const T& u, const T& v) {
        requireVertex(u);
        requireVertex(v);
        if (equivalent(u, v)) {
            throw std::invalid_argument("UndirectedGraph: self-loops are not supported");
        }
        const edge_type edge = canonical(u, v);
        auto it = std::lower_bound(edges_.begin(), edges_.end(), edge);
        if (it != edges_.end() && !(edge < *it)) {
            return false;
        }
        edges_.insert(it, edge);
        return true;
    }

    /// Удаляет вершину и все инцидентные рёбра; false, если вершины нет.
    bool removeVertex(const T& vertex) {
        auto it = std::lower_bound(vertices_.begin(), vertices_.end(), vertex);
        if (it == vertices_.end() || vertex < *it) {
            return false;
        }
        const T value = *it;
        edges_.remove_if([&value](const edge_type& edge) {
            return equivalent(edge.first, value) || equivalent(edge.second, value);
        });
        vertices_.erase(it);
        return true;
    }

    /// Удаляет ребро; false, если ребра нет.
    bool removeEdge(const T& u, const T& v) {
        if (equivalent(u, v) || !containsVertex(u) || !containsVertex(v)) {
            return false;
        }
        const edge_type edge = canonical(u, v);
        auto it = std::lower_bound(edges_.begin(), edges_.end(), edge);
        if (it == edges_.end() || edge < *it) {
            return false;
        }
        edges_.erase(it);
        return true;
    }

    /// Удаляет вершину по итератору вместе с инцидентными рёбрами.
    /// Возвращает итератор на вершину, следующую за удалённой.
    vertex_iterator removeVertex(vertex_iterator position) {
        const T value = *position;
        edges_.remove_if([&value](const edge_type& edge) {
            return equivalent(edge.first, value) || equivalent(edge.second, value);
        });
        return vertex_iterator{vertices_.erase(position.base())};
    }

    /// Удаляет ребро по итератору. Возвращает итератор на следующее ребро.
    edge_iterator removeEdge(edge_iterator position) {
        return edge_iterator{edges_.erase(position.base())};
    }

    vertex_iterator begin() noexcept { return vertex_iterator{vertices_.begin()}; }
    vertex_iterator end() noexcept { return vertex_iterator{vertices_.end()}; }
    const_vertex_iterator begin() const noexcept {
        return const_vertex_iterator{vertices_.cbegin()};
    }
    const_vertex_iterator end() const noexcept { return const_vertex_iterator{vertices_.cend()}; }
    const_vertex_iterator cbegin() const noexcept {
        return const_vertex_iterator{vertices_.cbegin()};
    }
    const_vertex_iterator cend() const noexcept { return const_vertex_iterator{vertices_.cend()}; }
    reverse_vertex_iterator rbegin() noexcept { return reverse_vertex_iterator{end()}; }
    reverse_vertex_iterator rend() noexcept { return reverse_vertex_iterator{begin()}; }
    const_reverse_vertex_iterator rbegin() const noexcept {
        return const_reverse_vertex_iterator{end()};
    }
    const_reverse_vertex_iterator rend() const noexcept {
        return const_reverse_vertex_iterator{begin()};
    }
    const_reverse_vertex_iterator crbegin() const noexcept {
        return const_reverse_vertex_iterator{cend()};
    }
    const_reverse_vertex_iterator crend() const noexcept {
        return const_reverse_vertex_iterator{cbegin()};
    }

    edge_iterator edgesBegin() noexcept { return edge_iterator{edges_.begin()}; }
    edge_iterator edgesEnd() noexcept { return edge_iterator{edges_.end()}; }
    const_edge_iterator edgesCbegin() const noexcept {
        return const_edge_iterator{edges_.cbegin()};
    }
    const_edge_iterator edgesCend() const noexcept { return const_edge_iterator{edges_.cend()}; }
    reverse_edge_iterator edgesRbegin() noexcept { return reverse_edge_iterator{edgesEnd()}; }
    reverse_edge_iterator edgesRend() noexcept { return reverse_edge_iterator{edgesBegin()}; }
    const_reverse_edge_iterator edgesCrbegin() const noexcept {
        return const_reverse_edge_iterator{edgesCend()};
    }
    const_reverse_edge_iterator edgesCrend() const noexcept {
        return const_reverse_edge_iterator{edgesCbegin()};
    }

    incident_edge_iterator incidentEdgesBegin(const T& vertex) {
        const T* origin = requireVertex(vertex);
        auto it = edges_.begin();
        while (it != edges_.end() && !isIncident(*it, *origin)) {
            ++it;
        }
        return incident_edge_iterator{it, edges_.end(), origin};
    }
    incident_edge_iterator incidentEdgesEnd(const T& vertex) {
        const T* origin = requireVertex(vertex);
        return incident_edge_iterator{edges_.end(), edges_.end(), origin};
    }
    const_incident_edge_iterator incidentEdgesCbegin(const T& vertex) const {
        const T* origin = requireVertex(vertex);
        auto it = edges_.cbegin();
        while (it != edges_.cend() && !isIncident(*it, *origin)) {
            ++it;
        }
        return const_incident_edge_iterator{it, edges_.cend(), origin};
    }
    const_incident_edge_iterator incidentEdgesCend(const T& vertex) const {
        const T* origin = requireVertex(vertex);
        return const_incident_edge_iterator{edges_.cend(), edges_.cend(), origin};
    }
    reverse_incident_edge_iterator incidentEdgesRbegin(const T& vertex) {
        return reverse_incident_edge_iterator{incidentEdgesEnd(vertex)};
    }
    reverse_incident_edge_iterator incidentEdgesRend(const T& vertex) {
        return reverse_incident_edge_iterator{incidentEdgesBegin(vertex)};
    }
    const_reverse_incident_edge_iterator incidentEdgesCrbegin(const T& vertex) const {
        return const_reverse_incident_edge_iterator{incidentEdgesCend(vertex)};
    }
    const_reverse_incident_edge_iterator incidentEdgesCrend(const T& vertex) const {
        return const_reverse_incident_edge_iterator{incidentEdgesCbegin(vertex)};
    }

    adjacent_vertex_iterator adjacentVerticesBegin(const T& vertex) {
        const T* origin = requireVertex(vertex);
        auto it = edges_.begin();
        while (it != edges_.end() && !isIncident(*it, *origin)) {
            ++it;
        }
        return adjacent_vertex_iterator{it, edges_.end(), origin};
    }
    adjacent_vertex_iterator adjacentVerticesEnd(const T& vertex) {
        const T* origin = requireVertex(vertex);
        return adjacent_vertex_iterator{edges_.end(), edges_.end(), origin};
    }
    const_adjacent_vertex_iterator adjacentVerticesCbegin(const T& vertex) const {
        const T* origin = requireVertex(vertex);
        auto it = edges_.cbegin();
        while (it != edges_.cend() && !isIncident(*it, *origin)) {
            ++it;
        }
        return const_adjacent_vertex_iterator{it, edges_.cend(), origin};
    }
    const_adjacent_vertex_iterator adjacentVerticesCend(const T& vertex) const {
        const T* origin = requireVertex(vertex);
        return const_adjacent_vertex_iterator{edges_.cend(), edges_.cend(), origin};
    }
    reverse_adjacent_vertex_iterator adjacentVerticesRbegin(const T& vertex) {
        return reverse_adjacent_vertex_iterator{adjacentVerticesEnd(vertex)};
    }
    reverse_adjacent_vertex_iterator adjacentVerticesRend(const T& vertex) {
        return reverse_adjacent_vertex_iterator{adjacentVerticesBegin(vertex)};
    }
    const_reverse_adjacent_vertex_iterator adjacentVerticesCrbegin(const T& vertex) const {
        return const_reverse_adjacent_vertex_iterator{adjacentVerticesCend(vertex)};
    }
    const_reverse_adjacent_vertex_iterator adjacentVerticesCrend(const T& vertex) const {
        return const_reverse_adjacent_vertex_iterator{adjacentVerticesCbegin(vertex)};
    }

    template<class U>
    friend bool operator==(const UndirectedGraph<U>& lhs, const UndirectedGraph<U>& rhs);
    template<class U>
    friend bool operator<(const UndirectedGraph<U>& lhs, const UndirectedGraph<U>& rhs);

private:
    typename std::list<T>::const_iterator lowerVertex(const T& vertex) const {
        return std::lower_bound(vertices_.begin(), vertices_.end(), vertex);
    }

    typename std::list<edge_type>::const_iterator lowerEdge(const T& u, const T& v) const {
        const edge_type edge = canonical(u, v);
        auto it = std::lower_bound(edges_.begin(), edges_.end(), edge);
        return (it != edges_.end() && !(edge < *it)) ? it : edges_.end();
    }

    const T* requireVertex(const T& vertex) const {
        const auto it = lowerVertex(vertex);
        if (it == vertices_.end() || vertex < *it) {
            throw std::out_of_range("UndirectedGraph: vertex not found");
        }
        return std::addressof(*it);
    }

    std::list<T> vertices_;
    std::list<edge_type> edges_;
};

/// Сравнивает графы по равенству списков вершин и рёбер.
template<class T>
bool operator==(const UndirectedGraph<T>& lhs, const UndirectedGraph<T>& rhs) {
    return lhs.vertices_ == rhs.vertices_ && lhs.edges_ == rhs.edges_;
}

/// Лексикографически сравнивает графы: сначала вершины, затем рёбра.
template<class T>
bool operator<(const UndirectedGraph<T>& lhs, const UndirectedGraph<T>& rhs) {
    return std::tie(lhs.vertices_, lhs.edges_) < std::tie(rhs.vertices_, rhs.edges_);
}

/// Проверяет неравенство графов.
template<class T>
bool operator!=(const UndirectedGraph<T>& lhs, const UndirectedGraph<T>& rhs) {
    return !(lhs == rhs);
}

/// Проверяет, что правый граф лексикографически меньше левого.
template<class T>
bool operator>(const UndirectedGraph<T>& lhs, const UndirectedGraph<T>& rhs) {
    return rhs < lhs;
}

/// Проверяет, что левый граф не больше правого.
template<class T>
bool operator<=(const UndirectedGraph<T>& lhs, const UndirectedGraph<T>& rhs) {
    return !(rhs < lhs);
}

/// Проверяет, что левый граф не меньше правого.
template<class T>
bool operator>=(const UndirectedGraph<T>& lhs, const UndirectedGraph<T>& rhs) {
    return !(lhs < rhs);
}

/// Печатает граф в виде «V: вершины | E: (рёбра)» с помощью итераторов.
template<class T>
std::ostream& operator<<(std::ostream& out, const UndirectedGraph<T>& graph) {
    out << "V:";
    std::for_each(graph.cbegin(), graph.cend(), [&out](const T& vertex) { out << ' ' << vertex; });
    out << " | E:";
    std::for_each(graph.edgesCbegin(), graph.edgesCend(),
                  [&out](const std::pair<T, T>& edge) {
                      out << " (" << edge.first << ',' << edge.second << ')';
                  });
    return out;
}

} // namespace sortgraph

#endif
