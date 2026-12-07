#ifndef WORKER_THREAD_MANAGER_HPP
#define WORKER_THREAD_MANAGER_HPP

#include "barrier/Ibarrier.hpp"
#include "simulation/GameOfLife.hpp"
#include "simulation/Worker.hpp"

#include <thread>
#include <vector>

class WorkerThreadManager {
public:
    WorkerThreadManager(int thread_count,
                        int generations,
                        GameOfLife& game,
                        IBarrier& barrier1,
                        IBarrier& barrier2);

    void create_workers();
    void start_workers();
    void join_workers();
    double run_simulation();

private:
    int thread_count_;
    int generations_;
    GameOfLife& game_;
    IBarrier& barrier1_;
    IBarrier& barrier2_;
    std::vector<Worker> workers_;
    std::vector<std::thread> threads_;
};

#endif