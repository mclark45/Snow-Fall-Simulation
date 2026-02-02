#pragma once
#include "Timer.hpp"
#include "Entity.hpp"
#include "Grid.hpp"
#include "SnowPool.hpp"
#include <vector>
#include <memory>

class Engine {
public:
    void run();

private:
    void initialize();
    void process_input();
    void update(float dt);
    void physics_step(float fixed_dt, Grid& grid_);
    void render();
    void shutdown();

    void spawn_snow();
    float random_speed();

    Grid grid_;
    bool running_ = true;
    float snowSpawnTimer_ = 0.0f;
    float snowSpawnInterval_ = 0.5f;
    std::vector<std::unique_ptr<Entity>> entities_;
    SnowPool snowPool_;
};

