
#ifndef BARRIER_FACTORY_HPP
#define BARRIER_FACTORY_HPP

#include "IBarrier.hpp"
#include <memory>
#include <string>

class BarrierFactory
{
public:
    static std::unique_ptr<IBarrier> create(
        const std::string& type,
        int thread_count
    );
};

#endif
