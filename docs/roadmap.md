# RouteLab roadmap

## Milestone 1 · Project foundation

- [x] Configure C++20, CMake, compiler warnings, and clang-format.
- [x] Model positions and cell types in a checked, row-major grid.
- [x] Render a sample map in the terminal.
- [x] Add CTest coverage and a GitHub Actions build matrix.
- [x] Document design decisions and learning exercises.

## Milestone 2 · Grid movement (proposed)

- [ ] Define which cells are walkable and how to handle invalid positions.
- [ ] Enumerate orthogonal neighbors in a documented, deterministic order.
- [ ] Test corners, edges, walls, and a one-cell grid.

## Later milestones (planned)

- [ ] Find a shortest path on an unweighted grid with breadth-first search.
- [ ] Implement depth-first search and compare its behavior with BFS.
- [ ] Add weighted terrain and Dijkstra's algorithm.
- [ ] Add A* search and evaluate heuristic choices.
- [ ] Generate mazes procedurally.
- [ ] Add interactive map editing and graphical visualization.
- [ ] Benchmark algorithms on repeatable inputs.
- [ ] Compare algorithms concurrently and check the results against sequential runs.
