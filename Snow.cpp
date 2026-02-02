#include "Snow.hpp"
#include "Grid.hpp"
#include "Logger.hpp"

int Snow::maxHeight_ = Grid::HEIGHT - 15;
bool Snow::canAccumulate_ = true;

Snow::Snow() : x_(0), y_(0), speed_(0), accumulator_(0), landed_(false), active_(false), pool_(nullptr), windOffset_(0.0), windSpeed_(0) {}

Snow::Snow(int x, int y, float speed) : x_(x), y_(y), speed_(speed), accumulator_(0.0), landed_(false), active_(true), windOffset_(0.0), windSpeed_(0) {}

void Snow::reset(int x, int y, float speed) {
    x_ = x;
    y_ = y;
    speed_ = speed;
    accumulator_ = 0.0f;
    landed_ = false;
    active_ = true;
    windOffset_ = 0.0f;
    windSpeed_ = ((rand() % 51) - 25) / 100.0f;
}

void Snow::deactivate() {
    active_ = false;
}

void Snow::update(float dt) {

	float dy = speed_ * dt;
	accumulator_ += dy;
}

void Snow::physics_step(float fixed_dt, Grid& grid) {
    if (!active_ || landed_)
        return;

    float oldX = x_;
    windOffset_ += windSpeed_ * fixed_dt;

    if (windOffset_ >= 1.0f) {
        if (x_ < Grid::WIDTH - 1)
            x_ += 1;
        windOffset_ -= 1.0f;
    }
    else if (windOffset_ <= -1.0f) {
        if (x_ > 0)
            x_ -= 1;
        windOffset_ += 1.0f;
    }

    if (x_ != oldX) {
        Logger::Log("Snow drift: (" + std::to_string(oldX) + "," + std::to_string(y_) +
            ") -> (" + std::to_string(x_) + "," + std::to_string(y_) + ")");
    }

    if (accumulator_ >= 1.0f) {
        int below = y_ + 1;

        bool collision =
            below >= Grid::HEIGHT ||
            grid.get(x_, below) == CellType::Ground ||
            grid.get(x_, below) == CellType::GroundedSnow;

        if (collision) {

            if (canAccumulate_) {
                landed_ = true;

                Logger::Log("Snow landed at x=" + std::to_string(x_) +
                    ", y=" + std::to_string(y_));

                if (y_ <= maxHeight_) {
                    canAccumulate_ = false;
                    Logger::Log("Accumulation disabled: max height reached at y=" +
                        std::to_string(y_));
                }

                return;
            }

            Logger::Log("Snow pooled (accumulation disabled) at x=" +
                std::to_string(x_) + ", y=" + std::to_string(y_));

            active_ = false;
            if (pool_) pool_->release(this);
            return;
        }

        int oldY = y_;
        y_ += 1;
        accumulator_ -= 1.0f;

        if (y_ >= Grid::HEIGHT - 1) {
            Logger::Log("Snow pooled (off-screen) at x=" + std::to_string(x_) +
                ", y=" + std::to_string(y_));

            active_ = false;
            if (pool_) pool_->release(this);
        }
    }
}

void Snow::render(Grid& g) const {
    if (!landed_)
	    g.set(x_, y_, CellType::Snow);
    else {
        g.set(x_, y_, CellType::GroundedSnow);
    }
}

bool Snow::isActive() const { 
    return active_;
}
