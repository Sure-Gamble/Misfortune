#include "button.h"
#include "collision.h"
#include "common.h"
#include "gameState.h"
#include "rendering.h"
#include "spriteLibrary.h"
#include "convertControl.h"
#include "shop.h"
#include "panel.h"

struct GameData;
void OpenDrawer(GameData* data);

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
  button->is_dynamic = false;

//What graphics should be used?
  switch(button->type){
  case ButtonType::START_GAME:
    button->sprite = GetSprite(SPRITE_ID::Button_Basic, spriteBuffer);
    break;
    /*
  case ButtonType::HIGHER:
    button->sprite = GetSprite(SPRITE_ID::button_higher_OFFHOVERON, spriteBuffer);
    break;
  case ButtonType::LOWER:
    button->sprite = GetSprite(SPRITE_ID::button_lower_OFFHOVERON, spriteBuffer);
    break;*/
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
  case ButtonType::TICKET_1:
    button->sprite = GetSprite(SPRITE_ID::Placeholder_grey, spriteBuffer);
    break;
  case ButtonType::TICKET_2:
    button->sprite = GetSprite(SPRITE_ID::Placeholder_grey, spriteBuffer);
    break;
  case ButtonType::TICKET_3:
    button->sprite = GetSprite(SPRITE_ID::Placeholder_grey, spriteBuffer);
    break;
  case ButtonType::DRAWER_BUTTON:
    button->sprite = GetSprite(SPRITE_ID::drawer_button, spriteBuffer);
    break;
    /*
  case ButtonType::BET_50:
    button->sprite = GetSprite(SPRITE_ID::bet_50, spriteBuffer);
    break;
  case ButtonType::BET_75:
    button->sprite = GetSprite(SPRITE_ID::bet_75, spriteBuffer);
    break;
  case ButtonType::BET_100:
    button->sprite = GetSprite(SPRITE_ID::bet_100, spriteBuffer);
    break;*/
  case ButtonType::REROLL:
    button->sprite = GetSprite(SPRITE_ID::reroll, spriteBuffer);
    break;
  case ButtonType::EXIT_SHOP:
    button->sprite = GetSprite(SPRITE_ID::exit_shop, spriteBuffer);
    break;
  case ButtonType::RESET:
    button->sprite = GetSprite(SPRITE_ID::scrip_reset, spriteBuffer);
    break;
  case ButtonType::BUY:
    button->sprite = GetSprite(SPRITE_ID::arrow_up, spriteBuffer);
    break;
  case ButtonType::BUY_1:
    button->sprite = GetSprite(SPRITE_ID::buy, spriteBuffer);
    break;
  case ButtonType::BUY_2:
    button->sprite = GetSprite(SPRITE_ID::buy, spriteBuffer);
    break;
  case ButtonType::BUY_3:
    button->sprite = GetSprite(SPRITE_ID::buy, spriteBuffer);
    break;
    /*
  case ButtonType::CONVERT:
    button->sprite = GetSprite(SPRITE_ID::convert, spriteBuffer);
    break;
  case ButtonType::COIN_SLOT:
    button->sprite = GetSprite(SPRITE_ID::coin_slot, spriteBuffer);
    break;*/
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

static void SetBet(GameData* data, int amount){
  if(amount > data->scripAmount) amount = data->scripAmount;    //du kan inte betta mer än du har
  data->scripAmountBetted = amount;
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
    /*
  case ButtonType::HIGHER:
    data->pendingGuess = 1;   // spelaren gissar högre
    break;
  case ButtonType::LOWER:
    data->pendingGuess = 2;   // spelaren gissar lägre
    break;*/
  case ButtonType::TOKEN_MORE:
    AdjustSellTokens(data, +1);
    break;
  case ButtonType::TOKEN_LESS:
    AdjustSellTokens(data, -1);
    break;
  case ButtonType::SCRIP_MORE:
    AdjustBuyTokens(data, +1);
    break;
  case ButtonType::SCRIP_LESS:
    AdjustBuyTokens(data, -1);
    break;
  case ButtonType::TICKET_1:
    break;
  case ButtonType::TICKET_2:
    break;
  case ButtonType::TICKET_3:
    break;

  case ButtonType::DRAWER_BUTTON:
    OpenDrawer(data);
    break;
  
/*
  case ButtonType::BET_50:
    
  case ButtonType::BET_75:
    
  case ButtonType::BET_100:
    SetBet(data, 100);
    break;  */ 
  case ButtonType::REROLL:
    ShufflePerksAvailableInShop(data);
    break;
case ButtonType::EXIT_SHOP:
    data->shopPanel->is_active = false;
    data->timeToGoToTheShop = false;
    data->shopIndex = 0;
    break;
  case ButtonType::BUY:
    break;
  case ButtonType::BUY_1:
    BuyPerk(data, 0);
    break;
  case ButtonType::BUY_2:
    BuyPerk(data, 1);
    break;
  case ButtonType::BUY_3:
    BuyPerk(data, 2);
    break;
  case ButtonType::RESET:
   
  case ButtonType::CONFIRM_BET:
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

  bool hovered = IsHoveredOver(b, mx, my);  //Är musen över?

//Mouse press aborted.
  if(!hovered){
    b->state = ButtonState::NEUTRAL;
    b->armed = false;
    return;
  }

  if(mousePressedNow) b->armed = true;    //knapp tryckt
  
  b->state = (mouseDown && b->armed)  ? ButtonState::PRESSED  // bild 2 om du håller ner
                                      : ButtonState::HOVER;   // bild 1 om du bara är över


if(mouseReleasedNow && b->armed){   //pressed only if mouse released over button

  PressButton(b, data);
  b->armed = false;
  }
}