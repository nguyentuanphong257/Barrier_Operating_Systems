#include "simulation/WorkerThreadManager.hpp"

#include <chrono>
#include <stdexcept>

WorkerThreadManager::WorkerThreadManager(int thread_count,
                                         int generations,
                                         GameOfLife& game,
                                         IBarrier& barrier1,
                                         IBarrier& barrier2)
    : thread_count_(thread_count),
      generations_(generations),
      game_(game),
      barrier1_(barrier1),
      barrier2_(barrier2) {
    if (thread_count_ <= 0) {
        throw std::invalid_argument("thread_count must be positive");
    }
    if (generations_ < 0) {
        throw std::invalid_argument("generations must be non-negative");
    }
}

void WorkerThreadManager::create_workers() {
    workers_.clear();
    workers_.reserve(static_cast<std::size_t>(thread_count_));
    const int total_rows = game_.get_current_grid().rows();

    for (int i = 0; i < thread_count_; ++i) {
        RowRange range = partition_rows(total_rows, thread_count_, i);
        workers_.emplace_back(i, generations_, range, game_, barrier1_, barrier2_);
    }
}

void WorkerThreadManager::start_workers() {
    if (workers_.empty()) {
        create_workers();
    }
    threads_.clear();
    threads_.reserve(static_cast<std::size_t>(thread_count_));

    for (int i = 0; i < thread_count_; ++i) {
        threads_.emplace_back(&Worker::run, &workers_[static_cast<std::size_t>(i)]);
    }
}

void WorkerThreadManager::join_workers() {
    for (auto& t : threads_) {
        if (t.joinable()) {
            t.join();
        }
    }
    threads_.clear();
}

double WorkerThreadManager::run_simulation() {
    create_workers();
    auto start_time = std::chrono::steady_clock::now();
    start_workers();
    join_workers();
    auto end_time = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = end_time - start_time;
    return elapsed.count();
}