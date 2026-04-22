# Algorithmic Optimization Engine

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=c%2B%2B&logoColor=white" alt="C++" />
  <img src="https://img.shields.io/badge/Build-g%2B%2B-555555" alt="g++" />
  <img src="https://img.shields.io/badge/Interface-CLI-111111" alt="CLI" />
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-999999" alt="Platform" />
</p>

A command-line **algorithmic optimization engine** for hospitality operations. It unifies **shortest-path routing** over a destination network, **constraint-driven selection** of accommodations under a fixed budget, and **high-throughput catalog operations** (sorting and name-based lookup) on a dynamic inventory. The design emphasizes explicit complexity characteristics, value-semantics for collections, and clear separation of concerns across translation units.

---

## System overview

The engine maintains an in-memory catalog of property records (`std::vector<Hotel>`) and a **weighted graph of destinations** where edges represent travel distance. Users can:

- **Route**: Compute a minimum-cost (distance) path between any two nodes using a single-source shortest-path routine with **non-negative** edge weights, suitable for road-style distance networks.
- **Budget optimization**: Map the catalog to a **0/1 knapsack** instance—prices are capacities; ratings are values—to maximize aggregate quality subject to a scalar budget cap. Recovered indices yield the exact chosen subset without fractional bookings.
- **Data plane**: Sort the catalog on price, quality, or distance with three distinct strategies (different **time–space** tradeoffs), and resolve records by name with **binary search** on a name-sorted ordering.

The control flow is **menu-driven** (`main.cpp`), delegating to specialized headers and their `.cpp` implementations; graph logic is fully inlined in a header for straightforward inclusion in the build (no separate `graph.cpp`).

---

## Core algorithms engineered

### Dijkstra’s algorithm (shortest-path routing)

**Representation.** Destinations and legs are stored as a **bidirectional adjacency list**:

`std::map<std::string, std::vector<Edge>>`, where `Edge` holds `dest` (string) and `weight` (integer distance). Insertion via `addPath()` **mirrors** each edge: both endpoints receive an `Edge` toward the other, so the undirected network is modeled as two directed arcs—appropriate for two-way travel.

**Computation.** Dijkstra’s method maintains:

- `dist[vertex]`: tentative shortest distance from the source
- `visited[vertex]`: closed set
- `prev[vertex]`: predecessor for path reconstruction

Vertices are **relaxed** in rounds: the current minimum-`dist` unvisited node is selected; each neighbor updates `dist` if a shorter path is found. Unreachability is detected when the target retains `INT_MAX` distance. The route is **backtraced** from destination to source, then reversed for output.

- **Time complexity (this implementation).** A linear scan is used to pick the next vertex (per iteration over `dist`); in the common notation this behaves as **O(V²)** for a dense use of the scan step, with **O(E)** relaxations in typical sparse graphs.
- **Space complexity:** **O(V + E)** for the graph plus **O(V)** for distance / predecessor maps.

### 0/1 knapsack (dynamic programming) — budget optimization

Accommodation **price** (truncated to `int`) is the knapsack **weight**; a **scaled integer rating** (`static_cast<int>(rating * 10)`) is the item **value**, avoiding floating-point in the DP table while preserving a fixed decimal order of magnitude.

A two-dimensional table `dp[i][w]` stores the best achievable scaled rating using the first `i` items with budget at most `w`. Transitions are the standard 0/1 choice:

- **Exclude:** `dp[i-1][w]`
- **Include (if it fits):** `dp[i-1][w - price[i-1]] + value[i-1]`

**Backtracking** from `(n, W)` recovers the chosen hotels by comparing `dp[i][w]` with `dp[i-1][w]`. Display aggregates **actual** `double` price and rating from the original `Hotel` objects.

- **Time complexity:** **O(n · W)** where `n` is catalog size and `W` is the integer budget.
- **Space complexity:** **O(n · W)** for the DP grid (*auxiliary* merge buffers are separate for merge sort, below).

### Sorting and searching

| Capability | Mechanism | Typical complexity |
|------------|-----------|--------------------|
| **Price** | Bubble sort, ascending, with an early `swapped` exit | **O(n²)** time, **O(1)** extra space (in-place in the vector) |
| **Rating** | Merge sort, descending | **O(n log n)** time, **O(n)** auxiliary for merges |
| **Distance** | Quick sort (Lomuto-style partition, last element pivot) | **O(n log n)** average time; **O(log n)** stack depth; in-place **O(1)** extra space |
| **Name lookup** | `std::sort` by name (O(n log n)), then **binary search** on sorted names | Search **O(log n)**; preprocessing dominates at **O(n log n)** for the full sort each invocation |

**Binary search** is implemented with integer index bounds and lexicographic string comparison, returning a sentinel index on miss.

---

## Data structures and architecture

- **`Hotel`**: Plain aggregate (`id`, `name`, `price`, `rating`, `distance`) in `hotel.h` / `hotel.cpp`; catalog is a `std::vector<Hotel>`.
- **Graph global**: The adjacency `map` and Dijkstra helpers live in `graph.h` (single translation unit’s view when included); `Edge` is a small POD struct.
- **Knapsack**: `std::vector<std::vector<int>>` for the DP table; `std::vector<int>` for shadow price/value arrays.
- **Modular layout**:
  - `hotel.*` — CRUD-style catalog and table output  
  - `sorting.*` — comparison-based sort variants  
  - `searching.*` — ordering + binary search path  
  - `optimization.*` — DP optimization  
  - `graph.h` — routing and path UI  
  - `main.cpp` — I/O loop and menu wiring  

Headers use **include guards**; hot paths pass collections by `const&` or non-const reference to avoid redundant copies. Formatting for tables uses `iomanip` where applicable.

---

## Compilation and execution

**Requirements:** a C++17-capable `g++` and standard library.

From the directory that contains the source files, compile all translation units (the graph is header-only, so it is *not* listed here):

**Linux / macOS**

g++ -std=c++17 -O2 -Wall -Wextra -o hotel_engine main.cpp hotel.cpp sorting.cpp searching.cpp optimization.cpp
./hotel_engine
