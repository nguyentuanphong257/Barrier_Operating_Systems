#ifndef WORKER_HPP
#define WORKER_HPP

#include "barrier/Ibarrier.hpp"
#include "simulation/GameOfLife.hpp"

class Worker {
public:
    Worker(int worker_id,
           int generations,
           RowRange row_range,
           GameOfLife& game,
           IBarrier& barrier1,
           IBarrier& barrier2);

    void run();

private:
    int worker_id_;
    int generations_;
    RowRange row_range_;
    GameOfLife& game_;
    IBarrier& barrier1_;
    IBarrier& barrier2_;
};

#endif