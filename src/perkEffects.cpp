//perkEffects.cpp

#include "perkEffects.h"
#include "gameState.h"
#include <cmath>
#include <random>

void PerksOnCardPlayed(GameData* data, const Card& card){
    if(data->perkLucky7ActiveForPlayer && card.rank == 7){   // Lucky7: 100 scrip när du spelar en 7:a
        data->scripAmount += 100;
    }
}

int PlayerRankBonus(GameData* data){
    int bonus = 0;
    if(data->perkRabbitsFootActiveForPlayer) bonus += 1;   // plussar på kort med 1
    return bonus;
}

static bool RollPercent(int percent){                       // true med percent % chans
    static std::mt19937 generator(std::random_device{}());  // skapas en gång, seedas slumpmässigt
    std::uniform_int_distribution<int> dist(0, 99);
    return dist(generator) < percent;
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
    if(data->perkHorseShoeActiveForPlayer && (card.suit == 1 || card.suit == 4)){   // svarta kort (klöver, spader): 25 extra scrip
        data->scripAmount += 25;
    }
     if(data->perkTheCrownActiveForPlayer && (card.rank == 11 || card.rank == 12 || card.rank == 13 || card.rank == 14)){   // Klädda kort ger bonus
        data->scripAmount += 25;
    }
    if(data->perkLuckyStarActiveForPlayer && RollPercent(25)){   // 25 % chans att dubbla vinsten
        data->scripAmount += winnings;                           // lägger på samma belopp en gång till
    }


}

void PerksOnIncorrectGuess(GameData* data){
    if(data->perkTheCrownActiveForPlayer)   data->luckyTokenAmount--;
    if(data->perkCrystalBallActiveForPlayer) data->luckyTokenAmount--;
    if(data->luckyTokenAmount < 0) data->luckyTokenAmount = 0;    // aldrig negativa tokens
}