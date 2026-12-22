# RouteLab

RouteLab is a C++20 learning project for building a pathfinding engine and visualizer one milestone at a time.

**Milestone 1** provides a rectangular grid with checked reads and writes, a terminal renderer, and a demo. The start and goal are markers. Route calculation, maze generation, and interactive graphics are [planned](docs/roadmap.md).

## Run the demo

Install CMake 3.20 or newer, a C++20 compiler, and a compatible build tool. The project uses the standard library and CTest, with no third-party C++ dependencies.

From the repository root on macOS or Linux with Make or Ninja, run

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/routelab_demo
```

On Windows with the Visual Studio C++ workload and the Visual Studio generator, use PowerShell.

```powershell
cmake -S . -B build
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
.\build\Debug\routelab_demo.exe
```

### Expected output

```text
S . . . # . . .
. # # . # . # .
. . . . . . # .
# # . # # . . .
. . . . . . . G
```

`S` marks the start, `G` the goal, `#` a wall, and `.` an empty cell.

## Try a different map

Edit [examples/demo.cpp](examples/demo.cpp) and rebuild. Coordinates start at the top left. For example, adding `grid.set({1, 0}, CellType::Wall);` before rendering places a wall immediately to the right of the start.

## Explore the project

- [Architecture](docs/architecture.md) covers the library boundaries, coordinate checks, memory layout, and operation costs.
- [Learning journal](docs/learning-journal.md) explains the C++ syntax and includes three exercises.
- [Roadmap](docs/roadmap.md) tracks implemented and proposed features.
- [Contributing](CONTRIBUTING.md) describes the test and formatting workflow.

Released under the [MIT License](LICENSE).
