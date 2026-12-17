#pragma once

#define KILOBYTES(n) ((size_t)n * 1024)
#define MEGABYTES(n) (KILOBYTES(n) * 1024)
#define GIGABYTES(n) (MEGABYTES(n) * 1024)

#define loop(i, e) for(int i = 0; i < e; i++)

constexpr size_t GAME_MEMORY_ALLOWANCE = MEGABYTES(14);
constexpr size_t AUDIO_MEMORY_ALLOWANCE = MEGABYTES(5);
constexpr int FPS = 240;
constexpr double FRAME_TIME_MS = 1000.0 / FPS;

const float UNDO_REPEAT_TIME = 0.15;
const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;
const int UPSCALE_FACTOR = 8;
const int SPRITE_SIZE = 8;

inline void Convert1DTo2D(int flatIndex, int width, int* x, int* y){
    *x = flatIndex % width;
    *y = flatIndex / width;
}
inline void Convert1DTo2D(int flatIndex, int width, float* x, float* y){
    *x = (float)(flatIndex % width);
    *y = (float)(flatIndex / width);
}

static const char STOP_CHAR = '\0';
inline bool IsStringEmpty(const char* str){
    return str == nullptr || str[0] == STOP_CHAR;
}
/*
void DebugDrawButtons(Button* const buttons[], int buttonCount, SDL_Renderer* renderer)
{
    if (buttons == nullptr || renderer == nullptr) return;

    for (int i = 0; i < buttonCount; i++)
    {
        Button* button = buttons[i];

        if (button == nullptr || !button->is_active)
            continue;

        SDL_FRect rect = button->rect;

        switch (button->state)
        {
        case ButtonState::NEUTRAL:
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            break;

        case ButtonState::HOVER:
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
            break;

        case ButtonState::PRESSED:
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            break;
        }

        SDL_RenderRect(renderer, &rect);
    }
}
*/