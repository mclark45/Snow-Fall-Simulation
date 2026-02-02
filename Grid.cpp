#include "Grid.hpp"
#include <iostream>

Grid::Grid() {
	clear();
}

void Grid::clear() {
	for (int y = 0; y < HEIGHT; ++y) {
		for (int x = 0; x < WIDTH; ++x) {
			cells_[y][x] = CellType::Empty;
		}
	}
}

void Grid::set(int x, int y, CellType type) {
	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
	cells_[y][x] = type;
}

CellType Grid::get(int x, int y) const {
	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return CellType::OutOfBounds;
	return cells_[y][x];
}

void Grid::render() const {
	for (int y = 0; y < HEIGHT; ++y) {
		for (int x = 0; x < WIDTH; ++x) {
			switch (cells_[y][x]) {
			case CellType::Empty:
				std::cout << ' ';
				break;
			case CellType::Snow:
				std::cout << "\x1B[37m*\x1B[0m";
				break;
			case CellType::GroundedSnow:
				std::cout << "\x1B[37m*\x1B[0m";
				break;
			case CellType::Cloud:
				std::cout << "\x1B[90m#\x1B[0m";
				break;
			case CellType::Ground:
				std::cout << "\x1B[38;5;94m=\x1B[0m";
				break;
			}
		}
		std::cout << "\n";
	}
}