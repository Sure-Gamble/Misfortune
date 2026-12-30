#include "spriteLibrary.h"
#include "SDL3_Image/SDL_image.h"
#include <cassert>

using namespace std;

const char* FALLBACK_PATH = "assets/sprites/fallback.png";

static const SpriteDataEntry all_sprite_data[] = {
  {SPRITE_ID::Fallback, FALLBACK_PATH,8,8},
  {SPRITE_ID::black_1x1, "assets/sprites/black_1x1.png",0,0},
  {SPRITE_ID::Button_Basic, "assets/sprites/basic_button.png",0,0,3,3},
  {SPRITE_ID::Snake, "assets/sprites/snake.png"},
  {SPRITE_ID::Apple, "assets/sprites/apple.png"},
  {SPRITE_ID::Wall, "assets/sprites/wall.png"},
  {SPRITE_ID::Ground, "assets/sprites/ground.png"},
  {SPRITE_ID::Back, "assets/sprites/Card_assets/card_back.png"},
  {SPRITE_ID::Ground2, "assets/sprites/ground.png"},
  {SPRITE_ID::Ground3, "assets/sprites/ground.png"},
  {SPRITE_ID::Ground4, "assets/sprites/ground.png"},
  {SPRITE_ID::Ground5, "assets/sprites/ground.png"},
  {SPRITE_ID::Ground6, "assets/sprites/ground.png"},
  {SPRITE_ID::Ground7, "assets/sprites/ground.png"},
  {SPRITE_ID::Ground8, "assets/sprites/ground.png"},

  {SPRITE_ID::Card, "assets/sprites/card.png"},
  {SPRITE_ID::HigherButton, "assets/sprites/snake.png"},
  {SPRITE_ID::LowerButton, "assets/sprites/wall.png"},

  //{SPRITE_ID::Ace_of_diamonds, "assets/sprites/cards/Ace_of_diamonds.png"},

  {SPRITE_ID::Ace_of_club, "assets/sprites/cards/ace_of_club.png"},
  {SPRITE_ID::Ace_of_diamond, "assets/sprites/cards/ace_of_diamond.png"},
  {SPRITE_ID::Ace_of_heart, "assets/sprites/cards/ace_of_heart.png"},
  {SPRITE_ID::Ace_of_spade, "assets/sprites/cards/ace_of_spade.png"},

  {SPRITE_ID::Two_of_club, "assets/sprites/cards/2_of_club.png"},
  {SPRITE_ID::Two_of_diamond, "assets/sprites/cards/2_of_diamond.png"},
  {SPRITE_ID::Two_of_heart, "assets/sprites/cards/2_of_heart.png"},
  {SPRITE_ID::Two_of_spade, "assets/sprites/cards/2_of_spade.png"},

  {SPRITE_ID::Three_of_club, "assets/sprites/cards/3_of_club.png"},
  {SPRITE_ID::Three_of_diamond, "assets/sprites/cards/3_of_diamond.png"},
  {SPRITE_ID::Three_of_heart, "assets/sprites/cards/3_of_heart.png"},
  {SPRITE_ID::Three_of_spade, "assets/sprites/cards/3_of_spade.png"},

  {SPRITE_ID::Four_of_club, "assets/sprites/cards/4_of_club.png"},
  {SPRITE_ID::Four_of_diamond, "assets/sprites/cards/4_of_diamond.png"},
  {SPRITE_ID::Four_of_heart, "assets/sprites/cards/4_of_heart.png"},
  {SPRITE_ID::Four_of_spade, "assets/sprites/cards/4_of_spade.png"},

  {SPRITE_ID::Five_of_club, "assets/sprites/cards/5_of_club.png"},
  {SPRITE_ID::Five_of_diamond, "assets/sprites/cards/5_of_diamond.png"},
  {SPRITE_ID::Five_of_heart, "assets/sprites/cards/5_of_heart.png"},
  {SPRITE_ID::Five_of_spade, "assets/sprites/cards/5_of_spade.png"},

  {SPRITE_ID::Six_of_club, "assets/sprites/cards/6_of_club.png"},
  {SPRITE_ID::Six_of_diamond, "assets/sprites/cards/6_of_diamond.png"},
  {SPRITE_ID::Six_of_heart, "assets/sprites/cards/6_of_heart.png"},
  {SPRITE_ID::Six_of_spade, "assets/sprites/cards/6_of_spade.png"},

  {SPRITE_ID::Seven_of_club, "assets/sprites/cards/7_of_club.png"},
  {SPRITE_ID::Seven_of_diamond, "assets/sprites/cards/7_of_diamond.png"},
  {SPRITE_ID::Seven_of_heart, "assets/sprites/cards/7_of_heart.png"},
  {SPRITE_ID::Seven_of_spade, "assets/sprites/cards/7_of_spade.png"},

  {SPRITE_ID::Eight_of_club, "assets/sprites/cards/8_of_club.png"},
  {SPRITE_ID::Eight_of_diamond, "assets/sprites/cards/8_of_diamond.png"},
  {SPRITE_ID::Eight_of_heart, "assets/sprites/cards/8_of_heart.png"},
  {SPRITE_ID::Eight_of_spade, "assets/sprites/cards/8_of_spade.png"},

  {SPRITE_ID::Nine_of_club, "assets/sprites/cards/9_of_club.png"},
  {SPRITE_ID::Nine_of_diamond, "assets/sprites/cards/9_of_diamond.png"},
  {SPRITE_ID::Nine_of_heart, "assets/sprites/cards/9_of_heart.png"},
  {SPRITE_ID::Nine_of_spade, "assets/sprites/cards/9_of_spade.png"},

  {SPRITE_ID::Ten_of_club, "assets/sprites/cards/10_of_club.png"},
  {SPRITE_ID::Ten_of_diamond, "assets/sprites/cards/10_of_diamond.png"},
  {SPRITE_ID::Ten_of_heart, "assets/sprites/cards/10_of_heart.png"},
  {SPRITE_ID::Ten_of_spade, "assets/sprites/cards/10_of_spade.png"},

  {SPRITE_ID::Jack_of_club, "assets/sprites/cards/jack_of_club.png"},
  {SPRITE_ID::Jack_of_diamond, "assets/sprites/cards/jack_of_diamond.png"},
  {SPRITE_ID::Jack_of_heart, "assets/sprites/cards/jack_of_heart.png"},
  {SPRITE_ID::Jack_of_spade, "assets/sprites/cards/jack_of_spade.png"},

  {SPRITE_ID::Queen_of_club, "assets/sprites/cards/queen_of_club.png"},
  {SPRITE_ID::Queen_of_diamond, "assets/sprites/cards/queen_of_diamond.png"},
  {SPRITE_ID::Queen_of_heart, "assets/sprites/cards/queen_of_heart.png"},
  {SPRITE_ID::Queen_of_spade, "assets/sprites/cards/queen_of_spade.png"},

  {SPRITE_ID::King_of_club, "assets/sprites/cards/king_of_club.png"},
  {SPRITE_ID::King_of_diamond, "assets/sprites/cards/king_of_diamond.png"},
  {SPRITE_ID::King_of_heart, "assets/sprites/cards/king_of_heart.png"},
  {SPRITE_ID::King_of_spade, "assets/sprites/cards/king_of_spade.png"},

  //TRINKETS
  {SPRITE_ID::Perk_Crown, "assets/sprites/trinkets/crown.png"},
  {SPRITE_ID::Perk_CrystalBall, "assets/sprites/trinkets/crystal_ball.png"},
  {SPRITE_ID::Perk_HorseShoe, "assets/sprites/trinkets/horseshoe.png"},
  {SPRITE_ID::Perk_LadyBug, "assets/sprites/trinkets/ladybug.png"},
  {SPRITE_ID::Perk_Lucky7, "assets/sprites/trinkets/7.png"},
  {SPRITE_ID::Perk_LuckyCoin, "assets/sprites/trinkets/coin.png"},
  {SPRITE_ID::Perk_LuckyStar, "assets/sprites/trinkets/star.png"},
  {SPRITE_ID::Perk_RabbitsFoot, "assets/sprites/trinkets/rabbits_foot.png"},
  {SPRITE_ID::Perk_Empty, "assets/sprites/trinkets/empty.png"},

  {SPRITE_ID::Placeholder_grey, "assets/sprites/trick_slot_empty.png"},
  {SPRITE_ID::buy, "assets/sprites/buttons/shop_button_buy.png", 0, 0, 3, 1},
  {SPRITE_ID::reroll, "assets/sprites/buttons/button_base_REROLL_merged.png", 0, 0, 3, 1},
  {SPRITE_ID::exit_shop, "assets/sprites/buttons/button_base_EXITSHOP_merged.png", 0, 0, 3, 1},
  //{SPRITE_ID::Higher, "assets/sprites/higher.png"},
  //{SPRITE_ID::Lower, "assets/sprites/lower.png"},
  //{SPRITE_ID::PlayerGuessedWrong, "assets/sprites/wrong.png"},
  //{SPRITE_ID::BothCardsWereEqual, "assets/sprites/equal.png"},
  {SPRITE_ID::layoutTest, "assets/sprites/Background.png"},
  {SPRITE_ID::GameOverScreen, "assets/sprites/gameOverScreen.png"},
  {SPRITE_ID::VictoryScreen, "assets/sprites/victoryScreen.png"},
  {SPRITE_ID::RoundCounter, "assets/sprites/round_counter/text_Round1.png"},
  {SPRITE_ID::MenueScreen, "assets/sprites/menueScreen.png"},
  //SPRITE_ID::button_higher_OFFHOVERON, "assets/sprites/button_higher_OFFHOVERON.png", 0, 0, 3, 1},
  //{SPRITE_ID::button_lower_OFFHOVERON, "assets/sprites/button_lower_OFFHOVERON.png", 0, 0, 3, 1},
  {SPRITE_ID::Result, "assets/sprites/buttons/result.png", 0, 0, 6, 1},
  {SPRITE_ID::arrow_up, "assets/sprites/buttons/buttons_arrow_up.png", 0, 0, 3, 1},
  {SPRITE_ID::arrow_down, "assets/sprites/buttons/buttons_arrow_down.png", 0, 0, 3, 1},
  {SPRITE_ID::drawer_button, "assets/sprites/buttons/drawer_button.png"},
  //{SPRITE_ID::convert, "assets/sprites/buttons/UI_button_converter_offhoveron.png", 0, 0, 3, 1},
  //{SPRITE_ID::quota_meter, "assets/sprites/buttons/button_input_wheel_row.png", 0, 0, 6, 1},
  //{SPRITE_ID::coin_slot, "assets/sprites/buttons/Button_keyhole_shimmer.png", 0, 0, 8, 1},
  {SPRITE_ID::scrip_bet, "assets/sprites/buttons/UI_button_place.png", 0, 0, 3, 1},
  {SPRITE_ID::scrip_reset, "assets/sprites/buttons/Button_bet_scrip_reset.png", 0, 0, 3, 1},
  //{SPRITE_ID::bet_25, "assets/sprites/buttons/Button_scrip_numbers_25.png", 0, 0, 3, 1},
  //{SPRITE_ID::bet_50, "assets/sprites/buttons/Button_scrip_numbers_50.png", 0, 0, 3, 1},
  //{SPRITE_ID::bet_75, "assets/sprites/buttons/Button_scrip_numbers_75.png", 0, 0, 3, 1},
  //{SPRITE_ID::bet_100, "assets/sprites/buttons/Button_scrip_numbers_100.png", 0, 0, 3, 1},
  //{SPRITE_ID::place_bet_text, "assets/sprites/text_animated/Text_Place_your_bet_not_blinking.png"},

  {SPRITE_ID::counter, "assets/sprites/counter.png"},
  {SPRITE_ID::drawer, "assets/sprites/Panels/drawer.jpg"},
  {SPRITE_ID::tokenbox, "assets/sprites/tokenbox.png"},
  {SPRITE_ID::layoutTest, "assets/sprites/bg.jpg"},
  //{SPRITE_ID::buttonTest01, "assets/sprites/buttonTest01.png", 0, 0, 3, 1},  //x, y, squares-x, squares-y
  {SPRITE_ID::Stars, "assets/sprites/starsTest.png", 0, 0, 3, 1},
  {SPRITE_ID::Jackpot, "assets/sprites/Jackpot.png"},

  {SPRITE_ID::ShopScreen, "assets/sprites/shop_background.jpg"},
  {SPRITE_ID::ShopPerk1, "assets/sprites/Perk_1_in_shop.png"},
  {SPRITE_ID::ShopPerk2, "assets/sprites/Perk_2_in_shop.png"},
  {SPRITE_ID::ShopPerk3, "assets/sprites/Perk_3_in_shop.png"},

/*
  {SPRITE_ID::TestPerk9, "assets/sprites/Test_trinket_9.png"},
  {SPRITE_ID::TestPerk10, "assets/sprites/Test_trinket_10.png"},
  {SPRITE_ID::TestPerk11, "assets/sprites/Test_trinket_11.png"},
  {SPRITE_ID::TestPerk12, "assets/sprites/Test_trinket_12.png"},
*/
  {SPRITE_ID::Level_1, "assets/sprites/round_counter/text_Round1.png"},
  {SPRITE_ID::Level_2, "assets/sprites/round_counter/text_Round2.png"},
  {SPRITE_ID::Level_3, "assets/sprites/round_counter/text_Round3.png"},
  {SPRITE_ID::Level_4, "assets/sprites/round_counter/text_Round4.png"},
  {SPRITE_ID::Level_5, "assets/sprites/round_counter/text_Round5.png"},
  {SPRITE_ID::Level_6, "assets/sprites/round_counter/text_Round6.png"},
  {SPRITE_ID::Level_7, "assets/sprites/round_counter/text_Round7.png"},
  {SPRITE_ID::Level_8, "assets/sprites/round_counter/text_Round8.png"},
  {SPRITE_ID::Level_9, "assets/sprites/round_counter/text_Round9.png"},

  {SPRITE_ID::DiscardCard, "assets/sprites/round_counter/text_discard2.png"},
  {SPRITE_ID::PlaceBet,   "assets/sprites/round_counter/text_PlaceABet2.png"},
  {SPRITE_ID::PlayCard, "assets/sprites/round_counter/text_PlayACard2.png"},
  {SPRITE_ID::YouWin, "assets/sprites/round_counter/text_player_win.png"},
  {SPRITE_ID::YouLoose, "assets/sprites/round_counter/text_comp_win.png"},

  {SPRITE_ID::UI_slider, "assets/sprites/buttons/UI_slider_BUTTON.png"},
  
  };

