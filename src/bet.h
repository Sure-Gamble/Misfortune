//bet.h

#pragma once
#pragma pack(push, 8)
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"

struct GameData;

struct BetSlider{
    SDL_FRect rect;      // spårets yta, i spelkoordinater
    float     fraction;  // 0.0 = ingen insats, 1.0 = all-in
    bool      dragging;
};

#pragma pack(pop)

void InitBetSlider(GameData* data, SDL_FRect rect);
void UpdateBetSlider(GameData* data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow);
void DrawBetSlider(GameData* data, SDL_Renderer* renderer);