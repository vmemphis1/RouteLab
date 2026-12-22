#include "routelab/grid.hpp"

#include <stdexcept>

namespace routelab {

Grid::Grid(int width, int height) : width_(width) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Grid dimensions must be positive");
    }

    const auto columns = static_cast<std::size_t>(width);
    const auto rows = static_cast<std::size_t>(height);
    // Check before multiplying so the cell count cannot wrap around.
    if (rows > cells_.max_size() / columns) {
        throw std::length_error("Grid exceeds the maximum number of cells");
    }
    cells_.resize(rows * columns, CellType::Empty);
}

int Grid::width() const noexcept {
    return width_;
}

int Grid::height() const noexcept {
    return static_cast<int>(cells_.size() / static_cast<std::size_t>(width_));
}

bool Grid::contains(Position position) const noexcept {
    return position.x >= 0 && position.x < width() && position.y >= 0 && position.y < height();
}

std::size_t Grid::index(Position position) const {
    // Check each axis first. Otherwise (width, 0) would alias (0, 1).
    if (!contains(position)) {
        throw std::out_of_range("Position is outside the grid");
    }

    const auto row = static_cast<std::size_t>(position.y);
    return row * static_cast<std::size_t>(width_) + static_cast<std::size_t>(position.x);
}

CellType Grid::at(Position position) const {
    return cells_[index(position)];
}

void Grid::set(Position position, CellType cell) {
    cells_[index(position)] = cell;
}

} // namespace routelab
