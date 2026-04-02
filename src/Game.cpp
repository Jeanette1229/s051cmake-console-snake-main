#include "Game.h"
#include <windows.h>
#include <chrono>
#include <thread>
#include <cstdlib>

Game::Game(int width, int height)
    : width_(width),
      height_(height),
      score_(0),
      state_(GameState::Start),
      quit_(false),
      saveRequested_(false),
      loadRequested_(false),
      newGameRequested_(false),
      statusMessage_("Press N to start, L to load, P to save, X to quit"),
      saveFilePath_("save.txt") {
}

bool Game::Initialize() {
    SetConsoleOutputCP(CP_UTF8);
    srand(static_cast<unsigned int>(time(nullptr)));
    if (!renderer_.Initialize(width_, height_)) {
        statusMessage_ = "Renderer initialization failed.";
        return false;
    }

    ResetGame();
    return true;
}

void Game::ResetGame() {
    snake_.Reset(width_ / 2, height_ / 2);
    snake_.SetDirection(Direction::Right);
    food_.Place(width_, height_, snake_.Body());
    score_ = 0;
    state_ = GameState::Start;
    statusMessage_ = "Press N to start, L to load, P to save, X to quit.";
}

void Game::HandleInput() {
    input_.Process(state_, snake_, quit_, saveRequested_, loadRequested_, newGameRequested_);
}

void Game::Update() {
    if (state_ != GameState::Running) {
        return;
    }

    if (snake_.Move(width_, height_)) {
        if (snake_.HasSelfCollision()) {
            state_ = GameState::GameOver;
            statusMessage_ = "Game Over. Press N to restart or X to quit.";
            return;
        }

        if (snake_.Head() == food_.Position()) {
            score_ += 10;
            snake_.Grow();
            food_.Place(width_, height_, snake_.Body());
        }
    }
}

void Game::Render() {
    renderer_.Render(snake_, food_, score_, state_, statusMessage_);
}

bool Game::SaveGame() {
    return saveSystem_.Save(saveFilePath_, snake_, food_, score_, snake_.CurrentDirection(), state_);
}

bool Game::LoadGame() {
    Snake loadedSnake;
    Food loadedFood;
    int loadedScore = 0;
    Direction loadedDirection = Direction::Stop;
    GameState loadedState = GameState::Start;

    if (!saveSystem_.Load(saveFilePath_, loadedSnake, loadedFood, loadedScore, loadedDirection, loadedState, width_, height_)) {
        return false;
    }

    snake_ = loadedSnake;
    food_ = loadedFood;
    score_ = loadedScore;
    state_ = loadedState;
    snake_.SetDirection(loadedDirection);
    return true;
}

void Game::Run() {
    if (!Initialize()) {
        return;
    }

    while (!quit_) {
        HandleInput();

        if (newGameRequested_) {
            ResetGame();
            newGameRequested_ = false;
        }

        if (loadRequested_) {
            if (LoadGame()) {
                statusMessage_ = "Loaded save.txt.";
            } else {
                statusMessage_ = "Load failed.";
            }
            loadRequested_ = false;
        }

        if (saveRequested_) {
            if (SaveGame()) {
                statusMessage_ = "Saved save.txt.";
            } else {
                statusMessage_ = "Save failed.";
            }
            saveRequested_ = false;
        }

        Update();
        Render();

        if (state_ == GameState::Running) {
            int delay = std::max(60, 220 - score_);
            std::this_thread::sleep_for(std::chrono::milliseconds(delay));
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    renderer_.Shutdown();
}
