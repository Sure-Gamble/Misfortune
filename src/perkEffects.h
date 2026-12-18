//perkEffects.h

#pragma once
#include "card.h"

struct GameData;

// Grundreglerna har redan delat ut vinsten. winnings = det scrip spelaren fick, nextCard = kortet som drogs.
void PerksOnCorrectGuess(GameData* data, int winnings, const Card& card);
void PerksOnIncorrectGuess(GameData* data);
void PerksOnCardPlayed(GameData* data, const Card& card);   // körs när spelaren spelat ett kort
int PlayerRankBonus(GameData* data);   // hur många steg spelarens kort höjs i ett trick
int PerksOnHandWon(GameData* data, int winnings);