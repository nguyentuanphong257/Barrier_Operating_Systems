#include "benchmark/Benchmark.hpp"

#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace {
void write_optional_double(std::ofstream& out, const std::optional<double>& value) {
    if (value.has_value()) {
        out << std::fixed << std::setprecision(6) << *value;
    }
}

void write_optional_bool(std::ofstream& out, const std::optional<bool>& value) {
    if (value.has_value()) {
        out << (*value ? "true" : "false");
    }
}
}  // namespace

void export_csv(const std::string& file_path, const std::vector<BenchmarkResult>& results) {
    std::ofstream out(file_path);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot open CSV file for writing: " + file_path);
    }

    out << "mode,barrier_type,thread_count,rows,cols,generations,barrier_rounds,run_id,"
           "seed,elapsed_sec,overhead_us,barrier_throughput,generation_throughput,"
           "speedup,efficiency,is_correct\n";

    for (const auto& r : results) {
        out << r.mode << ','
            << r.barrier_type << ','
            << r.thread_count << ','
            << r.rows << ','
            << r.cols << ','
            << r.generations << ','
            << r.barrier_rounds << ','
            << r.run_id << ','
            << r.seed << ','
            << std::fixed << std::setprecision(6) << r.elapsed_sec << ',';
        write_optional_double(out, r.overhead_us);
        out << ',';
        write_optional_double(out, r.barrier_throughput);
        out << ',';
        write_optional_double(out, r.generation_throughput);
        out << ',';
        write_optional_double(out, r.speedup);
        out << ',';
        write_optional_double(out, r.efficiency);
        out << ',';
        write_optional_bool(out, r.is_correct);
        out << '\n';
    }
}