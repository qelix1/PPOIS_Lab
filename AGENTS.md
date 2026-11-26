# AGENTS.md — Lab 4: «Обобщённое программирование: сортировка и контейнеры»

## 1. Task

Implement both mandatory parts of `Lab_4/lab4 (1).md` as one C++17 project in `Lab_4/SortingGraph/`. Variant 7 applies to both parts:

- **Part 1 (sorting):** generic **Shell sort** and **LSD Radix sort**;
- **Part 2 (container):** generic **undirected graph** built on **ordered edge lists**.

Hard requirements from the assignment:

- both sorting functions must sort C arrays and `std::vector` of any element type, built-in or custom; a custom class is sorted for demonstration;
- the graph container has one type parameter, public type aliases, a default constructor, a copy constructor, a destructor, `empty`, `clear`, copy assignment, all six comparisons, element access/add/remove operations, bidirectional iterators for vertices, edges, a vertex's incident edges, and a vertex's adjacent vertices — each in forward, reverse, and const forms — removal by iterator, a text representation built with `operator<<` and `std::for_each`, and exceptions on errors;
- unit tests with **more than 90%** line coverage of the library;
- a Russian console menu demonstrates the sorting functions and the container.

## 2. Conventions

- C++17, CMake >= 3.14, namespace `sortgraph`.
- Header guards `SORTGRAPH_<HEADER>_H`.
- Russian Doxygen comments on classes and public APIs; Russian Catch2 test names, sections, and menu text.
- Sorting and graph templates live in headers because the repository has no template implementation convention: `include/sortgraph/Sorting.h`, `include/sortgraph/Graph.h`. Only the non-template `Book` has a `.cpp`; `src/Book.cpp` also guarantees a non-empty `sortgraph_lib`.
- No external runtime dependencies. Standard library only.
- Use standard exceptions — `std::out_of_range` and `std::invalid_argument` — with the exact messages in section 7. Do not add an exception hierarchy.

## 3. Skeleton and build

Required tree:

```text
Lab_4/SortingGraph/
├── CMakeLists.txt
├── Doxyfile
├── cmake/run_coverage.cmake
├── include/sortgraph/
│   ├── Sorting.h
│   ├── Graph.h
│   └── Book.h
├── src/
│   ├── Book.cpp
│   └── main.cpp
└── tests/
    ├── test_sorting.cpp
    └── test_graph.cpp
```

`CMakeLists.txt` mirrors `Lab_3/StudentInfo/CMakeLists.txt`:

- `cmake_minimum_required(VERSION 3.14)`, `project(sorting_graph CXX)`;
- C++17 required, `CMAKE_EXPORT_COMPILE_COMMANDS=ON`, and the same `file(CREATE_LINK ... compile_commands.json ... SYMBOLIC)` block;
- `file(GLOB_RECURSE SORTGRAPH_SOURCES CONFIGURE_DEPENDS src/*.cpp)` with `src/main.cpp` removed;
- `add_library(sortgraph_lib ...)` (static by default), public include directory `include`;
- `add_executable(sortgraph_app src/main.cpp)` linked to `sortgraph_lib`;
- option `ENABLE_COVERAGE` default `OFF`; when enabled, PUBLIC `--coverage -O0 -g` compile options and PUBLIC `--coverage` link options on `sortgraph_lib`;
- Catch2 via `FetchContent` with `GIT_TAG v3.5.2`;
- `sortgraph_tests` built from `tests/test_sorting.cpp` and `tests/test_graph.cpp`, linked to `Catch2::Catch2WithMain sortgraph_lib`;
- `add_test(NAME sortgraph_tests COMMAND sortgraph_tests)`;
- `install(TARGETS sortgraph_app DESTINATION bin)`;
- when coverage is enabled and `find_program` locates both `lcov` and `genhtml`, define a `coverage` custom target that depends on `sortgraph_tests` and invokes `cmake -P cmake/run_coverage.cmake` with `-DLCOV=${LCOV_EXECUTABLE}`, `-DGENHTML=${GENHTML_EXECUTABLE}`, `-DTESTS=$<TARGET_FILE:sortgraph_tests>`, `-DBUILD_DIR=${CMAKE_BINARY_DIR}`, `-DSRC_DIR=${CMAKE_CURRENT_SOURCE_DIR}`. If either tool is absent, print the same status message as Lab 3 and omit only the custom target.

