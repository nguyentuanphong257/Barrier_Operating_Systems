#include "barrier/IBarrier.hpp"
#include "barrier/PthreadBarrier.hpp"
#include "barrier/central_counter_barrier.hpp"
#include "barrier/sense_reversing_barrier.hpp"
#include "barrier/std_barrier.hpp"
#include "barrier/BarrierFactory.hpp"

#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
#include <stdexcept>

// Ham kiem thu chung cho moi Barrier
bool test_phases(IBarrier& barrier,
                 int num_threads,
                 int num_phases,
                 bool staggered = false,
                 bool hold_last = false)
{
    std::vector<std::atomic<int>> arrived(num_phases);
    std::atomic<int> violations{0};

    for (auto& count : arrived)
    {
        count.store(0, std::memory_order_relaxed);
    }

    std::vector<std::thread> threads;
    threads.reserve(num_threads);

    for (int id = 0; id < num_threads; id++)
    {
        threads.emplace_back([&, id]()
        {
            for (int phase = 0; phase < num_phases; phase++)
            {
                // Tao chenhlech thoi diem den
                if (staggered)
                {
                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(id + 1)
                    );
                }

                // Co tinh cho luong cuoi den muon
                if (hold_last && id == num_threads - 1)
                {
                    while (arrived[phase].load(
                               std::memory_order_relaxed)
                           < num_threads - 1)
                    {
                        std::this_thread::yield();
                    }

                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(50)
                    );
                }

                // Thong bao da den
                arrived[phase].fetch_add(
                    1, std::memory_order_relaxed
                );

                // Dong bo cac luong
                barrier.wait(id);

                // Kiem tra vuot rao som
                if (arrived[phase].load(
                        std::memory_order_relaxed)
                    != num_threads)
                {
                    violations.fetch_add(
                        1, std::memory_order_relaxed
                    );
                }
            }
        });
    }

    for (auto& t : threads)
    {
        t.join();
    }

    int errors = violations.load(
        std::memory_order_relaxed
    );

    if (errors != 0)
    {
        std::cout << "Violations: " << errors << "\n";
    }

    return errors == 0;
}


// Khoi tao Barrier va chay mot test case
template<typename BarrierType>
bool run_case(const char* label,
              int num_threads,
              int num_phases,
              bool staggered = false,
              bool hold_last = false)
{
    BarrierType barrier(num_threads);

    std::cout << label
              << " | " << barrier.name()
              << " | Threads: " << num_threads
              << " | Phases: " << num_phases
              << " | " << std::flush;

    bool result = test_phases(
        barrier,
        num_threads,
        num_phases,
        staggered,
        hold_last
    );

    std::cout << (result ? "PASS" : "FAIL")
              << "\n";

    return result;
}


// Kiem tra tham so khoi tao khong hop le
template<typename BarrierType>
bool test_invalid_count(int num_threads)
{
    bool result = false;

    try
    {
        BarrierType barrier(num_threads);
    }
    catch (const std::invalid_argument&)
    {
        result = true;
    }
    catch (...)
    {
        result = false;
    }

    std::cout << "TC06"
              << " | Invalid count: " << num_threads
              << " | " << (result ? "PASS" : "FAIL")
              << "\n";

    return result;
}


// Chay toan bo test suite
template<typename BarrierType>
bool run_all_tests()
{
    bool all_passed = true;

    // TC01: Mot luong
    all_passed &= run_case<BarrierType>(
        "TC01", 1, 100
    );

    // TC02: Nhieu luong
    all_passed &= run_case<BarrierType>(
        "TC02", 4, 1
    );

    // TC03: Cac luong den khong dong thoi
    all_passed &= run_case<BarrierType>(
        "TC03", 4, 10, true
    );

    // TC04: Kiem tra vuot rao som
    all_passed &= run_case<BarrierType>(
        "TC04", 4, 1, false, true
    );

    // TC05: Tai su dung qua nhieu pha
    const int thread_counts[] = {2, 3, 4, 8, 16};

    for (int n : thread_counts)
    {
        all_passed &= run_case<BarrierType>(
            "TC05", n, 10000
        );
    }

    // TC06: Tham so khong hop le
    all_passed &= test_invalid_count<BarrierType>(0);
    all_passed &= test_invalid_count<BarrierType>(-1);

    return all_passed;
}


bool test_factory()
{
    const std::string types[] =
    {
        "pthread", "central", "sense", "std"
    };

    const std::string expected_names[] =
    {
        "PthreadBarrier",
        "CentralCounterBarrier",
        "SenseReversingBarrier",
        "StdBarrier"
    };

    bool all_passed = true;

    for (int i = 0; i < 4; i++)
    {
        auto barrier = BarrierFactory::create(
            types[i], 4
        );

        bool result =
            barrier != nullptr &&
            barrier->name() == expected_names[i] &&
            test_phases(*barrier, 4, 100);

        std::cout << "TC07 | "
                  << types[i] << " | "
                  << (result ? "PASS" : "FAIL")
                  << "\n";

        all_passed &= result;
    }

    bool invalid_type_passed = false;

    try
    {
        BarrierFactory::create("unknown", 4);
    }
    catch (const std::invalid_argument&)
    {
        invalid_type_passed = true;
    }

    std::cout << "TC07 | Invalid type | "
              << (invalid_type_passed ? "PASS" : "FAIL")
              << "\n";

    all_passed &= invalid_type_passed;

    const int invalid_counts[] = {0, -1};

    for (const auto& type : types)
    {
        for (int n : invalid_counts)
        {
            bool result = false;

            try
            {
                BarrierFactory::create(type, n);
            }
            catch (const std::invalid_argument&)
            {
                result = true;
            }

            std::cout << "TC07 | " << type
                      << " | Invalid count: " << n
                      << " | " << (result ? "PASS" : "FAIL")
                      << "\n";

            all_passed &= result;
        }
    }

    return all_passed;
}


int main()
{
    std::cout << "===== BARRIER TEST SUITE =====\n";

    bool result = true;

    std::cout << "\n===== PTHREAD BARRIER =====\n";
    result &= run_all_tests<PthreadBarrier>();

    std::cout << "\n===== CENTRAL COUNTER BARRIER =====\n";
    result &= run_all_tests<CentralCounterBarrier>();

    std::cout << "\n===== SENSE REVERSING BARRIER =====\n";
    result &= run_all_tests<SenseReversingBarrier>();

    std::cout << "\n===== STD BARRIER =====\n";
    result &= run_all_tests<StdBarrier>();

    std::cout << "\n===== BARRIER FACTORY =====\n";
    result &= test_factory();

    std::cout << "\nFinal result: "
              << (result ? "ALL TESTS PASSED"
                         : "TEST FAILED")
              << "\n";

    return result ? 0 : 1;
}
