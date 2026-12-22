#pragma once

#include "routelab/cell_type.hpp"
#include "routelab/position.hpp"

#include <cstddef>
#include <vector>

namespace routelab {

class Grid {
  public:
    // Both dimensions must be positive. All cells start empty.
    Grid(int width, int height);

    [[nodiscard]] int width() const noexcept;
    [[nodiscard]] int height() const noexcept;
    [[nodiscard]] bool contains(Position position) const noexcept;

    // Both operations throw std::out_of_range for coordinates outside the grid.
    [[nodiscard]] CellType at(Position position) const;
    void set(Position position, CellType cell);

  private:
    [[nodiscard]] std::size_t index(Position position) const;

    std::vector<CellType> cells_;
    int width_;
};

} // namespace routelab
