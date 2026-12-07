#include "simulation/Visualization.hpp"

#include <iostream>
#include <string>

void render_grid(const Grid& grid, int generation) {
    std::string buffer;
    buffer.reserve(static_cast<std::size_t>(grid.rows()) * static_cast<std::size_t>(grid.cols() + 1) + 64);

    buffer += "=== Generation " + std::to_string(generation) + " ===\n";
    for (int row = 0; row < grid.rows(); ++row) {
        for (int col = 0; col < grid.cols(); ++col) {
            buffer += (grid.get_cell(row, col) == ALIVE) ? '#' : '.';
        }
        buffer += '\n';
    }
    std::cout << buffer << std::flush;
}