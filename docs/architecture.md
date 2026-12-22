# Architecture

## Follow one cell through the program

1. [The demo](../examples/demo.cpp) constructs an 8 × 5 grid and calls `grid.set({4, 0}, CellType::Wall)` through its loop over wall positions.
2. [Grid](../src/grid.cpp) checks the position and writes the enum value at index 4.
3. [The renderer](../src/terminal_renderer.cpp) reads the value via `grid.at({4, 0})` and writes `#` to the supplied stream.

The character belongs to the terminal renderer. Changing the wall symbol only affects that renderer and its output test. The grid stores markers as ordinary cell values, so it allows multiple starts or goals.

## Build boundaries

| CMake target | Responsibility | Direct project dependency |
| --- | --- | --- |
| `routelab` | Coordinates, cell types, and grid storage | None |
| `routelab_terminal` | Translate grid values into spaced text rows | `routelab` |
| `routelab_demo` | Choose the sample layout and output stream | `routelab_terminal` |
| `grid_tests` | Check the grid contract independently of rendering | `routelab` |
| `renderer_tests` | Verify symbols, spaces, and newlines in memory | `routelab_terminal` |

CMake's `PUBLIC` dependency on the grid propagates its include directory and C++20 requirement to consumers of the renderer. Compiler warnings are `PRIVATE` to each target so downstream projects can set their own warning policies.

## Row-major storage

A position holds a column `x` and row `y`, both zero-based. Moving right advances by one cell. Moving down advances by a whole row. For a 3 × 2 grid the numbers below are vector indices.

```text
         x=0  x=1  x=2
y=0       0    1    2
y=1       3    4    5

vector   [0]  [1]  [2]  [3]  [4]  [5]
```

The formula is `index = y * width + x`. On the demo map, the goal at `(7, 4)` has index `4 * 8 + 7 = 39`.

A single `std::vector<CellType>` keeps all cells contiguous. A vector of row vectors makes it easy to represent uneven rows, but each row can require a separate allocation. RouteLab uses rectangular maps. One vector lets the renderer read consecutive addresses as it walks each row, which generally helps cache locality.

The grid stores its width and derives height from `cells_.size() / width`. This costs an integer division and keeps the number of rows tied to the storage. Storing both dimensions could avoid the division, at the cost of maintaining another field during moves.

## Validation

- Nonpositive dimensions throw `std::invalid_argument`. The constructor checks `rows > cells_.max_size() / columns` before multiplying. This avoids unsigned overflow and rejects unrepresentable sizes with `std::length_error`. A representable grid can still exhaust available memory and throw `std::bad_alloc`.
- Coordinates use signed integers so a value like `-1` is easy to detect. Only validated values are converted to `std::size_t`, the unsigned type used here for indexing.
- `contains` answers a boundary question without throwing. Both `at` and `set` call the same private `index` function, which throws `std::out_of_range` on invalid input. Checking only a flattened index would let `(3, 0)` overwrite `(0, 1)` in the diagram.
- `at` returns a cell by value. A caller can inspect the result without holding a reference into the vector. Writes go through `set`.

## Ownership and cost

The local `Grid` in `main` has automatic storage duration. Its width and vector bookkeeping typically live on the stack. The vector owns a dynamically allocated buffer, typically on the heap. The 40 elements in the demo occupy 40 bytes because the enum uses `unsigned char`. That figure excludes spare capacity, the grid object, and allocator overhead.

The vector releases its buffer when the grid goes out of scope, including when an exception unwinds the stack. This is RAII (Resource Acquisition Is Initialization). The compiler-generated copy operations give each grid independent cells. No custom destructor, copy operation, or move operation is needed, an example of the rule of zero.

For a grid with N = width × height cells, the following costs apply to successful operations.

| Operation | Time | Extra space |
| --- | --- | --- |
| Construct or copy a grid | O(N) | O(N) for the new cells |
| Read dimensions, check bounds, read or write one cell | O(1) | O(1) |
| Render the entire grid | O(N) | O(1) excluding the destination stream |

The renderer writes as it traverses the grid. The test deliberately uses an `std::ostringstream` to store the complete O(N) output for comparison.
