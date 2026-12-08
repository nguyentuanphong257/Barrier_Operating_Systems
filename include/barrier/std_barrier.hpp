
#ifndef STD_BARRIER_HPP
#define STD_BARRIER_HPP

#include "IBarrier.hpp"
#include <barrier>

class StdBarrier : public IBarrier
{
private:
    std::barrier<> barrier;

public:
    explicit StdBarrier(int num_threads);

    void wait(int worker_id) override;

    std::string name() const override;

    ~StdBarrier() override = default;
};

#endif
