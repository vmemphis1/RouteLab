#include "routelab/grid.hpp"
#include "routelab/terminal_renderer.hpp"

#include <iostream>
#include <sstream>

int main() {
    using routelab::CellType;

    routelab::Grid grid{3, 2};
    grid.set({0, 0}, CellType::Start);
    grid.set({2, 0}, CellType::Wall);
    grid.set({2, 1}, CellType::Goal);

    std::ostringstream output;
    routelab::render_terminal(grid, output);
    if (output.str() != "S . #\n. . G\n") {
        std::cerr << "Unexpected terminal output:\n" << output.str();
        return 1;
    }
}
