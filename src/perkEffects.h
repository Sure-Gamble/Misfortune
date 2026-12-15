//perkEffects.h

#pragma once
#include "card.h"

struct GameData;

// Grundreglerna har redan delat ut vinsten. winnings = det scrip spelaren fick, nextCard = kortet som drogs.
void PerksOnCorrectGuess(GameData* data, int winnings, const Card& nextCard);
void PerksOnIncorrectGuess(GameData* data);