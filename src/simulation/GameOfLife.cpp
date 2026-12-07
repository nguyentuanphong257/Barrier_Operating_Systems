#include "simulation/GameOfLife.hpp"

#include <random>
#include <stdexcept>

RowRange partition_rows(int rows, int thread_count, int worker_id) {
    if (rows < 0 || thread_count <= 0 || worker_id < 0 || worker_id >= thread_count) {
        throw std::invalid_argument("Invalid arguments for partition_rows");
    }
    int start_row = static_cast<int>((static_cast<long long>(worker_id) * rows) / thread_count);
    int end_row = static_cast<int>((static_cast<long long>(worker_id + 1) * rows) / thread_count);
    return RowRange{start_row, end_row};
}

GameOfLife::GameOfLife(int rows, int cols)
    : current_grid_(rows, cols), next_grid_(rows, cols) {}

void GameOfLife::initialize_grid(std::uint32_t seed) {
    std::mt19937 rng(seed);
    std::bernoulli_distribution dist(0.3);

    for (int row = 0; row < current_grid_.rows(); ++row) {
        for (int col = 0; col < current_grid_.cols(); ++col) {
            current_grid_.set_cell(row, col, dist(rng) ? ALIVE : DEAD);
            next_grid_.set_cell(row, col, DEAD);
        }
    }
}

void GameOfLife::set_cell(int row, int col, Cell state) {
    current_grid_.set_cell(row, col, state);
}

int GameOfLife::count_neighbors(int row, int col) const {
    int live_neighbors = 0;
    const int total_rows = current_grid_.rows();
    const int total_cols = current_grid_.cols();

    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int nr = row + dr;
            int nc = col + dc;
            if (nr >= 0 && nr < total_rows && nc >= 0 && nc < total_cols) {
                if (current_grid_.get_cell(nr, nc) == ALIVE) {
                    ++live_neighbors;
                }
            }
        }
    }
    return live_neighbors;
}

Cell GameOfLife::calculate_next_state(Cell current_state, int live_neighbors) {
    bool is_alive = (current_state == ALIVE);
    if (is_alive) {
        return (live_neighbors == 2 || live_neighbors == 3) ? ALIVE : DEAD;
    }
    return (live_neighbors == 3) ? ALIVE : DEAD;
}

void GameOfLife::update_region(int start_row, int end_row) {
    const int total_cols = current_grid_.cols();
    for (int row = start_row; row < end_row; ++row) {
        for (int col = 0; col < total_cols; ++col) {
            Cell current_state = current_grid_.get_cell(row, col);
            int live_neighbors = count_neighbors(row, col);
            Cell next_state = calculate_next_state(current_state, live_neighbors);
            next_grid_.set_cell(row, col, next_state);
        }
    }
}

void GameOfLife::swap_buffers() {
    current_grid_.swap(next_grid_);
}

const Grid& GameOfLife::get_current_grid() const {
    return current_grid_;
}

std::size_t GameOfLife::count_live_cells() const {
    std::size_t count = 0;
    for (int row = 0; row < current_grid_.rows(); ++row) {
        for (int col = 0; col < current_grid_.cols(); ++col) {
            if (current_grid_.get_cell(row, col) == ALIVE) {
                ++count;
            }
        }
    }
    return count;
}

void GameOfLife::run_serial(int generations) {
    for (int generation = 0; generation < generations; ++generation) {
        update_region(0, current_grid_.rows());
        swap_buffers();
    }
}