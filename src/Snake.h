#pragma once
#include <vector>

enum class Direction { Stop = 0, Left, Right, Up, Down };

struct Point {
    int x = 0;
    int y = 0;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class Snake {
public:
    Snake();
    void Reset(int startX, int startY);
    void SetDirection(Direction direction);
    Direction CurrentDirection() const;
    const std::vector<Point>& Body() const;
    const Point& Head() const;
    bool Move(int width, int height);
    void Grow();
    bool IsOccupying(const Point& point) const;
    bool HasSelfCollision() const;
    void SetBody(const std::vector<Point>& body);

private:
    std::vector<Point> body_;
    Direction direction_;
    bool growNext_ = false;
};
