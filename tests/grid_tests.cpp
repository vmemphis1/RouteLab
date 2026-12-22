#include "routelab/grid.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>

namespace {

using routelab::CellType;
using routelab::Grid;
using routelab::Position;

// Unlike assert, these checks also run in Release builds.
void check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Exception, typename Operation>
void expect_throw(Operation operation, const char* message) {
    try {
        operation();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error(message);
}

void test_initial_state() {
    const Grid grid{3, 2};
    check(grid.width() == 3 && grid.height() == 2, "Unexpected grid dimensions");
    for (int y = 0; y < grid.height(); ++y) {
        for (int x = 0; x < grid.width(); ++x) {
            check(grid.contains({x, y}), "Valid position rejected");
            check(grid.at({x, y}) == CellType::Empty, "New cell should be empty");
        }
    }
}

void test_cell_updates() {
    Grid grid{3, 2};
    grid.set({2, 0}, CellType::Wall);
    grid.set({0, 1}, CellType::Start);
    grid.set({2, 1}, CellType::Goal);

    check(grid.at({2, 0}) == CellType::Wall, "Last column changed unexpectedly");
    check(grid.at({0, 1}) == CellType::Start, "First column changed unexpectedly");
    check(grid.at({2, 1}) == CellType::Goal, "Bottom-right cell was not updated");
    check(grid.at({1, 1}) == CellType::Empty, "Neighbor changed unexpectedly");

    Grid copy = grid;
    copy.set({2, 0}, CellType::Empty);
    check(copy.at({2, 0}) == CellType::Empty, "Could not clear a wall");
    check(grid.at({2, 0}) == CellType::Wall, "Copy shares storage with the original");
}

void test_bounds() {
    Grid grid{3, 2};
    grid.set({0, 1}, CellType::Goal);
    constexpr Position outside[] = {{-1, 0}, {0, -1}, {3, 0}, {0, 2}, {-1, 1}};
    for (const auto position : outside) {
        check(!grid.contains(position), "Invalid position accepted");
        expect_throw<std::out_of_range>([&] { (void)grid.at(position); }, "Invalid read accepted");
        expect_throw<std::out_of_range>([&] { grid.set(position, CellType::Wall); },
                                        "Invalid write accepted");
    }
    check(grid.at({0, 1}) == CellType::Goal, "Invalid write changed the next row");
}

void test_dimensions() {
    const Grid single{1, 1};
    check(single.contains({0, 0}) && !single.contains({1, 0}), "Incorrect 1x1 boundary");

    expect_throw<std::invalid_argument>([] { Grid{0, 1}; }, "Zero width accepted");
    expect_throw<std::invalid_argument>([] { Grid{1, 0}; }, "Zero height accepted");
    expect_throw<std::invalid_argument>([] { Grid{-1, 2}; }, "Negative width accepted");
    expect_throw<std::invalid_argument>([] { Grid{2, -1}; }, "Negative height accepted");
}

} // namespace

int main() {
    try {
        test_initial_state();
        test_cell_updates();
        test_bounds();
        test_dimensions();
    } catch (const std::exception& error) {
        std::cerr << "Grid test failed: " << error.what() << '\n';
        return 1;
    }
}
