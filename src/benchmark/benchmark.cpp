#include "benchmark/Benchmark.hpp"

#include "barrier/BarrierFactory.hpp"
#include "simulation/GameOfLife.hpp"
#include "simulation/WorkerThreadManager.hpp"

#include <chrono>
#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

double calculate_overhead(double elapsed_sec, int barrier_rounds) {
    if (barrier_rounds <= 0) {
        throw std::invalid_argument("barrier_rounds must be positive");
    }
    return (elapsed_sec * 1e6) / static_cast<double>(barrier_rounds);
}

double calculate_throughput(int completed_rounds, double elapsed_sec) {
    if (elapsed_sec <= 0.0) {
        throw std::invalid_argument("elapsed_sec must be positive");
    }
    return static_cast<double>(completed_rounds) / elapsed_sec;
}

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

BenchmarkResult run_barrier_benchmark(const Config& config) {
    auto barrier = BarrierFactory::create(config.barrier_type, config.thread_count);
    const int rounds = config.generations;

    std::vector<std::thread> threads;
    threads.reserve(static_cast<std::size_t>(config.thread_count));

    auto start = std::chrono::steady_clock::now();
    for (int id = 0; id < config.thread_count; ++id) {
        threads.emplace_back([&, id]() {
            for (int r = 0; r < rounds; ++r) {
                barrier->wait(id);
            }
        });
    }
    for (auto& t : threads) {
        t.join();
    }
    auto end = std::chrono::steady_clock::now();
    double elapsed_sec = std::chrono::duration<double>(end - start).count();

    BenchmarkResult result;
    result.mode = config.mode;
    result.barrier_type = config.barrier_type;
    result.thread_count = config.thread_count;
    result.generations = rounds;
    result.barrier_rounds = rounds;
    result.seed = config.seed;
    result.elapsed_sec = elapsed_sec;
    if (elapsed_sec > 0.0) {
        result.overhead_us = calculate_overhead(elapsed_sec, rounds);
        result.barrier_throughput = calculate_throughput(rounds, elapsed_sec);
    }
    return result;
}

BenchmarkResult run_game_benchmark(const Config& config) {
    auto barrier1 = BarrierFactory::create(config.barrier_type, config.thread_count);
    auto barrier2 = BarrierFactory::create(config.barrier_type, config.thread_count);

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