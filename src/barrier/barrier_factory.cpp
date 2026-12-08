
#include "barrier/BarrierFactory.hpp"

#include "barrier/PthreadBarrier.hpp"
#include "barrier/central_counter_barrier.hpp"
#include "barrier/sense_reversing_barrier.hpp"
#include "barrier/std_barrier.hpp"

#include <stdexcept>

std::unique_ptr<IBarrier> BarrierFactory::create(
    const std::string& type,
    int thread_count)
{
    if (type == "pthread")
    {
        return std::make_unique<PthreadBarrier>(
            thread_count
        );
    }
    else if (type == "central")
    {
        return std::make_unique<CentralCounterBarrier>(
            thread_count
        );
    }
    else if (type == "sense")
    {
        return std::make_unique<SenseReversingBarrier>(
            thread_count
        );
    }
    else if (type == "std")
    {
        return std::make_unique<StdBarrier>(
            thread_count
        );
    }

    throw std::invalid_argument(
        "Unknown barrier type: " + type
    );
}
