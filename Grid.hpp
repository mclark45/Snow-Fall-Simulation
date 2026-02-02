#pragma once
#include "CellType.hpp"
#include <array>

class Grid {
public:
	static const int WIDTH = 60;
	static const int HEIGHT = 40;

	Grid();

	void clear();
	void set(int x, int y, CellType type);
	CellType get(int x, int y) const;

	void render() const;
	

private:
	std::array<std::array<CellType, WIDTH>, HEIGHT> cells_;
};