//valuebox.cpp

#include "common.h"
#include "gameState.h"
#include "valuebox.h"
#include "rendering.h"
#include <cstdlib>
#include <cstdio>


void ValueBox_INIT(ValueBox* valuebox){
    valuebox->value = 6; // for playtesting
}

void ValueBox_Display(ValueBox* valuebox, SDL_Renderer* renderer, FontAtlas* font, Camera* camera){
    char string[64];
    snprintf(string, sizeof(string), "%d", valuebox->value);   // %d = decimalt heltal
    RenderText(font, string, renderer, camera, valuebox->box.x, valuebox->box.y, Alignment::Left);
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