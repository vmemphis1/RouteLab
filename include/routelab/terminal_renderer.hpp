#pragma once

#include <iosfwd>

namespace routelab {

class Grid;

void render_terminal(const Grid& grid, std::ostream& output);

} // namespace routelab
