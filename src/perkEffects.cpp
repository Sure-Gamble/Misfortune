//perkEffects.cpp

#include "perkEffects.h"
#include "gameState.h"
#include <cmath>

void PerksOnCardPlayed(GameData* data, const Card& card){
    if(data->perkLucky7ActiveForPlayer && card.rank == 7){   // Lucky7: 100 scrip när du spelar en 7:a
        data->scripAmount += 100;
    }
}

void PerksOnCorrectGuess(GameData* data, int winnings, const Card& card){
    if(data->perkTheCrownActiveForPlayer){                       // 15 % extra scrip på vinsten
        data->scripAmount += (int)round(winnings * 0.15f);
    }
    if(data->perkCrystalBallActiveForPlayer && card.rank == 13){ // en kung ger en extra token
        data->luckyTokenAmount++;
    }
    if(data->perkLadyBugActiveForPlayer && (card.suit == 2 || card.suit == 3)){   // röda kort: 25 extra scrip
        data->scripAmount += 25;
    }
    if(data->perkRabbitsFootActiveForPlayer && (card.suit == 1 || card.suit == 4)){   // svarta kort (klöver, spader): 25 extra scrip
        data->scripAmount += 25;
    }

}

void PerksOnIncorrectGuess(GameData* data){
    if(data->perkTheCrownActiveForPlayer)   data->luckyTokenAmount--;
    if(data->perkCrystalBallActiveForPlayer) data->luckyTokenAmount--;
    if(data->luckyTokenAmount < 0) data->luckyTokenAmount = 0;    // aldrig negativa tokens
}