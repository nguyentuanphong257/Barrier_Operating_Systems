#include "benchmark/Benchmark.hpp"

#include "barrier/PthreadBarrier.hpp"
#include "simulation/GameOfLife.hpp"
#include "simulation/WorkerThreadManager.hpp"

#include <memory>
#include <stdexcept>

double calculate_speedup(double serial_time_sec, double parallel_time_sec) {
    if (parallel_time_sec <= 0.0) {
        throw std::invalid_argument("parallel_time_sec must be positive");
    }
    return serial_time_sec / parallel_time_sec;
}

double calculate_efficiency(double speedup, int thread_count) {
    if (thread_count <= 0) {
        throw std::invalid_argument("thread_count must be positive");
    }
    return 100.0 * speedup / static_cast<double>(thread_count);
}

BenchmarkResult run_game_benchmark(const Config& config) {
    std::unique_ptr<IBarrier> barrier1;
    std::unique_ptr<IBarrier> barrier2;

    if (config.barrier_type == "pthread") {
        barrier1 = std::make_unique<PthreadBarrier>(config.thread_count);
        barrier2 = std::make_unique<PthreadBarrier>(config.thread_count);
    } else {
        throw std::invalid_argument(
            "Barrier type '" + config.barrier_type +
            "' chua duoc tich hop. Hay dung 'pthread' cho den khi co BarrierFactory.");
    }

    GameOfLife game(config.rows, config.cols);
    game.initialize_grid(config.seed);

    WorkerThreadManager manager(
        config.thread_count, config.generations, game, *barrier1, *barrier2);
    double elapsed_sec = manager.run_simulation();

    BenchmarkResult result;
    result.mode = config.mode;
    result.barrier_type = config.barrier_type;
    result.thread_count = config.thread_count;
    result.rows = config.rows;
    result.cols = config.cols;
    result.generations = config.generations;
    result.barrier_rounds = 2 * config.generations;
    result.seed = config.seed;
    result.elapsed_sec = elapsed_sec;
    if (elapsed_sec > 0.0) {
        result.generation_throughput =
            static_cast<double>(config.generations) / elapsed_sec;
    }

    return result;
}