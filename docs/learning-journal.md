# Learning journal

## Milestone 1 · Project foundation

**Goal** — Make a map that is safe to edit and easy to inspect from the terminal.

### Read the code in this order

1. [Position](../include/routelab/position.hpp) is an aggregate. `Position{2, 1}` initializes the members in declaration order. The braces in `int x{};` provide a zero default. C++20's `operator== ... = default` asks the compiler to compare the two members for equality.
2. [CellType](../include/routelab/cell_type.hpp) is a scoped enum. `CellType::Wall` states exactly which enum defines the name, and it cannot accidentally be added to a coordinate. Its underlying type is one byte.
3. [Grid](../include/routelab/grid.hpp) keeps the vector private. The constructor's `width_(width)` initializes a member before the body runs. The [implementation](../src/grid.cpp) checks each axis before converting coordinates to unsigned indices. See the [memory diagram and costs](architecture.md#row-major-storage).
4. [The renderer](../src/terminal_renderer.cpp) takes `const Grid&` and `std::ostream&`. Each reference names an existing object. The first gives read-only access without copying the vector. The second lets the renderer write into the caller's stream. Small values such as `Position` are cheap to pass by value.
5. [The demo](../examples/demo.cpp) uses `constexpr` for a wall layout known at compile time. The range-based loop visits each wall, and `auto` deduces the type of the loop variable from an element.
6. [Grid tests](../tests/grid_tests.cpp) pass a small function, called a lambda, to `expect_throw`. The capture list `[&]` lets it refer to local variables by reference. This works because the test helper calls it immediately. The template parameter chooses the exception type the test expects.

### Review notes

- A trailing `const` on a member function means it can be called on a read-only grid. Try calling `set` inside the renderer and read the compiler diagnostic, then undo the experiment.
- `[[nodiscard]]` asks the compiler to warn if a useful result is discarded. The invalid-read test uses `(void)` to discard the result explicitly because it is checking for an exception.
- `noexcept` promises that no exception will escape the function. Use it for `contains`. Leave it off `at` and `set`, which report invalid positions by throwing.
- A copied grid owns a separate buffer. A borrowed grid avoids that allocation. Prefer a copy when you need an independent editable map and a const reference when reading an existing map.
- The stream parameter allows an exact output test without redirecting the terminal. A standalone rendering function is sufficient because there is no persistent renderer state.

### Exercises

Try writing a failing test first. Keep each exercise separate so its changes are easy to review.

1. **Test a narrow grid.** Create a 1 × 4 grid. Set the last cell to `Goal`, reject `{1, 2}`, and prove the goal survives the failed write. Why could this write corrupt the goal if only the flattened index were checked?
2. **Count cells.** Write a free function `std::size_t count_cells(const Grid& grid, CellType type)` using the public API. Test an empty grid and one with repeated walls. The demo should contain 10 walls. Record the time and extra space costs.
3. **Fill the grid.** Add `void Grid::fill(CellType type)` with a standard library algorithm. Test that every old marker is replaced, dimensions stay unchanged, and a previously copied grid is unaffected. Explain whether you need another vector.

### Review checklist

For each solution, record the test you added, one design choice, and the time and space costs. During review, check coordinate order, const correctness, unnecessary copies, and whether the tests can detect the bug they target.
