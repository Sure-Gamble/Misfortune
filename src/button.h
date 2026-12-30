#pragma once
#pragma pack(push, 8)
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
  
  TICKET_1,
  TICKET_2,
  TICKET_3,
  DRAWER_BUTTON,
  /*
  BET_50,
  BET_75,
  BET_100,
  COIN_SLOT,
  CONVERT,
*/
  NEXT_ROUND,
  REROLL,
  CONFIRM_BET,
  BUY,
  BUY_1,
  BUY_2,
  BUY_3,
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

#pragma pack(pop)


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
