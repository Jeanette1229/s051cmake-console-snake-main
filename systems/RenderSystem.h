#pragma once
#include <string>
#include <vector>
#include <windows.h>
#include "gameplay/Snake.h"
#include "gameplay/Food.h"
#include "core/StateMachine.h"

class Renderer {
public:
    Renderer();
    ~Renderer();
    bool Initialize(int width, int height);
    void Render(const Snake& snake, const Food& food, int score, GameState state, const std::string& statusMessage);
    void Shutdown();

private:
    HANDLE buffers_[2];
    HANDLE originalHandle_;
    int activeIndex_;
    int width_;
    int height_;
    int renderWidth_;
    int renderHeight_;
    int infoWidth_;
    std::vector<CHAR_INFO> screenBuffer_;

    void ClearBuffer();
    void DrawBorder();
    void DrawSnake(const Snake& snake);
    void DrawFood(const Food& food);
    void DrawInfo(int score, GameState state, const std::string& statusMessage);
    void SetCell(int x, int y, wchar_t ch, WORD attr);
    void DrawText(int x, int y, const std::wstring& text, WORD attr);
    void SwapBuffers();
};
