#pragma once
#include "Entity.hpp"
#include "SnowPool.hpp"

class Snow : public Entity {
public:
    Snow();
    Snow(int x, int y, float speed);

    void setPool(SnowPool* pool) { pool_ = pool; }

    void reset(int x, int y, float speed);
    void deactivate();

    void update(float dt) override;
    void physics_step(float fixed_dt, Grid& grid) override;
    void render(Grid& g) const override;
    bool isActive() const;

    static bool canAccumulate_;

private:
    int x_;
    int y_;
    static int maxHeight_;
    float speed_;
    float accumulator_;
    bool landed_;
    bool active_;
    float windOffset_;
    float windSpeed_;
    SnowPool* pool_ = nullptr;
};



