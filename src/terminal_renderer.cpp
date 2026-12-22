#include "routelab/terminal_renderer.hpp"

#include "routelab/grid.hpp"

#include <ostream>

namespace routelab {
namespace {

char symbol(CellType cell) {
    switch (cell) {
    case CellType::Empty:
        return '.';
    case CellType::Wall:
        return '#';
    case CellType::Start:
        return 'S';
    case CellType::Goal:
        return 'G';
    }
    return '?';
}

} // namespace

void render_terminal(const Grid& grid, std::ostream& output) {
    for (int y = 0; y < grid.height(); ++y) {
        for (int x = 0; x < grid.width(); ++x) {
            if (x != 0) {
                output << ' ';
            }
            output << symbol(grid.at({x, y}));
        }
        output << '\n';
    }
}

} // namespace routelab
