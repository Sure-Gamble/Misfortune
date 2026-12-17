//panelControl.cpp

#include "panelControl.h"
#include "panel.h"
#include "button.h"
#include"gameState.h"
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

	BetPanel*  b = &data->mainPanel->betPanel;
	SidePanel* s = &data->mainPanel->sidePanel;
	GamePanel* g = &data->mainPanel->gamePanel;

	Button* panelButtons[] = {
		//&b->value_1_button, &b->value_2_button, &b->value_3_button, &b->value_4_button,
		&b->reset_bet_button, &b->bet_scrip_button,
		//&s->lucky_token_up, &s->lucky_token_down, &s->scrip_up, &s->scrip_down, &s->convert,
		&s->pay_off_1, &s->pay_off_2, &s->pay_off_3, &s->pay_off_4, &s->pay_off_5, &s->pay_off_6,   // NYTT
		//&g->higher_button, &g->lower_button                                                           // NYTT
	};
	
  	for(Button* btn : panelButtons){
  		UpdateButton(btn, data, mx, my,mouseDown, mousePressedNow, mouseReleasedNow);
  		//Istället för flera UpdateButton-funktioner

  	}

  }


void UpdatePanelValues(GameData *data){
  if(data->mainPanel == nullptr) return;

  BetPanel* b = &data->mainPanel->betPanel;
  SidePanel* s = &data->mainPanel->sidePanel;

//plånbok och betting
  b->token_value.value = data->luckyTokenAmount;
  b->scrip_value.value = data->scripAmount;
	ValueBox* betBoxes[]   = { &b->bet_int_1, &b->bet_int_2, &b->bet_int_3, &b->bet_int_4, &b->bet_int_5 };
	ValueBox* quotaBoxes[] = { &s->quota_int_1, &s->quota_int_2, &s->quota_int_3, &s->quota_int_4, &s->quota_int_5 };
	SetValueBoxDigits(data->scripAmountBetted, betBoxes, 5);
	SetValueBoxDigits(data->quotaOfTokensRequiredToWin, quotaBoxes, 5);

/*
	int tokens = data->convertSellTokens + data->convertBuyTokens;   // bara en av dem är större än 0
	s->token_convert.value    = tokens;
	s->scrip_convert.value    = tokens * data->converter.scripExchange;
	s->conversion_ratio.value = data->converter.scripExchange;
*/

}