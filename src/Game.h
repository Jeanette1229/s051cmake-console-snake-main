#pragma once
#include <string>
#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "Input.h"
#include "SaveSystem.h"

enum class GameState { Start, Running, Paused, GameOver };

class Game {
public:
    Game(int width, int height);
    bool Initialize();
    void Run();

private:
    void ResetGame();
    void HandleInput();
    void Update();
    void Render();
    bool SaveGame();
    bool LoadGame();

    int width_;
    int height_;
    Snake snake_;
    Food food_;
    Renderer renderer_;
    InputManager input_;
    SaveSystem saveSystem_;
    int score_;
    GameState state_;
    bool quit_;
    bool saveRequested_;
    bool loadRequested_;
    bool newGameRequested_;
    std::string statusMessage_;
    std::string saveFilePath_;
};
