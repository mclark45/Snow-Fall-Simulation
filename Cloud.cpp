#include "Cloud.hpp"
#include "Grid.hpp"

Cloud::Cloud(int x, int y, float speed) : x_(x), y_(y), speed_(speed), accumulator_(0.0) {}

void Cloud::update(float dt) {
	float dx = speed_ * dt;
	accumulator_ += dx;

	if (accumulator_ >= 1.0f) {
		x_ += 1.0f;
		accumulator_ -= 1.0f;
	}

	
	if (x_ >= Grid::WIDTH) {
		x_ = 0;
	}

}

void Cloud::physics_step(float, Grid&) {

}

void Cloud::render(Grid& g) const {
	g.set(x_, y_, CellType::Cloud);
}