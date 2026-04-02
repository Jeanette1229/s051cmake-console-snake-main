#include "Snake.h"

Snake::Snake() {
    Reset(0, 0);
}

void Snake::Reset(int startX, int startY) {
    body_.clear();
    body_.push_back({ startX, startY });
    direction_ = Direction::Stop;
    growNext_ = false;
}

void Snake::SetDirection(Direction direction) {
    if (direction == Direction::Stop) {
        return;
    }

    if (body_.size() > 1) {
        if ((direction == Direction::Left && direction_ == Direction::Right) ||
            (direction == Direction::Right && direction_ == Direction::Left) ||
            (direction == Direction::Up && direction_ == Direction::Down) ||
            (direction == Direction::Down && direction_ == Direction::Up)) {
            return;
        }
    }

    direction_ = direction;
}

Direction Snake::CurrentDirection() const {
    return direction_;
}

const std::vector<Point>& Snake::Body() const {
    return body_;
}

const Point& Snake::Head() const {
    return body_.front();
}

bool Snake::Move(int width, int height) {
    if (direction_ == Direction::Stop) {
        return false;
    }

    Point nextHead = body_.front();
    switch (direction_) {
    case Direction::Left:
        nextHead.x--;
        break;
    case Direction::Right:
        nextHead.x++;
        break;
    case Direction::Up:
        nextHead.y--;
        break;
    case Direction::Down:
        nextHead.y++;
        break;
    default:
        break;
    }

    if (nextHead.x < 0) {
        nextHead.x = width - 1;
    } else if (nextHead.x >= width) {
        nextHead.x = 0;
    }

    if (nextHead.y < 0) {
        nextHead.y = height - 1;
    } else if (nextHead.y >= height) {
        nextHead.y = 0;
    }

    body_.insert(body_.begin(), nextHead);

    if (!growNext_) {
        body_.pop_back();
    } else {
        growNext_ = false;
    }

    return true;
}

void Snake::Grow() {
    growNext_ = true;
}

void Snake::SetBody(const std::vector<Point>& body) {
    if (!body.empty()) {
        body_ = body;
    }
}

bool Snake::IsOccupying(const Point& point) const {
    for (const Point& part : body_) {
        if (part == point) {
            return true;
        }
    }
    return false;
}

bool Snake::HasSelfCollision() const {
    const Point& head = Head();
    for (size_t index = 1; index < body_.size(); ++index) {
        if (body_[index] == head) {
            return true;
        }
    }
    return false;
}