`cmake/run_coverage.cmake`: copy `Lab_3/StudentInfo/cmake/run_coverage.cmake`, preserving stale-`*.gcda` deletion, test execution, `lcov --capture`, extraction, summary, and `genhtml`. Change only the project wording and the extraction glob so templates are measured:

```cmake
file(GLOB_RECURSE LIB_SOURCES
     "${SRC_DIR}/src/*.cpp"
     "${SRC_DIR}/include/*.h")
list(REMOVE_ITEM LIB_SOURCES "${SRC_DIR}/src/main.cpp")
```

`Doxyfile`: copy `Lab_3/StudentInfo/Doxyfile` and change only:

- `PROJECT_NAME = "PPOIS Lab 4 - Sorting and Graph"`;
- `OUTPUT_DIRECTORY = Lab_4/SortingGraph/doc`;
- `INPUT = Lab_4/SortingGraph/include Lab_4/SortingGraph/src`.

Keep `EXTRACT_ALL = YES`, `RECURSIVE = YES`, `HTML_OUTPUT = html`, `GENERATE_LATEX = NO`. Do not modify `.github/workflows/ci.yml`, `.gitignore`, root `README.md`, or any Lab 1/2/3 source.

## 4. Sorting contract

`include/sortgraph/Sorting.h` provides exactly these public APIs and no duplicate sorting abstraction:

```cpp
struct IdentityKey {
    template<class T>
    constexpr const T& operator()(const T& value) const noexcept;
};

template<class RandomIt, class Compare = std::less<>>
void shellSort(RandomIt first, RandomIt last, Compare comp = {});
template<class T, std::size_t N, class Compare = std::less<>>
void shellSort(T (&items)[N], Compare comp = {});
template<class T, class Allocator, class Compare = std::less<>>
void shellSort(std::vector<T, Allocator>& items, Compare comp = {});

template<class RandomIt, class Key = IdentityKey>
void lsdRadixSort(RandomIt first, RandomIt last, Key key = {});
template<class T, std::size_t N, class Key = IdentityKey>
void lsdRadixSort(T (&items)[N], Key key = {});
template<class T, class Allocator, class Key = IdentityKey>
void lsdRadixSort(std::vector<T, Allocator>& items, Key key = {});
```

Container overloads only forward to `std::begin(items)`/`std::end(items)`. Both range algorithms require random-access iterators and return immediately for distance `< 2`.

- **Shell sort:** gaps `n/2, n/4, …, 1`. For each gap perform gapped insertion: move `first[i]` to a temporary, shift `first[j-gap]` while `j >= gap && comp(temp, first[j-gap])`, then move the temporary into the hole. This supports built-ins and custom types with only a comparator and move operations; no default constructor is required.
- **LSD radix:** `Key` is invoked on `const value_type&`; `std::decay_t<std::invoke_result_t<Key&, const value_type&>>` must be an integral, non-`bool` type. Enforce it with `static_assert` and the Russian message `"lsdRadixSort: ключевая функция должна возвращать целочисленный тип (не bool)"`. The default `IdentityKey` sorts integral values directly; other value types are sorted by a caller-supplied integral key such as `[](const Book& b) { return b.year(); }`.
- Precompute each key once before moving values. Convert it with `std::make_unsigned_t<KeyType>`; for signed keys XOR the sign bit (`U{1} << (std::numeric_limits<U>::digits - 1)`) so negative values precede non-negative values. Use stable base-256 counting passes from byte 0 through `sizeof(U)-1`: 256 counts, prefix starting positions, then source-order distribution of both values and keys.
- Store buffered values as `std::vector<std::optional<value_type>>` and use **two** `std::vector<U>` key buffers, `keys` and `nextKeys`. Emplace each moved value at its destination in the optional buffer and write its key to the same destination in `nextKeys`; never distribute keys in place. After moving all values back and resetting their optionals, swap `keys` with `nextKeys` before the next byte pass. This avoids requiring a default-constructible `value_type` and preserves every precomputed key across passes. Equal keys retain their original order.

## 5. Custom value type

`include/sortgraph/Book.h` declares `class Book` with this exact public API:

```cpp
Book(std::string title, std::string author, int year);
const std::string& title() const noexcept;
const std::string& author() const noexcept;
int year() const noexcept;
bool operator==(const Book& other) const;
bool operator<(const Book& other) const;
```

