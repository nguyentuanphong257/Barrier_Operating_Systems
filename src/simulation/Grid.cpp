#include "simulation/Grid.hpp"

#include <stdexcept>
#include <utility>

Grid::Grid(int rows, int cols)
    : rows_(rows),
      cols_(cols),
      cells_(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols), DEAD) {
    if (rows < 0 || cols < 0) {
        throw std::invalid_argument("Grid dimensions must be non-negative");
    }
}

Cell Grid::get_cell(int row, int col) const {
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
        throw std::out_of_range("Grid index out of range");
    }
    std::size_t index = static_cast<std::size_t>(row) * static_cast<std::size_t>(cols_) +
                        static_cast<std::size_t>(col);
    return cells_[index];
}

void Grid::set_cell(int row, int col, Cell state) {
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
        throw std::out_of_range("Grid index out of range");
    }
    std::size_t index = static_cast<std::size_t>(row) * static_cast<std::size_t>(cols_) +
                        static_cast<std::size_t>(col);
    cells_[index] = state;
}

void Grid::swap(Grid& other) noexcept {
    std::swap(rows_, other.rows_);
    std::swap(cols_, other.cols_);
    cells_.swap(other.cells_);
}

bool Grid::operator==(const Grid& other) const {
    return rows_ == other.rows_ && cols_ == other.cols_ && cells_ == other.cells_;
}