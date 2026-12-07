#ifndef GRID_HPP
#define GRID_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

using Cell = std::uint8_t;
constexpr Cell DEAD = 0;
constexpr Cell ALIVE = 1;

class Grid {
public:
    Grid(int rows = 0, int cols = 0);

    Cell get_cell(int row, int col) const;
    void set_cell(int row, int col, Cell state);

    int rows() const { return rows_; }
    int cols() const { return cols_; }

    void swap(Grid& other) noexcept;
    bool operator==(const Grid& other) const;

private:
    int rows_;
    int cols_;
    std::vector<Cell> cells_;
};

#endif