Private fields are `title_`, `author_`, `year_`; string constructor parameters are moved. `operator<` orders by `(year_, title_, author_)` using `std::tie`; equality compares all three fields. The free `std::ostream& operator<<(std::ostream&, const Book&)` prints exactly `title (author, year)` with no newline. No default constructor or validation is needed.

## 6. Graph contract

`include/sortgraph/Graph.h` declares `template<class T> class UndirectedGraph`. Public aliases: `value_type = T`, `vertex_type = T`, `edge_type = std::pair<T, T>`, `size_type = std::size_t`.

Private storage:

```cpp
std::list<T> vertices_;                 // strictly ascending
std::list<edge_type> edges_;            // lexicographically ascending
```

For an edge `(u,v)` store the canonical pair `(min(u,v), max(u,v))` using `operator<`. The graph is simple: comparator-equivalent vertices are unique, canonical edges are unique, and self-loops are rejected. Values are copied into edges, so default copy construction and copy assignment are deep and need no pointer/index repair; `std::list` supplies the destructor.

Value API:

```cpp
UndirectedGraph() = default;
UndirectedGraph(const UndirectedGraph&) = default;
UndirectedGraph& operator=(const UndirectedGraph&) = default;
bool empty() const noexcept;
void clear() noexcept;
size_type vertexCount() const noexcept;
size_type edgeCount() const noexcept;
bool containsVertex(const T& vertex) const;
bool containsEdge(const T& u, const T& v) const;
size_type degree(const T& vertex) const;
size_type edgeDegree(const T& u, const T& v) const;
bool addVertex(const T& vertex);              // false: duplicate
bool addEdge(const T& u, const T& v);         // false: duplicate
bool removeVertex(const T& vertex);           // false: absent; cascades incident edges
bool removeEdge(const T& u, const T& v);      // false: absent
```

Use `std::lower_bound` for ordered insertion/lookup. `degree(v)` counts all edges with either endpoint equal to `v`. For an existing non-loop edge, `edgeDegree(u,v) = degree(u) + degree(v) - 2`. `containsEdge` and `removeEdge` are endpoint-order independent and return `false` for absent endpoints/edges.

Error behavior is fixed:

- `addEdge` first validates both endpoints and throws `std::out_of_range("UndirectedGraph: vertex not found")` if either is absent; therefore `addEdge(Z,Z)` with absent `Z` uses this vertex error.
- After endpoint validation, `addEdge(u,u)` for comparator-equivalent endpoints throws `std::invalid_argument("UndirectedGraph: self-loops are not supported")`.
- `degree` and every incident/adjacent iterator factory with an absent vertex throw the same vertex `std::out_of_range`.
- `edgeDegree` throws the vertex exception for an absent endpoint, then `std::out_of_range("UndirectedGraph: edge not found")` when the edge is absent.

`operator==` means equal vertex lists and equal edge lists. `operator<` is lexicographical over `std::tie(vertices_, edges_)`. Derive `!=`, `>`, `<=`, `>=` from those without extra ordering policy.

### Iterators

Public nested/aliased types: `vertex_iterator`, `edge_iterator`, `incident_edge_iterator`, `adjacent_vertex_iterator`; matching `const_*` types; and `reverse_*`/`const_reverse_*` types implemented with `std::reverse_iterator`. Every iterator models at least a bidirectional iterator (`iterator_category`, `difference_type`, default/copy operations, dereference/arrow, pre/post increment and decrement, `==`/`!=`). Even non-const vertex and edge iterators return `const T&` / `const edge_type&`; const iterator types remain distinct read-only modifications. Private iterator implementation templates may share code; no public parallel container API is needed.

Factories:

```cpp
vertex_iterator begin() noexcept;
vertex_iterator end() noexcept;
const_vertex_iterator begin() const noexcept;
const_vertex_iterator end() const noexcept;
const_vertex_iterator cbegin() const noexcept;
const_vertex_iterator cend() const noexcept;
reverse_vertex_iterator rbegin() noexcept;
reverse_vertex_iterator rend() noexcept;
const_reverse_vertex_iterator rbegin() const noexcept;
const_reverse_vertex_iterator rend() const noexcept;
const_reverse_vertex_iterator crbegin() const noexcept;
const_reverse_vertex_iterator crend() const noexcept;

edge_iterator edgesBegin() noexcept;
edge_iterator edgesEnd() noexcept;
const_edge_iterator edgesCbegin() const noexcept;
const_edge_iterator edgesCend() const noexcept;
reverse_edge_iterator edgesRbegin() noexcept;
reverse_edge_iterator edgesRend() noexcept;
const_reverse_edge_iterator edgesCrbegin() const noexcept;
const_reverse_edge_iterator edgesCrend() const noexcept;
```

