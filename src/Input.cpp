#include "Input.h"
#include "Game.h"
#include <conio.h>

void InputManager::Process(GameState& state, Snake& snake, bool& quit, bool& saveRequested, bool& loadRequested, bool& newGameRequested) {
    saveRequested = false;
    loadRequested = false;
    newGameRequested = false;

    if (!_kbhit()) {
        return;
    }

    int key = _getch();
    if (key == 0 || key == 224) {
        int arrow = _getch();
        switch (arrow) {
        case 72:
            snake.SetDirection(Direction::Up);
            break;
        case 80:
            snake.SetDirection(Direction::Down);
            break;
        case 75:
            snake.SetDirection(Direction::Left);
            break;
        case 77:
            snake.SetDirection(Direction::Right);
            break;
        default:
            break;
        }

        if (state == GameState::Start) {
            state = GameState::Running;
        }

        return;
    }

    switch (key) {
    case 'x':
    case 'X':
        quit = true;
        break;
    case 'p':
    case 'P':
        saveRequested = true;
        break;
    case 'l':
    case 'L':
        loadRequested = true;
        break;
    case 'n':
    case 'N':
        newGameRequested = true;
        break;
    case ' ':
        if (state == GameState::Running) {
            state = GameState::Paused;
        } else if (state == GameState::Paused) {
            state = GameState::Running;
        }
        break;
    case 'w':
    case 'W':
        snake.SetDirection(Direction::Up);
        if (state == GameState::Start) {
            state = GameState::Running;
        }
        break;
    case 's':
    case 'S':
        snake.SetDirection(Direction::Down);
        if (state == GameState::Start) {
            state = GameState::Running;
        }
        break;
    case 'a':
    case 'A':
        snake.SetDirection(Direction::Left);
        if (state == GameState::Start) {
            state = GameState::Running;
        }
        break;
    case 'd':
    case 'D':
        snake.SetDirection(Direction::Right);
        if (state == GameState::Start) {
            state = GameState::Running;
        }
        break;
    case 'q':
    case 'Q':
        // reuse as quit if user presses Q in menu
        if (state != GameState::Running) {
            quit = true;
        }
        break;
    case 'y':
    case 'Y':
        if (state == GameState::GameOver) {
            newGameRequested = true;
        }
        break;
    default:
        break;
    }
}
