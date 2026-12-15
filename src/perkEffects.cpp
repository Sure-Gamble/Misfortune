//perkEffects.cpp

#include "perkEffects.h"
#include "gameState.h"
#include <cmath>

void PerksOnCorrectGuess(GameData* data, int winnings, const Card& nextCard){
    if(data->perkDaredevilActiveForPlayer){                       // 15 % extra scrip på vinsten
        data->scripAmount += (int)round(winnings * 0.15f);
    }
    if(data->perkPadishahActiveForPlayer && nextCard.rank == 13){ // en kung ger en extra token
        data->luckyTokenAmount++;
    }
    if(data->perkHeartattackActiveForPlayer && nextCard.suit == 3){ // hjärter ger tre extra tokens
        data->luckyTokenAmount += 3;
    }
}

void PerksOnIncorrectGuess(GameData* data){
    if(data->perkDaredevilActiveForPlayer)   data->luckyTokenAmount--;
    if(data->perkHeartattackActiveForPlayer) data->luckyTokenAmount--;
    if(data->luckyTokenAmount < 0) data->luckyTokenAmount = 0;    // aldrig negativa tokens
}