All 16 filtered factories take `const T& vertex` as their only parameter:

```cpp
incident_edge_iterator incidentEdgesBegin(const T& vertex);
incident_edge_iterator incidentEdgesEnd(const T& vertex);
const_incident_edge_iterator incidentEdgesCbegin(const T& vertex) const;
const_incident_edge_iterator incidentEdgesCend(const T& vertex) const;
reverse_incident_edge_iterator incidentEdgesRbegin(const T& vertex);
reverse_incident_edge_iterator incidentEdgesRend(const T& vertex);
const_reverse_incident_edge_iterator incidentEdgesCrbegin(const T& vertex) const;
const_reverse_incident_edge_iterator incidentEdgesCrend(const T& vertex) const;

adjacent_vertex_iterator adjacentVerticesBegin(const T& vertex);
adjacent_vertex_iterator adjacentVerticesEnd(const T& vertex);
const_adjacent_vertex_iterator adjacentVerticesCbegin(const T& vertex) const;
const_adjacent_vertex_iterator adjacentVerticesCend(const T& vertex) const;
reverse_adjacent_vertex_iterator adjacentVerticesRbegin(const T& vertex);
reverse_adjacent_vertex_iterator adjacentVerticesRend(const T& vertex);
const_reverse_adjacent_vertex_iterator adjacentVerticesCrbegin(const T& vertex) const;
const_reverse_adjacent_vertex_iterator adjacentVerticesCrend(const T& vertex) const;
```

Each factory validates the vertex. End factories also take the vertex because filtered reverse/decrement iteration needs its identity. Incident and adjacent iterators wrap an edge-list cursor plus a pointer to the **internally stored** origin vertex, never to the caller's argument. Increment scans forward and decrement scans backward until an incident edge is found. Incident dereference returns that edge; adjacent dereference returns the endpoint unequal to the origin. Empty incidence yields `begin == end`. Incrementing `end`, decrementing `begin`, dereferencing `end`, mixing graphs/origins in comparisons, or erasing with `end`/a foreign iterator has the usual STL precondition/undefined behavior; add no runtime recovery for programmer misuse. Adding vertices/edges preserves existing list iterators except that filtered results can change; erasing a vertex invalidates iterators to it and its incident/adjacent filtered iterators, while other erasure invalidates only the erased element's iterators.

Iterator-based removal overloads:

```cpp
vertex_iterator removeVertex(vertex_iterator position);
edge_iterator removeEdge(edge_iterator position);
```

Vertex removal first erases every incident edge and then erases the vertex; edge removal erases one edge. Each returns the iterator immediately after the erased element in the same iteration family.

Free `operator<<` uses only public const iterators and two `std::for_each` traversals, one for vertices and one for edges. Write `V:` and ` | E:` literally and prefix each iterated element with one space; this avoids trailing separators. Exact format without newline: `V: A B C | E: (A,B) (B,C)`; empty graph: `V: | E:`. Streamability of `T` is required only when this operator is instantiated.

## 7. Tests and demo

Use `Lab_3/StudentInfo/tests/test_core.cpp` only as the Catch2 style reference: Russian `TEST_CASE`/`SECTION`, tags `[sorting]` and `[graph]`, `REQUIRE`, `REQUIRE_FALSE`, `REQUIRE_THROWS_AS`, and `std::stringstream` for text. Every module file covers normal behavior, boundary values, and at least one thrown exception. At minimum encode:

