#pragma once
#include <vector>

class Snow;

class SnowPool {
public:
    SnowPool();

    Snow* get();

    void release(Snow* s);

    size_t inactive_count() const { return inactive_.size(); }

private:
    std::vector<Snow*> inactive_;
};
