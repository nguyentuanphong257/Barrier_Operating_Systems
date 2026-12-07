#ifndef PTHREAD_BARRIER_HPP
#define PTHREAD_BARRIER_HPP

#include "IBarrier.hpp"
#include <pthread.h>

class PthreadBarrier : public IBarrier {
    private:
        pthread_barrier_t barrier;
    public:
        explicit PthreadBarrier(int num_threads);
        void wait(int worker_id) override;
        std::string name() const override;
        ~PthreadBarrier() override;
        PthreadBarrier(const PthreadBarrier&) = delete;
        PthreadBarrier& operator=(const PthreadBarrier&) = delete;
};

#endif