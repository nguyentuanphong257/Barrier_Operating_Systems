
#include "barrier/central_counter_barrier.hpp"
#include <stdexcept>

CentralCounterBarrier::CentralCounterBarrier(int num_threads)
    : num_threads(num_threads),
      arrived_count(0),
      generation(0)
{
    if (num_threads <= 0)
    {
        throw std::invalid_argument("Invalid number of threads");
    }
}

void CentralCounterBarrier::wait(int worker_id)
{
    (void)worker_id;

    std::unique_lock<std::mutex> lock(mtx);

    std::uint64_t my_generation = generation;

    arrived_count++;

    if (arrived_count == num_threads)
    {
        arrived_count = 0;

        generation++;

        lock.unlock();

        cv.notify_all();
    }
    else
    {
        cv.wait(lock, [this, my_generation]()
        {
            return generation != my_generation;
        });
    }
}

std::string CentralCounterBarrier::name() const
{
    return "CentralCounterBarrier";
}