Sprite* GetSprite(SPRITE_ID sprite_id, Sprite* spriteBuffer){
  Sprite* sprite = &spriteBuffer[(int)sprite_id];
  if(sprite == nullptr || sprite->texture == nullptr){
    //assert(sprite_id != SPRITE_ID::Fallback);
    if(sprite_id == SPRITE_ID::Fallback){
      return nullptr; // fallback itself failed
    }
    return GetSprite(SPRITE_ID::Fallback, spriteBuffer);
  }
  return &spriteBuffer[(int)sprite_id];
}

namespace AssetManagement{
  void LoadAllSprites(Sprite* spriteBuffer, SDL_Renderer *renderer){
    for (SpriteDataEntry entry : all_sprite_data) {
      LoadSprite(spriteBuffer, entry, renderer);
    }
  }

  void LoadSprite(Sprite* spriteBuffer, SpriteDataEntry entry, SDL_Renderer* renderer){
    SDL_Surface* surface = IMG_Load(entry.path);

    if (surface == nullptr) {
      SDL_Log("Failed to load %s: %s",
              entry.path, SDL_GetError());
      surface = IMG_Load(FALLBACK_PATH);
    }

    if(surface == nullptr){
      surface = IMG_Load(FALLBACK_PATH);
    }
    assert(surface != nullptr);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    if (texture == nullptr) {
      SDL_Log("Failed to create texture for %s: %s", entry.path, SDL_GetError());
      SDL_DestroySurface(surface);
      return;
    }

    Sprite* sprite = &spriteBuffer[(int)entry.id];
    sprite->texture = texture;
    sprite->height = texture->h;
    sprite->width = texture->w;
    if(entry.pivot_x == NOT_SET || entry.pivot_y == NOT_SET){
      sprite->pivot_x = sprite->width / 2;
      sprite->pivot_y = sprite->height / 2;
    }
    else{
      sprite->pivot_x = entry.pivot_x;
      sprite->pivot_y = entry.pivot_y;
    }

    sprite->sprite_count_x = entry.tileset_cell_count_x;
    sprite->sprite_count_y = entry.tileset_cell_count_y;
    sprite->framerate = entry.framerate;
    
    SDL_DestroySurface(surface);
  }
}
