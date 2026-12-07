#include "simulation/Worker.hpp"

Worker::Worker(int worker_id,
               int generations,
               RowRange row_range,
               GameOfLife& game,
               IBarrier& barrier1,
               IBarrier& barrier2)
    : worker_id_(worker_id),
      generations_(generations),
      row_range_(row_range),
      game_(game),
      barrier1_(barrier1),
      barrier2_(barrier2) {}

void Worker::run() {
    for (int generation = 0; generation < generations_; ++generation) {
        game_.update_region(row_range_.start_row, row_range_.end_row);
        barrier1_.wait(worker_id_);
        if (worker_id_ == 0) {
            game_.swap_buffers();
        }
        barrier2_.wait(worker_id_);
    }
}