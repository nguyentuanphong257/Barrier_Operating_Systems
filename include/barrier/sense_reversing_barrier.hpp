
#ifndef SENSE_REVERSING_BARRIER_HPP
#define SENSE_REVERSING_BARRIER_HPP

#include "IBarrier.hpp"
#include <atomic>
#include <vector>

class SenseReversingBarrier : public IBarrier
{
private:
    const int num_threads;

    std::atomic<int> count;

    std::atomic<bool> global_sense;

    std::vector<unsigned char> local_sense;

public:
    explicit SenseReversingBarrier(int num_threads);

    void wait(int worker_id) override;

    std::string name() const override;

    ~SenseReversingBarrier() override = default;
};

#endif
