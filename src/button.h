#pragma once
#include "SDL3/SDL_rect.h"
#include "fontLibrary.h"
#include "rendering.h"

struct Sprite;
struct GameData;

enum class ButtonType {
  NONE,
  START_GAME,
  /*
  HIGHER,
  LOWER,*/
  TOKEN_MORE,
  TOKEN_LESS,
  SCRIP_MORE,
  SCRIP_LESS,
  
  ITEM_1,
  ITEM_2,
  ITEM_3,
  ITEM_4,
  ITEM_5,
  ITEM_6,
  DRAWER_BUTTON,
  /*
  BET_50,
  BET_75,
  BET_100,
  COIN_SLOT,
  CONVERT,
*/
  CONFIRM_BET,
  RESET,
  QUIT
};

enum class ButtonState {
  NEUTRAL, 
  HOVER, 
  PRESSED
};

struct Button {
  ButtonType type;
  SDL_FRect rect;
  Sprite* sprite;
  bool is_active;
  bool is_dynamic;
  FontAtlas* font;
  const char* text;
  ButtonState state = ButtonState::NEUTRAL;
  bool armed = false;  //true om tryckt
};


void PressButton(Button* button, GameData* data);
int GetActiveButtonCount(Button* buttons, int count);
bool IsHoveredOver(Button* button, float x, float y);

void UpdateButton(Button* b, GameData* data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow);

void SetupButton(Button* button,
                 ButtonType type,
                 Sprite* spriteBuffer,
                 SDL_FRect rect,
                 Alignment mode,
                 FontAtlas* font = nullptr,
                 const char* text = nullptr);  
