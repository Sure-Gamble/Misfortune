//perkEffects.cpp

#include "perkEffects.h"
#include "gameState.h"
#include <cmath>
#include <random>

void PerksOnCardPlayed(GameData* data, const Card& card){
    if(data->perkLucky7ActiveForPlayer && card.is7Card == true){   // Lucky7: 100 scrip när du spelar en 7:a
        data->scripAmount += 100;
    }
}

int PlayerRankBonus(GameData* data){
    int bonus = 0;
    if(data->perkRabbitsFootActiveForPlayer) bonus += 1;   // plussar på kort med 1. Finns en risk att denna perken ledder till att the Crown perken är lite buggad?
    if(data->perkLuckyCoinActiveForPlayer) bonus += 2;   // plussar på kort med 2. Finns en risk att denna perken ledder till att the Crown perken är lite buggad?
    return bonus;
}

static bool RollPercent(int percent){                       // true med percent % chans
    static std::mt19937 generator(std::random_device{}());  // skapas en gång, seedas slumpmässigt
    std::uniform_int_distribution<int> dist(0, 99);
    return dist(generator) < percent;
}

// Bonusar per vunnet stick. Betalas ut i slutet av handen (SettleHand).
void PerksOnCorrectGuess(GameData* data, int winnings, const Card& card){
    if(data->perkCrystalBallActiveForPlayer && card.rank == 13){   // en kung ger en extra token. Kanske borde vara så att spelaren ser ett av motståndarnas kort istället? Eller att 8:or får extra Lucky Tokens när dem spelas.
        data->luckyTokenAmount++;
    }
    if(data->perkLadyBugActiveForPlayer){      // hjärter kort: 25 extra scrip
        if (card.suit == 3)
        {
            data->perkBonusThisHand += 25;
        }
        if (card.suit == 1)
        {
            data->scripAmount -= 5;
        }
    }
    if(data->perkHorseShoeActiveForPlayer){    // spader kort: 25 extra scrip
        if (card.suit == 4)
        {
            data->perkBonusThisHand += 25;
        }
        if (card.suit == 2)
        {
            data->scripAmount -= 5;
        }
    }
    if(data->perkTheCrownActiveForPlayer && card.isFaceCard == true){    // klädda kort: 25 extra scrip. Det behövs nog en bool som håller koll på om kortet i fråga är ett face card.
        data->perkBonusThisHand += 25;
    }
}

// Procentperkar som gäller insatsvinsten. Returnerar den slutliga vinsten.
int PerksOnHandWon(GameData* data, int winnings){
    int total = winnings;
    if(data->perkTheCrownActiveForPlayer){                       // Crown: 15 % extra på vinsten
        total += (int)round(winnings * 0.15f);
    }
    if(data->perkLuckyStarActiveForPlayer && RollPercent(25)){   // LuckyStar: 25 % chans att dubbla vinsten
        total += winnings;
    }
    return total;
}



void PerksOnIncorrectGuess(GameData* data){
    if(data->perkTheCrownActiveForPlayer)   data->luckyTokenAmount--;
    if(data->perkCrystalBallActiveForPlayer) data->luckyTokenAmount--;
    if (data->perkRabbitsFootActiveForPlayer) data->scripAmount -= 5;
    if (data->perkLuckyCoinActiveForPlayer) data->scripAmount -= 10;
    if (data->perkLuckyStarActiveForPlayer) data->scripAmount -= 5;
    if(data->luckyTokenAmount < 0) data->luckyTokenAmount = 0;    // aldrig negativa tokens
}

