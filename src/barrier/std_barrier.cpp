
#include "barrier/std_barrier.hpp"
#include <stdexcept>
#include <cstddef>

static std::ptrdiff_t validate_count(int num_threads)
{
    if (num_threads <= 0 ||
        num_threads > std::barrier<>::max())
    {
        throw std::invalid_argument("Invalid number of threads");
    }

    return num_threads;
}

StdBarrier::StdBarrier(int num_threads)
    : barrier(validate_count(num_threads))
{
}

void StdBarrier::wait(int worker_id)
{
    (void)worker_id;

    barrier.arrive_and_wait();
}

std::string StdBarrier::name() const
{
    return "StdBarrier";
}

