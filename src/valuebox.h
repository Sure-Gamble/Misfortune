//valuebox.h

#pragma once 
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_surface.h"
#include "SDL_TTF/SDL_ttf.h"
#include "camera.h"
#include "fontLibrary.h"
#include <string>

enum class ValueBoxContent {
    INTEGER,
    TEXT,
};

struct ValueBox{
    SDL_FRect box;
    ValueBoxContent content = ValueBoxContent::INTEGER;

    int value = 0;
    std::string text;
    
};


void ValueBox_INIT(ValueBox* valuebox);
void ValueBox_Display(ValueBox* valuebox, SDL_Renderer* renderer, FontAtlas* font, SDL_Color color, Camera* camera);
void ValueBox_Destroy(ValueBox* valuebox);
void SetValueBoxDigits(int value, ValueBox** boxes, int boxCount);