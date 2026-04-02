#pragma once
#include <vector>
#include "Snake.h"

class Food {
public:
    Food();
    void Place(int width, int height, const std::vector<Point>& occupied);
    void SetPosition(const Point& position);
    const Point& Position() const;

private:
    Point position_;
};
