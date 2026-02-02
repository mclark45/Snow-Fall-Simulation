#pragma once
#include "Entity.hpp"

class Ground : public Entity {
public:
	Ground(int x, int y);

	void update(float dt) override;
	void physics_step(float fixed_dt, Grid& grid) override;
	void render(Grid& g) const override;


private:
	int x_;
	int y_;
};