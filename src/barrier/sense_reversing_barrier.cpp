
#include "barrier/sense_reversing_barrier.hpp"
#include <stdexcept>
#include <thread>

SenseReversingBarrier::SenseReversingBarrier(int num_threads)
    : num_threads(num_threads),
      count(num_threads),
      global_sense(false),
      local_sense(num_threads > 0 ? num_threads : 0, 0)
{
    if (num_threads <= 0)
    {
        throw std::invalid_argument("Invalid number of threads");
    }
}

void SenseReversingBarrier::wait(int worker_id)
{
    bool my_sense = !local_sense[worker_id];

    local_sense[worker_id] = my_sense;

    int old_count = count.fetch_sub(
        1, std::memory_order_acq_rel
    );

    if (old_count == 1)
    {
        count.store(
            num_threads, std::memory_order_relaxed
        );

        global_sense.store(
            my_sense, std::memory_order_release
        );
    }
    else
    {
        while (global_sense.load(
                   std::memory_order_acquire)
               != my_sense)
        {
            std::this_thread::yield();
        }
    }
}

std::string SenseReversingBarrier::name() const
{
    return "SenseReversingBarrier";
}

