//panelControl.cpp

#include "button.h"
#include "gameState.h"
#include "panelControl.h"
#include "panel.h"
#include "spriteLibrary.h"
#include <iostream>

static void SetDigits5(ValueBox* d1, ValueBox* d2, ValueBox* d3, ValueBox* d4, ValueBox* d5, int number){
	if(number < 0) number = 0;			//Inga negativa tal
	if(number > 99999) number = 99999;
	d1->value = (number / 10000) % 10;
	d2->value = (number / 1000) % 10;
	d3->value = (number / 100) % 10;
	d4->value = (number / 10) % 10;
	d5->value = (number / 1) % 10;
}

void UpdatePanelButtons(GameData *data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow){
	if(data->mainPanel == nullptr) return;
	if(data->timeToGoToTheShop) return;   // inga klick medan butiken är öppen

  MainPanel* m = data->mainPanel;
  Drawer* d = &m->drawer;
  TokenBox* t = &m->tokenBox;

  Button* panelButtons[] = {
      &t->place_bet,
      &d->item_1,
      &d->item_2,
      &d->item_3,
      &d->item_4,
      &d->item_5,
      &d->item_6,
      &m->drawer_button
  };

  for(Button* btn : panelButtons) {
      UpdateButton(btn, data, mx, my, mouseDown,
                    mousePressedNow, mouseReleasedNow);
  }
}



// Fyller trinketBox med ikoner för de perks spelaren har. Bara fyra platser finns.
static void UpdateTrinketBox(GameData* data){
  struct PerkIcon{ bool active; SPRITE_ID sprite; };
  PerkIcon perks[] = {
    { data->perkLucky7ActiveForPlayer,      SPRITE_ID::Perk_Lucky7      },
    { data->perkLadyBugActiveForPlayer,     SPRITE_ID::Perk_LadyBug     },
    { data->perkHorseShoeActiveForPlayer,   SPRITE_ID::Perk_HorseShoe   },
    { data->perkTheCrownActiveForPlayer,    SPRITE_ID::Perk_Crown       },
    { data->perkCrystalBallActiveForPlayer, SPRITE_ID::Perk_CrystalBall },
    { data->perkLuckyCoinActiveForPlayer,   SPRITE_ID::Perk_LuckyCoin   },
    { data->perkLuckyStarActiveForPlayer,   SPRITE_ID::Perk_LuckyStar   },
    { data->perkRabbitsFootActiveForPlayer, SPRITE_ID::Perk_RabbitsFoot },
    { data->testPerk9ActiveForPlayer,       SPRITE_ID::TestPerk9        },
    { data->testPerk10ActiveForPlayer,      SPRITE_ID::TestPerk10       },
    { data->testPerk11ActiveForPlayer,      SPRITE_ID::TestPerk11       },
    { data->testPerk12ActiveForPlayer,      SPRITE_ID::TestPerk12       },
  };

  TrinketBox* tb = &data->mainPanel->trinketBox;
  Sprite** slots[4] = { &tb->trinket_1, &tb->trinket_2, &tb->trinket_3, &tb->trinket_4 };

  int slot = 0;
  int perkCount = sizeof(perks) / sizeof(perks[0]);
  for(int i = 0; i < perkCount && slot < 4; i++){
    if(perks[i].active){
      *slots[slot] = GetSprite(perks[i].sprite, data->spriteBuffer);
      slot++;
    }
  }
  //for(; slot < 4; slot++){
   // *slots[slot] = nullptr;      // tom plats
  //}
}

void UpdatePanelValues(GameData *data){
	if(data->mainPanel == nullptr) return;

	TokenBox* t = &data->mainPanel->tokenBox;
	Counter*  c = &data->mainPanel->counter;

	t->tokens_total.value = data->scripAmount;          // spelarens scrip
	t->bet_value.value    = data->scripAmountBetted;    // insatsen från slidern

	ValueBox* counterBoxes[] = { &c->counter_int_1, &c->counter_int_2, &c->counter_int_3, &c->counter_int_4, &c->counter_int_5 };
	SetValueBoxDigits(data->quotaOfTokensRequiredToWin, counterBoxes, 5);   // räknaren visar kvoten

	UpdateTrinketBox(data);
}