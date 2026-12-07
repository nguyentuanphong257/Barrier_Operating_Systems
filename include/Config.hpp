#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdint>
#include <string>

struct Config {
    int rows = 1024;
    int cols = 1024;
    int thread_count = 4;
    int generations = 10000;
    std::string barrier_type = "central";
    std::string mode = "benchmark";
    std::uint32_t seed = 42;
    int repeat_count = 5;
    bool visualize = false;
};

#endif