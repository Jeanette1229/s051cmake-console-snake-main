#pragma once
#include <string>
#include "gameplay/Snake.h"
#include "gameplay/Food.h"
#include "core/StateMachine.h"

class SaveSystem {
public:
    bool Save(const std::string& path, const Snake& snake, const Food& food, int score, Direction direction, GameState state);
    bool Load(const std::string& path, Snake& snake, Food& food, int& score, Direction& direction, GameState& state, int expectedWidth, int expectedHeight);
};
