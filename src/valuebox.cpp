//valuebox.cpp

#include "common.h"
#include "gameState.h"
#include "valuebox.h"
#include "rendering.h"
#include <cstdlib>
#include <cstdio>
#include <SDL3/SDL.h>

void ValueBox_INIT(ValueBox* valuebox){
    valuebox->value = 6; // for playtesting
}

void ValueBox_Display(ValueBox* valuebox, SDL_Renderer* renderer, FontAtlas* font, SDL_Color color, Camera* camera){
    // edited to accept color for font
    char string[64];
    const char* display_text = nullptr;
    switch(valuebox->content){
        case ValueBoxContent::INTEGER:
            snprintf(string, sizeof(string), "%d", valuebox->value);   // %d = decimalt heltal
            display_text = string;
            break;
        case ValueBox_Display::TEXT:
            display_text = valuebox->text.c_str() != nullptr ? valuebox->text.c_str() : "";
            break;
    }
    
    SDL_SetTextureColorMod(font->atlasTexture, color.r, color.g, color.b);
    SDL_SetTextureAlphaMod(font->atlasTexture, color.a);

    RenderText(font, string, renderer, camera, valuebox->box.x, valuebox->box.y, Alignment::Left);

    SDL_SetTextureColorMod(font->atlasTexture, 255, 255, 255);
    SDL_SetTextureAlphaMod(font->atlasTexture, 255);
}

void ValueBox_Destroy(ValueBox* valuebox){

}

void SetValueBoxDigits(int value, ValueBox** boxes, int boxCount){
    for (int i = boxCount - 1; i >= 0; i--)
    {
        boxes[i]->value = value % 10;
        value /= 10;
    }
}