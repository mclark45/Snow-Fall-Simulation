#include "Engine.hpp"
#include "Snow.hpp"
#include "Cloud.hpp"
#include "Ground.hpp"
#include "Logger.hpp"
#include <Windows.h>
#include <iostream>

void Engine::run() {
    std::cout << "\x1B[?25l";
    
    initialize();
    Logger::Log("Entering main loop");


    Timer timer;

    while (running_) {
        float dt = timer.delta_time();
        float fixed_dt = 1.0f / 60.0f;

        process_input();
        update(dt);
        physics_step(fixed_dt, grid_);
        render();
    }

    Logger::Log("Exiting main loop");
    shutdown();
    std::cout << "\x1B[?25h";
}

void Engine::initialize() {

    Logger::Init("Engine.log");
    Logger::Log("Engine Starting...");

    int cloudLayer0 = 0;
    int cloudLayer1 = 0;
    int cloudLayer2 = 0;

    Logger::Log("Generating cloud layers...");
    for (int i = 0; i < Grid::WIDTH; ++i) {
        if (i % 4 != 1) {
            entities_.push_back(std::make_unique<Cloud>(i, 0, 0.5));
            cloudLayer0++;
        }

        if (i % 3 != 1) {
            entities_.push_back(std::make_unique<Cloud>(i, 1, 1.0));
            cloudLayer1++;
        }

        if (i % 5 == 1 || i % 4 == 1) {
            entities_.push_back(std::make_unique<Cloud>(i, 2, 1.5));
            cloudLayer2++;
        }
    }

    Logger::Log("Cloud summary: layer0=" + std::to_string(cloudLayer0) +
        ", layer1=" + std::to_string(cloudLayer1) +
        ", layer2=" + std::to_string(cloudLayer2));

    int groundBottom = 0;
    int groundUpper = 0;

    Logger::Log("Generating ground tiles...");
    for (int i = 0; i < Grid::WIDTH; ++i) {
        entities_.push_back(std::make_unique<Ground>(i, Grid::HEIGHT - 1));
        groundBottom++;

        if ((i / 5) % 2 == 0) {
            entities_.push_back(std::make_unique<Ground>(i, Grid::HEIGHT - 2));
            groundUpper++;
        }
    }

    Logger::Log("Ground summary: bottomRow=" + std::to_string(groundBottom) +
        ", upperRow=" + std::to_string(groundUpper));

    Logger::Log("Initialization complete.");
}

void Engine::process_input() {
    if (GetAsyncKeyState(VK_ESCAPE)) {
        running_ = false;
    }
}

void Engine::update(float dt) {
    snowSpawnTimer_ += dt;

    if (snowSpawnTimer_ >= snowSpawnInterval_) {
        spawn_snow();
        snowSpawnTimer_ -= snowSpawnInterval_;
    }


    // run update on each entity
    for (auto& e : entities_) {
        e->update(dt);
    }
}

void Engine::physics_step(float fixed_dt, Grid& grid_) {
    for (auto& e : entities_) {
        e->physics_step(fixed_dt, grid_);
    }
}

void Engine::render() {
    grid_.clear();
    std::cout << "\x1B[H";

    for (auto& e : entities_) {
        e->render(grid_);
    }
    
    grid_.render();
}

void Engine::shutdown() {
    int snowCount = 0;
    int cloudCount = 0;
    int groundCount = 0;

    for (auto& e : entities_) {
        if (auto s = dynamic_cast<Snow*>(e.get())) {
            if (s->isActive())
                snowCount++;
        }
        else if (dynamic_cast<Cloud*>(e.get())) {
            cloudCount++;
        }
        else if (dynamic_cast<Ground*>(e.get())) {
            groundCount++;
        }
    }

    Logger::Log("Shutdown summary:");
    Logger::Log("  Active snowflakes: " + std::to_string(snowCount));
    Logger::Log("  Clouds remaining: " + std::to_string(cloudCount));
    Logger::Log("  Ground tiles remaining: " + std::to_string(groundCount));

    Logger::Log("Engine shutting down...");
    Logger::Shutdown();
}

void Engine::spawn_snow() {
    int x = rand() % Grid::WIDTH;
    int y = 2;
    float speed = random_speed();

    // Try to reuse from pool
    Snow* flake = snowPool_.get();

    if (!flake) {
        // Engine creates a new Snow because pool is empty
        entities_.push_back(std::make_unique<Snow>());

        // Get raw pointer to the newly created Snow
        auto& ptr = entities_.back();
        flake = static_cast<Snow*>(ptr.get());

        // Attach pool pointer so Snow can call pool_->release(this)
        flake->setPool(&snowPool_);
    }

    flake->reset(x, y, speed);

    Logger::Log("Spawning snow at x=" + std::to_string(x) +
        ", y=" + std::to_string(y));
}

float Engine::random_speed() {
    return 5.0f + static_cast<float>(rand() % 10);
}
