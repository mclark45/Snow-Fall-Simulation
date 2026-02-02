#pragma once
#include "Entity.hpp"

class Cloud : public Entity {
public:
	Cloud(int x, int y, float speed);

	void update(float dt) override;
	void physics_step(float fixed_dt, Grid& grid) override;
	void render(Grid& g) const override;


private:
	int x_;
	int y_;
	float speed_;
	float accumulator_;
};