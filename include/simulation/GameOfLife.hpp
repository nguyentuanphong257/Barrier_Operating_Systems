#ifndef GAME_OF_LIFE_HPP
#define GAME_OF_LIFE_HPP

#include "simulation/Grid.hpp"

#include <cstddef>
#include <cstdint>

struct RowRange {
    int start_row;
    int end_row;
};

RowRange partition_rows(int rows, int thread_count, int worker_id);

class GameOfLife {
public:
    GameOfLife(int rows, int cols);

    void initialize_grid(std::uint32_t seed);
    void set_cell(int row, int col, Cell state);

    int count_neighbors(int row, int col) const;
    static Cell calculate_next_state(Cell current_state, int live_neighbors);

    void update_region(int start_row, int end_row);
    void swap_buffers();

    const Grid& get_current_grid() const;
    std::size_t count_live_cells() const;
    void run_serial(int generations);

private:
    Grid current_grid_;
    Grid next_grid_;
};

#endif