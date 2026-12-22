#pragma once

namespace routelab {

// Zero-based coordinates from the top left. x increases rightward, y downward.
struct Position {
    int x{};
    int y{};

    bool operator==(const Position&) const = default;
};

} // namespace routelab
