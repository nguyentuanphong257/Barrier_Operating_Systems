#include "barrier/PthreadBarrier.hpp"
#include "simulation/GameOfLife.hpp"
#include "simulation/WorkerThreadManager.hpp"

#include <cassert>
#include <iostream>

// G01: Block (tinh, giu nguyen sau nhieu the he)
void test_block() {
    GameOfLife game(6, 6);
    game.set_cell(2, 2, ALIVE);
    game.set_cell(2, 3, ALIVE);
    game.set_cell(3, 2, ALIVE);
    game.set_cell(3, 3, ALIVE);

    Grid expected = game.get_current_grid();
    game.run_serial(10);
    assert(game.get_current_grid() == expected);
    assert(game.count_live_cells() == 4);
    std::cout << "[PASS] G01: Block\n";
}

// G02: Blinker (dao dong chu ky 2)
void test_blinker() {
    GameOfLife game(5, 5);
    game.set_cell(2, 1, ALIVE);
    game.set_cell(2, 2, ALIVE);
    game.set_cell(2, 3, ALIVE);

    Grid gen0 = game.get_current_grid();
    game.run_serial(1);
    assert(game.get_current_grid().get_cell(1, 2) == ALIVE);
    assert(game.get_current_grid().get_cell(2, 2) == ALIVE);
    assert(game.get_current_grid().get_cell(3, 2) == ALIVE);
    assert(game.count_live_cells() == 3);

    game.run_serial(1);
    assert(game.get_current_grid() == gen0);
    std::cout << "[PASS] G02: Blinker\n";
}

// G03: Glider (dich chuyen xuong 1 hang, sang phai 1 cot sau 4 the he)
void test_glider() {
    GameOfLife game(10, 10);
    game.set_cell(1, 2, ALIVE);
    game.set_cell(2, 3, ALIVE);
    game.set_cell(3, 1, ALIVE);
    game.set_cell(3, 2, ALIVE);
    game.set_cell(3, 3, ALIVE);

    game.run_serial(4);
    assert(game.get_current_grid().get_cell(2, 3) == ALIVE);
    assert(game.get_current_grid().get_cell(3, 4) == ALIVE);
    assert(game.get_current_grid().get_cell(4, 2) == ALIVE);
    assert(game.get_current_grid().get_cell(4, 3) == ALIVE);
    assert(game.get_current_grid().get_cell(4, 4) == ALIVE);
    assert(game.count_live_cells() == 5);
    std::cout << "[PASS] G03: Glider\n";
}

// G04 - G06: Luoi chet, xu ly bien va chia hang khong chia het cho N
void test_edges_and_partition() {
    GameOfLife dead_game(8, 8);
    dead_game.run_serial(5);
    assert(dead_game.count_live_cells() == 0);

    GameOfLife corner_game(4, 4);
    corner_game.set_cell(0, 0, ALIVE);
    corner_game.set_cell(0, 1, ALIVE);
    corner_game.set_cell(1, 0, ALIVE);
    corner_game.run_serial(1);
    assert(corner_game.get_current_grid().get_cell(0, 0) == ALIVE);
    assert(corner_game.get_current_grid().get_cell(1, 1) == ALIVE);

    int total_covered = 0;
    int prev_end = 0;
    for (int i = 0; i < 3; ++i) {
        RowRange r = partition_rows(10, 3, i);
        assert(r.start_row == prev_end);
        assert(r.end_row >= r.start_row);
        total_covered += (r.end_row - r.start_row);
        prev_end = r.end_row;
    }
    assert(total_covered == 10);
    std::cout << "[PASS] G04-G06: Dead grid, boundary, and non-divisible partition\n";
}

// G07: Doi chieu tung o giua tuan tu va da luong voi PthreadBarrier that cua Phong
void test_serial_vs_parallel() {
    const int rows = 53;
    const int cols = 47;
    const int generations = 30;
    const std::uint32_t seed = 42;

    GameOfLife serial_game(rows, cols);
    serial_game.initialize_grid(seed);
    serial_game.run_serial(generations);

    for (int threads : {1, 2, 3, 4, 8}) {
        GameOfLife parallel_game(rows, cols);
        parallel_game.initialize_grid(seed);

        PthreadBarrier barrier1(threads);
        PthreadBarrier barrier2(threads);
        WorkerThreadManager manager(threads, generations, parallel_game, barrier1, barrier2);
        manager.run_simulation();

        assert(parallel_game.get_current_grid() == serial_game.get_current_grid());
    }
    std::cout << "[PASS] G07: Serial == Parallel with PthreadBarrier (N = 1, 2, 3, 4, 8)\n";
}

int main() {
    test_block();
    test_blinker();
    test_glider();
    test_edges_and_partition();
    test_serial_vs_parallel();
    std::cout << "TAT CA BAI TEST GAME OF LIFE DEU DAT!\n";
    return 0;
}