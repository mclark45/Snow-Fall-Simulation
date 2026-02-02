#include "SnowPool.hpp"
#include "Snow.hpp"
#include "Logger.hpp"

SnowPool::SnowPool() {
    inactive_.reserve(100);
    Logger::Log("SnowPool initialized with reserve=100");
}

Snow* SnowPool::get() {
    if (!inactive_.empty()) {
        Snow* s = inactive_.back();
        inactive_.pop_back();

        Logger::Log("SnowPool: Reusing Snow from pool. Inactive now = " +
            std::to_string(inactive_.size()));

        return s;
    }

    Logger::Log("SnowPool: Pool empty, engine will create new Snow");
    return nullptr;
}

void SnowPool::release(Snow* s) {
    inactive_.push_back(s);

    Logger::Log("SnowPool: Returned Snow to pool. Inactive now = " +
        std::to_string(inactive_.size()));
}