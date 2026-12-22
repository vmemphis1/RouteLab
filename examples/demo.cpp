#include "routelab/grid.hpp"
#include "routelab/terminal_renderer.hpp"

#include <iostream>

int main() {
    using routelab::CellType;

    routelab::Grid grid{8, 5};
    grid.set({0, 0}, CellType::Start);
    grid.set({7, 4}, CellType::Goal);

    constexpr routelab::Position walls[] = {
        {4, 0}, {1, 1}, {2, 1}, {4, 1}, {6, 1}, {6, 2}, {0, 3}, {1, 3}, {3, 3}, {4, 3},
    };
    for (const auto wall : walls) {
        grid.set(wall, CellType::Wall);
    }

    routelab::render_terminal(grid, std::cout);
}
