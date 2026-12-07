#include "barrier/PthreadBarrier.hpp"
#include <stdexcept>
#include <system_error>

PthreadBarrier::PthreadBarrier(int num_threads)
{
    if (num_threads <= 0)
    {
        throw std::invalid_argument("Giá trị luồng không hợp lệ");
    }

    int result = pthread_barrier_init(
        &barrier, nullptr, num_threads
    );

    if (result != 0)
    {
        throw std::system_error(
            result, std::generic_category()
        );
    }
}

void PthreadBarrier::wait(int worker_id)
{
    (void)worker_id;
    int result = pthread_barrier_wait(&barrier);
    if (result != 0 &&
        result != PTHREAD_BARRIER_SERIAL_THREAD)
    {
        throw std::system_error(
            result, std::generic_category()
        );
    }
}

std::string PthreadBarrier::name() const
{
    return "PthreadBarrier";
}

PthreadBarrier::~PthreadBarrier()
{
    pthread_barrier_destroy(&barrier);
}