1. Shell-sorted raw array `{5,-1,3,3,0}` becomes `{-1,0,3,3,5}`.
2. LSD raw array `{170,-45,75,-90,802,24,2,66,-45}` becomes `{-90,-45,-45,2,24,66,75,170,802}`.
3. Radix books with years `2013,2009,2008,2013` become `2008,2009,2013,2013`, with the two 2013 titles in their original order; Shell's full `Book::operator<` instead breaks that tie by title.
4. Adding string vertices `D,C,A,B` produces `A B C D`; edges `B-C,A-B,C-D` produce `(A,B) (B,C) (C,D)`, counts `4/3`, `degree(B)==2`, and `edgeDegree(A,B)==1`. B's incident edges are `(A,B),(B,C)` and adjacent vertices `A,C`; reverse forms return the exact reverse sequences.
5. Starting from the path in case 4, removing C through a vertex iterator leaves vertices `A B D` with the single edge `(A,B)` and counts `3/1`; `(B,C)` and `(C,D)` cascade. Removing `(A,B)` through an edge iterator then leaves zero edges.
6. Missing endpoint/self-loop/absent-degree/absent-edge-degree cases throw their mapped standard exceptions; duplicate additions and absent value removals return `false`.
7. Stream the initial path graph as exactly `V: A B C D | E: (A,B) (B,C) (C,D)`.

Also cover empty/single-element sorting inputs, the C-array and `std::vector` overloads, descending Shell sort, `std::vector<std::string>`, signed negatives, duplicates, byte boundaries `0`/`255`, all `Book` members and stream text, copy independence, self-assignment, all six graph comparisons, `clear`, every forward/backward/reverse/const iterator family, both iterator-removal overloads and their returned positions, and exact stream output. Instantiate the graph with both `int` and `std::string`.

`src/main.cpp` is a small interactive Russian menu using the `showMenu()`/switch-loop pattern of `Lab_3/StudentInfo/src/main.cpp` and input recovery from Lab 1 (`std::cin.clear()` plus `ignore` on non-numeric input). After every failed read, break out of the loop immediately if `std::cin.eof()` is set; only clear/ignore and continue for non-EOF invalid input. Menu text:

```text
=== Лабораторная 4: сортировка и граф ===
1. Shell sort: массив и vector<Book>
2. LSD Radix sort: массив и vector<Book>
3. Неориентированный граф
0. Выход
Выбор:
```

Each option builds local values, calls the actual public APIs, and prints results. Option 3 prints the path graph, counts, B's degree and A-B's edge degree, forward/reverse/const incident and adjacent sequences, copy equality, then edge/vertex removal results. Catch `const std::exception&` around menu dispatch, print `Ошибка: <what()>`, and continue; `0` exits normally. Do not catch-and-hide algorithm failures inside library functions.

## 8. Acceptance

Run from the repository root:

```bash
cmake -S Lab_4/SortingGraph -B Lab_4/SortingGraph/build \
  -DCMAKE_BUILD_TYPE=Release -DENABLE_COVERAGE=ON
cmake --build Lab_4/SortingGraph/build -j2
ctest --test-dir Lab_4/SortingGraph/build --output-on-failure
./Lab_4/SortingGraph/build/sortgraph_tests "[sorting]"
./Lab_4/SortingGraph/build/sortgraph_tests "[graph]"
cmake --build Lab_4/SortingGraph/build --target coverage
lcov --summary Lab_4/SortingGraph/build/coverage_library.info
printf '1\n2\n3\n0\n' | ./Lab_4/SortingGraph/build/sortgraph_app
printf 'x\n0\n' | ./Lab_4/SortingGraph/build/sortgraph_app
doxygen Lab_4/SortingGraph/Doxyfile
git status --short
```

Definition of done:

- all targets build and `sortgraph_tests` passes; the `[sorting]` and `[graph]` runs contain the exact-value assertions above;
- `lcov --summary` reports `lines` strictly greater than `90.0%`, with the HTML report at `Lab_4/SortingGraph/build/coverage_report/index.html`; never raise coverage by excluding library sources;
- the piped menu run prints both sorted integer sequences, sorted book output, the path graph text `V: A B C D | E: (A,B) (B,C) (C,D)`, B degree 2, and exits with status 0 and no `Ошибка:` line; the `x` input prints the invalid-input message once and exits normally on `0`;
- Doxygen generates `Lab_4/SortingGraph/doc/html/index.html` without warnings or errors;
- `git status --short` shows only intended changes: `AGENTS.md`, the supplied `Lab_4/lab4 (1).md`, and new `Lab_4/SortingGraph/` paths. The pre-existing untracked `.omp/` directory may remain but must not be committed, and no Lab 1/2/3 file may be modified. Do not push without an explicit request.
