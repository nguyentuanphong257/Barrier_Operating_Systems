#include "Config.hpp"
#include "barrier/BarrierFactory.hpp"
#include "benchmark/Benchmark.hpp"
#include "simulation/GameOfLife.hpp"
#include "simulation/Visualization.hpp"

#include <chrono>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace {

void print_usage(const char* prog) {
    std::cout
        << "Usage: " << prog << " [options]\n"
        << "Options:\n"
        << "  --mode <demo|trace|benchmark|barrier-benchmark> (default: benchmark)\n"
        << "  --barrier <central|sense|pthread|std>           (default: central)\n"
        << "  --threads <N>                                   (default: 4)\n"
        << "  --rows <R>                                      (default: 1024)\n"
        << "  --cols <C>                                      (default: 1024)\n"
        << "  --generations <G>                               (default: 10000)\n"
        << "  --seed <S>                                      (default: 42)\n"
        << "  --repeats <K>                                   (default: 5)\n"
        << "  --output <path>                                 (default: results/benchmark.csv)\n"
        << "  --visualize                                     (enable grid display in demo)\n"
        << "  --help                                          (show this help)\n";
}

Config parse_arguments(int argc, char* argv[], std::string& output_path) {
    Config config;
    output_path = "results/benchmark.csv";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        auto next_value = [&](const std::string& flag) -> std::string {
            if (i + 1 >= argc) {
                throw std::invalid_argument("Missing value for " + flag);
            }
            return argv[++i];
        };

        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            std::exit(0);
        } else if (arg == "--mode") {
            config.mode = next_value(arg);
        } else if (arg == "--barrier") {
            config.barrier_type = next_value(arg);
        } else if (arg == "--threads") {
            config.thread_count = std::stoi(next_value(arg));
        } else if (arg == "--rows") {
            config.rows = std::stoi(next_value(arg));
        } else if (arg == "--cols") {
            config.cols = std::stoi(next_value(arg));
        } else if (arg == "--generations") {
            config.generations = std::stoi(next_value(arg));
        } else if (arg == "--seed") {
            config.seed = static_cast<std::uint32_t>(std::stoul(next_value(arg)));
        } else if (arg == "--repeats") {
            config.repeat_count = std::stoi(next_value(arg));
        } else if (arg == "--output") {
            output_path = next_value(arg);
        } else if (arg == "--visualize") {
            config.visualize = true;
        } else {
            throw std::invalid_argument("Unknown argument: " + arg);
        }
    }
    return config;
}

void validate_config(const Config& config) {
    if (config.thread_count <= 0) {
        throw std::invalid_argument("thread_count must be positive");
    }
    if (config.rows <= 0 || config.cols <= 0) {
        throw std::invalid_argument("rows and cols must be positive");
    }
    if (config.generations <= 0) {
        throw std::invalid_argument("generations must be positive");
    }
    if (config.repeat_count <= 0) {
        throw std::invalid_argument("repeat_count must be positive");
    }
    if (config.barrier_type != "central" && config.barrier_type != "sense" &&
        config.barrier_type != "pthread" && config.barrier_type != "std") {
        throw std::invalid_argument("Invalid barrier_type: " + config.barrier_type);
    }
    if (config.mode != "demo" && config.mode != "trace" &&
        config.mode != "benchmark" && config.mode != "barrier-benchmark") {
        throw std::invalid_argument("Invalid mode: " + config.mode);
    }
    if (config.mode != "barrier-benchmark" && config.thread_count > config.rows) {
        throw std::invalid_argument("thread_count must be <= rows for Game of Life");
    }
}

void run_demo(const Config& config) {
    auto barrier1 = BarrierFactory::create(config.barrier_type, config.thread_count);
    auto barrier2 = BarrierFactory::create(config.barrier_type, config.thread_count);

    GameOfLife game(config.rows, config.cols);
    game.initialize_grid(config.seed);

    std::cout << "[DEMO] Barrier: " << barrier1->name()
              << " | Grid: " << config.rows << "x" << config.cols
              << " | Threads: " << config.thread_count
              << " | Generations: " << config.generations << "\n";
    render_grid(game.get_current_grid(), 0);

    std::vector<std::thread> threads;
    threads.reserve(static_cast<std::size_t>(config.thread_count));

    for (int id = 0; id < config.thread_count; ++id) {
        RowRange range = partition_rows(config.rows, config.thread_count, id);
        threads.emplace_back([&, id, range]() {
            for (int gen = 0; gen < config.generations; ++gen) {
                game.update_region(range.start_row, range.end_row);
                barrier1->wait(id);
                if (id == 0) {
                    game.swap_buffers();
                    render_grid(game.get_current_grid(), gen + 1);
                }
                barrier2->wait(id);
            }
        });
    }
    for (auto& t : threads) {
        t.join();
    }
}

