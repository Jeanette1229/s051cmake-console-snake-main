#pragma once
#include "Snake.h"

enum class GameState;

class InputManager {
public:
    void Process(GameState& state, Snake& snake, bool& quit, bool& saveRequested, bool& loadRequested, bool& newGameRequested);
};
