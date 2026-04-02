#include "Food.h"
#include <algorithm>
#include <cstdlib>

Food::Food() {
    position_ = { 0, 0 };
}

void Food::Place(int width, int height, const std::vector<Point>& occupied) {
    if (width <= 0 || height <= 0) {
        position_ = { 0, 0 };
        return;
    }

    Point next;
    do {
        next.x = rand() % width;
        next.y = rand() % height;
    } while (std::find(occupied.begin(), occupied.end(), next) != occupied.end());

    position_ = next;
}

void Food::SetPosition(const Point& position) {
    position_ = position;
}

const Point& Food::Position() const {
    return position_;
}