void run_trace(const Config& config) {
    auto barrier1 = BarrierFactory::create(config.barrier_type, config.thread_count);
    auto barrier2 = BarrierFactory::create(config.barrier_type, config.thread_count);

    GameOfLife game(config.rows, config.cols);
    game.initialize_grid(config.seed);

    std::vector<std::vector<std::string>> logs(static_cast<std::size_t>(config.thread_count));
    auto t0 = std::chrono::steady_clock::now();

    std::vector<std::thread> threads;
    threads.reserve(static_cast<std::size_t>(config.thread_count));

    for (int id = 0; id < config.thread_count; ++id) {
        RowRange range = partition_rows(config.rows, config.thread_count, id);
        threads.emplace_back([&, id, range]() {
            auto elapsed_us = [&]() {
                return std::chrono::duration_cast<std::chrono::microseconds>(
                           std::chrono::steady_clock::now() - t0)
                    .count();
            };
            auto& my_log = logs[static_cast<std::size_t>(id)];
            for (int gen = 0; gen < config.generations; ++gen) {
                game.update_region(range.start_row, range.end_row);
                my_log.push_back("[t=" + std::to_string(elapsed_us()) + "us] Worker " +
                                 std::to_string(id) + " gen " + std::to_string(gen) + " -> wait B1");
                barrier1->wait(id);
                my_log.push_back("[t=" + std::to_string(elapsed_us()) + "us] Worker " +
                                 std::to_string(id) + " gen " + std::to_string(gen) + " <- exit B1");
                if (id == 0) {
                    game.swap_buffers();
                }
                barrier2->wait(id);
                my_log.push_back("[t=" + std::to_string(elapsed_us()) + "us] Worker " +
                                 std::to_string(id) + " gen " + std::to_string(gen) + " <- exit B2");
            }
        });
    }
    for (auto& t : threads) {
        t.join();
    }

    std::cout << "[TRACE] Barrier: " << barrier1->name() << "\n";
    for (int id = 0; id < config.thread_count; ++id) {
        for (const auto& line : logs[static_cast<std::size_t>(id)]) {
            std::cout << line << "\n";
        }
    }
}

void run_benchmark_mode(const Config& config, const std::string& output_path) {
    GameOfLife serial_game(config.rows, config.cols);
    serial_game.initialize_grid(config.seed);
    auto s_start = std::chrono::steady_clock::now();
    serial_game.run_serial(config.generations);
    auto s_end = std::chrono::steady_clock::now();
    double serial_sec = std::chrono::duration<double>(s_end - s_start).count();

    std::vector<BenchmarkResult> results;
    results.reserve(static_cast<std::size_t>(config.repeat_count));

    for (int run_id = 1; run_id <= config.repeat_count; ++run_id) {
        BenchmarkResult res = run_game_benchmark(config);
        res.run_id = run_id;
        if (res.elapsed_sec > 0.0) {
            double sp = calculate_speedup(serial_sec, res.elapsed_sec);
            res.speedup = sp;
            res.efficiency = calculate_efficiency(sp, config.thread_count);
        }
        std::cout << "[" << config.barrier_type << " | N=" << config.thread_count
                  << " | Run " << run_id << "/" << config.repeat_count << "] "
                  << "time=" << res.elapsed_sec << "s"
                  << " | speedup=" << res.speedup.value_or(0.0) << "x"
                  << " | eff=" << res.efficiency.value_or(0.0) << "%\n";
        results.push_back(res);
    }

    export_csv(output_path, results);
    std::cout << "Da xuat ket qua CSV tai: " << output_path << "\n";
}

void run_barrier_benchmark_mode(const Config& config, const std::string& output_path) {
    std::vector<BenchmarkResult> results;
    results.reserve(static_cast<std::size_t>(config.repeat_count));

    for (int run_id = 1; run_id <= config.repeat_count; ++run_id) {
        BenchmarkResult res = run_barrier_benchmark(config);
        res.run_id = run_id;
        std::cout << "[" << config.barrier_type << " | N=" << config.thread_count
                  << " | Run " << run_id << "/" << config.repeat_count << "] "
                  << "time=" << res.elapsed_sec << "s"
                  << " | overhead=" << res.overhead_us.value_or(0.0) << "us"
                  << " | throughput=" << res.barrier_throughput.value_or(0.0) << " rounds/s\n";
        results.push_back(res);
    }

    export_csv(output_path, results);
    std::cout << "Da xuat ket qua CSV tai: " << output_path << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        std::string output_path;
        Config config = parse_arguments(argc, argv, output_path);
        validate_config(config);

        if (config.mode == "demo") {
            run_demo(config);
        } else if (config.mode == "trace") {
            run_trace(config);
        } else if (config.mode == "benchmark") {
            run_benchmark_mode(config, output_path);
        } else if (config.mode == "barrier-benchmark") {
            run_barrier_benchmark_mode(config, output_path);
        }
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}