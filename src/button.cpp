#include "button.h"
#include "collision.h"
#include "common.h"
#include "gameState.h"
#include "rendering.h"
#include "spriteLibrary.h"
#include <iostream>

bool IsHoveredOver(Button* button, float x, float y){
  if(button == nullptr) return false;
  if(button->is_active == false) return false;
  assert(button->type != ButtonType::NONE);
  
  return CheckCollisionInsideBounds(button->rect, x, y);
}



void SetupButton(Button* button, ButtonType type, Sprite* spriteBuffer, SDL_FRect rect, Alignment mode, FontAtlas* font, const char* text){
  assert(type != ButtonType::NONE);
  button->type = type;
  button->rect = rect;

  //This moves button origo to the center of the button
  if(mode == Alignment::Centered){
    button->rect.x -= button->rect.w / 2;
    button->rect.y -= button->rect.h / 2;
  }
  button->is_active = true;

  //resets buttons
  button->state = ButtonState::NEUTRAL;
  button->armed = false;

//What graphics should be used?
  switch(button->type){
  case ButtonType::START_GAME:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::HIGHER:
    button->sprite = GetSprite(SPRITE_ID::button_higher_OFFHOVERON, spriteBuffer);
    break;
  case ButtonType::LOWER:
    button->sprite = GetSprite(SPRITE_ID::button_lower_OFFHOVERON, spriteBuffer);
    break;
  case ButtonType::TOKEN_MORE:
    button->sprite = GetSprite(SPRITE_ID::arrow_up, spriteBuffer);
    break;
  case ButtonType::TOKEN_LESS:
    button->sprite = GetSprite(SPRITE_ID::arrow_down, spriteBuffer);
    break;
  case ButtonType::SCRIP_MORE:
    button->sprite = GetSprite(SPRITE_ID::arrow_up, spriteBuffer);
    break;
  case ButtonType::SCRIP_LESS:
    button->sprite = GetSprite(SPRITE_ID::arrow_down, spriteBuffer);
    break;
  case ButtonType::QUOTA_1:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::QUOTA_2:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::QUOTA_3:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::QUOTA_4:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::QUOTA_5:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::QUOTA_6:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  case ButtonType::BET_25:
    button->sprite = GetSprite(SPRITE_ID::bet_25, spriteBuffer);
    break;
  case ButtonType::BET_50:
    button->sprite = GetSprite(SPRITE_ID::bet_50, spriteBuffer);
    break;
  case ButtonType::BET_75:
    button->sprite = GetSprite(SPRITE_ID::bet_75, spriteBuffer);
    break;
  case ButtonType::BET_100:
    button->sprite = GetSprite(SPRITE_ID::bet_100, spriteBuffer);
    break;
  case ButtonType::RESET:
    button->sprite = GetSprite(SPRITE_ID::scrip_reset, spriteBuffer);
    break;
  case ButtonType::CONVERT:
    button->sprite = GetSprite(SPRITE_ID::convert, spriteBuffer);
    break;
  case ButtonType::COIN_SLOT:
    button->sprite = GetSprite(SPRITE_ID::coin_slot, spriteBuffer);
    break;
  case ButtonType::CONFIRM_BET:
    button->sprite = GetSprite(SPRITE_ID::scrip_bet, spriteBuffer);
    break;
  case ButtonType::QUIT:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
  default:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
  break;
  }
  bool hasText = !IsStringEmpty(text);

  if(font == nullptr){
    assert(!hasText);
  }
  if(hasText){
    assert(font != nullptr);
  }

  button->font = font;
  button->text = text;
}

void PressButton(Button *button, GameData *data){
  if(button == nullptr){
    return;
  }
  assert(button->is_active);

  switch(button->type){
  case ButtonType::NONE:
    assert(false);
    break;
  case ButtonType::START_GAME:
    break;
  case ButtonType::HIGHER:
    data->pendingGuess = 1;   // spelaren gissar högre
    break;
  case ButtonType::LOWER:
    data->pendingGuess = 2;   // spelaren gissar högre
    break;
  case ButtonType::TOKEN_MORE:
    break;
  case ButtonType::TOKEN_LESS:
    break;
  case ButtonType::SCRIP_MORE:
    break;
  case ButtonType::SCRIP_LESS:
    break;
  case ButtonType::QUOTA_1:
    break;
  case ButtonType::QUOTA_2:
    break;
  case ButtonType::QUOTA_3:
    break;
  case ButtonType::QUOTA_4:
    break;
  case ButtonType::QUOTA_5:
    break;
  case ButtonType::QUOTA_6:
    break;
  case ButtonType::BET_25:
    break;
  case ButtonType::BET_50:
    break;
  case ButtonType::BET_75:
    break;
  case ButtonType::BET_100:
    break;   
  case ButtonType::RESET:
    break;
  case ButtonType::CONFIRM_BET:
    break;
  case ButtonType::CONVERT:
    break;
  case ButtonType::COIN_SLOT:
    break;
  case ButtonType::QUIT:
    data->running = false;
    break;
  }
}

int GetActiveButtonCount(Button *buttons, int count){
  if(count == 0){
    return 0;
  }
  int amount = 0;
  for (int i = 0; i < count; i++) {
    if(buttons[i].is_active){
      amount++;
    }    
  }
  return amount;
}

void UpdateButton(Button* b, GameData* data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow){
  if(b == nullptr || !b->is_active) return;

  bool hovered = IsHoveredOver(b, mx, my);

//Mouse press aborted.
  if(!hovered){
    b->state = ButtonState::NEUTRAL;
    b->armed = false;
    return;
  }

  if(mousePressedNow) b->armed = true;
  if(mousePressedNow) std::cout << "1: nedtryckt over knapp, typ " << (int)b->type << "\n"; //TEST
  b->state = (mouseDown && b->armed)  ? ButtonState::PRESSED : ButtonState::HOVER; //Pressed only if pressed on button, else hoover

//pressed only if mouse released over button
if(mouseReleasedNow && b->armed){
  PressButton(b, data);
  b->armed = false;
  }
}