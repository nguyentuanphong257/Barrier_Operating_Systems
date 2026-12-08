#ifndef CENTRAL_COUNTER_BARRIER_HPP
#define CENTRAL_COUNTER_BARRIER_HPP

#include "IBarrier.hpp"
#include <mutex>
#include <condition_variable>
#include <cstdint>

class CentralCounterBarrier : public IBarrier
{
private:
    const int num_threads;
    int arrived_count;
    std::uint64_t generation;

    std::mutex mtx;
    std::condition_variable cv;

public:
    explicit CentralCounterBarrier(int num_threads);

    void wait(int worker_id) override;

    std::string name() const override;

    ~CentralCounterBarrier() override = default;
};

#endif
