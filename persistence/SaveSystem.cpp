#include "persistence/SaveSystem.h"
#include <fstream>
#include <sstream>
#include <algorithm>

static std::string DirectionToString(Direction direction) {
    switch (direction) {
    case Direction::Left:
        return "Left";
    case Direction::Right:
        return "Right";
    case Direction::Up:
        return "Up";
    case Direction::Down:
        return "Down";
    default:
        return "Stop";
    }
}

static Direction StringToDirection(const std::string& text) {
    if (text == "Left") return Direction::Left;
    if (text == "Right") return Direction::Right;
    if (text == "Up") return Direction::Up;
    if (text == "Down") return Direction::Down;
    return Direction::Stop;
}

static std::string GameStateToString(GameState state) {
    switch (state) {
    case GameState::Menu:
        return "Menu";
    case GameState::Running:
        return "Running";
    case GameState::Paused:
        return "Paused";
    case GameState::GameOver:
        return "GameOver";
    case GameState::Exit:
        return "Exit";
    }
    return "Menu";
}

static GameState StringToGameState(const std::string& text) {
    if (text == "Menu" || text == "Start") return GameState::Menu;
    if (text == "Running") return GameState::Running;
    if (text == "Paused") return GameState::Paused;
    if (text == "GameOver") return GameState::GameOver;
    if (text == "Exit") return GameState::Exit;
    return GameState::Menu;
}

bool SaveSystem::Save(const std::string& path, const Snake& snake, const Food& food, int score, Direction direction, GameState state) {
    std::ofstream file(path, std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }

    file << "state " << GameStateToString(state) << '\n';
    file << "score " << score << '\n';
    file << "direction " << DirectionToString(direction) << '\n';
    file << "food " << food.Position().x << ' ' << food.Position().y << '\n';
    file << "snake";
    const auto& body = snake.Body();
    for (const auto& part : body) {
        file << ' ' << part.x << ',' << part.y;
    }
    file << '\n';
    return file.good();
}

bool SaveSystem::Load(const std::string& path, Snake& snake, Food& food, int& score, Direction& direction, GameState& state, int expectedWidth, int expectedHeight) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    std::vector<Point> loadedBody;
    Point foodPosition = { 0, 0 };
    bool loadedScore = false;
    bool loadedDirection = false;
    bool loadedState = false;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream parser(line);
        std::string key;
        parser >> key;
        if (key == "state") {
            std::string value;
            parser >> value;
            state = StringToGameState(value);
            loadedState = true;
        } else if (key == "score") {
            parser >> score;
            loadedScore = true;
        } else if (key == "direction") {
            std::string value;
            parser >> value;
            direction = StringToDirection(value);
            loadedDirection = true;
        } else if (key == "food") {
            parser >> foodPosition.x >> foodPosition.y;
        } else if (key == "snake") {
            std::string segment;
            while (parser >> segment) {
                size_t comma = segment.find(',');
                if (comma != std::string::npos) {
                    Point part;
                    part.x = std::stoi(segment.substr(0, comma));
                    part.y = std::stoi(segment.substr(comma + 1));
                    loadedBody.push_back(part);
                }
            }
        }
    }

    if (!loadedScore || !loadedDirection || !loadedState || loadedBody.empty()) {
        return false;
    }

    snake.Reset(loadedBody.front().x, loadedBody.front().y);
    snake.SetBody(loadedBody);
    snake.SetDirection(direction);
    score = score;
    foodPosition.x = std::max(0, std::min(foodPosition.x, expectedWidth - 1));
    foodPosition.y = std::max(0, std::min(foodPosition.y, expectedHeight - 1));
    food.SetPosition(foodPosition);

    return true;
}
