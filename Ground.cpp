#include "Ground.hpp"
#include "Grid.hpp"

Ground::Ground(int x, int y) : x_(x), y_(y) {}

void Ground::update(float) {

}

void Ground::physics_step(float, Grid&) {

}

void Ground::render(Grid& g) const {
	g.set(x_, y_, CellType::Ground);
}



