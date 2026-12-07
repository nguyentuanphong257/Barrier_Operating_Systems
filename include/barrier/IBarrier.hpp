#ifndef IBARRIER_HPP
#define IBARRIER_HPP

#include <string>

class IBarrier {
    public:
        virtual void wait(int worker_id) = 0;
        virtual std::string name() const = 0;
        virtual ~IBarrier() = default;
};

#endif
