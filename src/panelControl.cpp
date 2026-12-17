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


void UpdatePanelButtons(GameData* data, float mx, float my,
                        bool mouseDown, bool mousePressedNow, bool mouseReleasedNow)
{
    if(data->mainPanel == nullptr) return;
    if(data->timeToGoToTheShop) return;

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


void UpdatePanelValues(GameData* data)
{
    if(data->mainPanel == nullptr) return;

    MainPanel* m = data->mainPanel;

    // Total tokens
    m->tokenBox.tokens_total.value = data->luckyTokenAmount;

    // Quota required to win
    ValueBox* counterBoxes[] = {
        &m->counter.counter_int_1,
        &m->counter.counter_int_2,
        &m->counter.counter_int_3,
        &m->counter.counter_int_4,
        &m->counter.counter_int_5
    };

    SetValueBoxDigits(data->quotaOfTokensRequiredToWin, counterBoxes, 5);
}