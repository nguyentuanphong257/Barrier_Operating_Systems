#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include "Config.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct BenchmarkResult {
    std::string mode;
    std::string barrier_type;
    int thread_count = 0;
    int rows = 0;
    int cols = 0;
    int generations = 0;
    int barrier_rounds = 0;
    int run_id = 0;
    std::uint32_t seed = 42;
    double elapsed_sec = 0.0;
    std::optional<double> overhead_us;
    std::optional<double> barrier_throughput;
    std::optional<double> generation_throughput;
    std::optional<double> speedup;
    std::optional<double> efficiency;
    std::optional<bool> is_correct;
};

BenchmarkResult run_barrier_benchmark(const Config& config);
BenchmarkResult run_game_benchmark(const Config& config);

double calculate_overhead(double elapsed_sec, int barrier_rounds);
double calculate_throughput(int completed_rounds, double elapsed_sec);
double calculate_speedup(double serial_time_sec, double parallel_time_sec);
double calculate_efficiency(double speedup, int thread_count);

void export_csv(const std::string& file_path, const std::vector<BenchmarkResult>& results);

#endif