#include "systems/RenderSystem.h"
#include <cstring>

Renderer::Renderer()
    : originalHandle_(GetStdHandle(STD_OUTPUT_HANDLE)),
      activeIndex_(0),
      width_(0),
      height_(0),
      renderWidth_(0),
      renderHeight_(0),
      infoWidth_(30) {
    buffers_[0] = INVALID_HANDLE_VALUE;
    buffers_[1] = INVALID_HANDLE_VALUE;
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize(int width, int height) {
    width_ = width;
    height_ = height;
    renderWidth_ = width_ + 2 + infoWidth_;
    renderHeight_ = height_ + 4;
    screenBuffer_.assign(renderWidth_ * renderHeight_, CHAR_INFO());

    for (int index = 0; index < 2; ++index) {
        buffers_[index] = CreateConsoleScreenBuffer(
            GENERIC_READ | GENERIC_WRITE,
            0,
            nullptr,
            CONSOLE_TEXTMODE_BUFFER,
            nullptr);
        if (buffers_[index] == INVALID_HANDLE_VALUE) {
            return false;
        }

        COORD screenSize = { static_cast<SHORT>(renderWidth_), static_cast<SHORT>(renderHeight_) };
        if (!SetConsoleScreenBufferSize(buffers_[index], screenSize)) {
            return false;
        }

        SMALL_RECT windowRect = { 0, 0, static_cast<SHORT>(renderWidth_ - 1), static_cast<SHORT>(renderHeight_ - 1) };
        if (!SetConsoleWindowInfo(buffers_[index], TRUE, &windowRect)) {
            return false;
        }

        CONSOLE_CURSOR_INFO cursorInfo = { 1, FALSE };
        SetConsoleCursorInfo(buffers_[index], &cursorInfo);
    }

    SetConsoleActiveScreenBuffer(buffers_[activeIndex_]);
    return true;
}

void Renderer::Shutdown() {
    if (buffers_[0] != INVALID_HANDLE_VALUE) {
        SetConsoleActiveScreenBuffer(originalHandle_);
    }

    for (int index = 0; index < 2; ++index) {
        if (buffers_[index] != INVALID_HANDLE_VALUE) {
            CloseHandle(buffers_[index]);
            buffers_[index] = INVALID_HANDLE_VALUE;
        }
    }
}

void Renderer::ClearBuffer() {
    for (auto& cell : screenBuffer_) {
        cell.Char.UnicodeChar = L' ';
        cell.Attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    }
}

void Renderer::SetCell(int x, int y, wchar_t ch, WORD attr) {
    if (x < 0 || x >= renderWidth_ || y < 0 || y >= renderHeight_) {
        return;
    }

    CHAR_INFO& cell = screenBuffer_[y * renderWidth_ + x];
    cell.Char.UnicodeChar = ch;
    cell.Attributes = attr;
}

void Renderer::DrawText(int x, int y, const std::wstring& text, WORD attr) {
    for (size_t index = 0; index < text.size(); ++index) {
        SetCell(x + static_cast<int>(index), y, text[index], attr);
    }
}

void Renderer::DrawBorder() {
    WORD borderAttr = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    for (int x = 0; x < width_ + 2; ++x) {
        SetCell(x, 0, L'█', borderAttr);
        SetCell(x, height_ + 1, L'█', borderAttr);
    }

    for (int y = 1; y <= height_; ++y) {
        SetCell(0, y, L'█', borderAttr);
        SetCell(width_ + 1, y, L'█', borderAttr);
    }
}

void Renderer::DrawSnake(const Snake& snake) {
    const auto& body = snake.Body();
    if (body.empty()) {
        return;
    }

    SetCell(body.front().x + 1, body.front().y + 1, L'@', FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    for (size_t index = 1; index < body.size(); ++index) {
        SetCell(body[index].x + 1, body[index].y + 1, L'o', FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    }
}

void Renderer::DrawFood(const Food& food) {
    const Point& position = food.Position();
    SetCell(position.x + 1, position.y + 1, L'*', FOREGROUND_RED | FOREGROUND_INTENSITY);
}

void Renderer::DrawInfo(int score, GameState state, const std::string& statusMessage) {
    std::wstring title = L"Snake Game";
    DrawText(width_ + 4, 1, title, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    DrawText(width_ + 4, 3, L"Controls:", FOREGROUND_RED | FOREGROUND_INTENSITY);
    DrawText(width_ + 4, 4, L"Arrows / WASD - move", FOREGROUND_RED | FOREGROUND_INTENSITY);
    DrawText(width_ + 4, 5, L"Space - pause / resume", FOREGROUND_RED | FOREGROUND_INTENSITY);
    DrawText(width_ + 4, 6, L"S - save", FOREGROUND_RED | FOREGROUND_INTENSITY);
    DrawText(width_ + 4, 7, L"L - load", FOREGROUND_RED | FOREGROUND_INTENSITY);
    DrawText(width_ + 4, 8, L"N - new game", FOREGROUND_RED | FOREGROUND_INTENSITY);
    DrawText(width_ + 4, 9, L"X - quit", FOREGROUND_RED | FOREGROUND_INTENSITY);

    std::wstring scoreText = L"Score: " + std::to_wstring(score);
    DrawText(width_ + 4, 11, scoreText, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    std::wstring stateText = L"State: ";
    switch (state) {
    case GameState::Menu:
        stateText += L"Menu";
        break;
    case GameState::Running:
        stateText += L"Running";
        break;
    case GameState::Paused:
        stateText += L"Paused";
        break;
    case GameState::GameOver:
        stateText += L"GameOver";
        break;
    case GameState::Exit:
        stateText += L"Exit";
        break;
    }
    DrawText(width_ + 4, 12, stateText, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    DrawText(width_ + 4, 14, L"Message:", FOREGROUND_RED | FOREGROUND_INTENSITY);
    std::wstring messageText(statusMessage.begin(), statusMessage.end());
    DrawText(width_ + 4, 15, messageText, FOREGROUND_RED | FOREGROUND_INTENSITY);
}

void Renderer::SwapBuffers() {
    int nextIndex = 1 - activeIndex_;
    COORD bufferSize = { static_cast<SHORT>(renderWidth_), static_cast<SHORT>(renderHeight_) };
    SMALL_RECT writeRegion = { 0, 0, static_cast<SHORT>(renderWidth_ - 1), static_cast<SHORT>(renderHeight_ - 1) };

    WriteConsoleOutputW(buffers_[nextIndex], screenBuffer_.data(), bufferSize, { 0, 0 }, &writeRegion);
    SetConsoleActiveScreenBuffer(buffers_[nextIndex]);
    activeIndex_ = nextIndex;
}

void Renderer::Render(const Snake& snake, const Food& food, int score, GameState state, const std::string& statusMessage) {
    ClearBuffer();
    DrawBorder();
    DrawSnake(snake);
    DrawFood(food);
    DrawInfo(score, state, statusMessage);
    SwapBuffers();
}
