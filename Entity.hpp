#pragma once
#include "Grid.hpp"
#include <vector>

class Entity {
public:
	virtual ~Entity() = default;
	virtual void update(float dt) = 0;
	virtual void physics_step(float fixed_dt, Grid& grid) = 0;
	virtual void render(Grid& g) const = 0;
};


