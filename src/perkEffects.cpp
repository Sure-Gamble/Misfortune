//perkEffects.cpp

#include "perkEffects.h"
#include "gameState.h"
#include "panelControl.h"
#include <cmath>
#include <random>

// Perkens index, samma ordning som PERK_INFO i panelControl.cpp
static const int FX_CROWN        = 0;
static const int FX_CRYSTAL_BALL = 1;
static const int FX_HORSE_SHOE   = 2;
static const int FX_LADY_BUG     = 3;
static const int FX_LUCKY_7      = 4;
static const int FX_LUCKY_COIN   = 5;
static const int FX_LUCKY_STAR   = 6;
static const int FX_RABBITS_FOOT = 7;


void PerksOnCardPlayed(GameData* data, const Card& card){
    if(data->perkLucky7ActiveForPlayer && card.is7Card == true){   // Lucky7: 100 scrip när du spelar en 7:a
        data->scripAmount += 100;
        TriggerPerkEffect(data, FX_LUCKY_7, 100);
    }
}

int PlayerRankBonus(GameData* data){
    int bonus = 0;
    if(data->perkRabbitsFootActiveForPlayer){ bonus += 1; TriggerPerkEffect(data, FX_RABBITS_FOOT, 1); }   // plussar på kort med 1
    if(data->perkLuckyCoinActiveForPlayer){   bonus += 2; TriggerPerkEffect(data, FX_LUCKY_COIN, 2); }     // plussar på kort med 2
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
        TriggerPerkEffect(data, FX_CRYSTAL_BALL, 1);
    }
    if(data->perkLadyBugActiveForPlayer){      // hjärter kort: 25 extra scrip
        if (card.suit == 3)
        {
            data->perkBonusThisHand += 25;
            TriggerPerkEffect(data, FX_LADY_BUG, 25);
        }
        if (card.suit == 1)
        {
            data->scripAmount -= 5;
            TriggerPerkEffect(data, FX_LADY_BUG, -5);
        }
    }
    if(data->perkHorseShoeActiveForPlayer){    // spader kort: 25 extra scrip
        if (card.suit == 4)
        {
            data->perkBonusThisHand += 25;
            TriggerPerkEffect(data, FX_HORSE_SHOE, 25);
        }
        if (card.suit == 2)
        {
            data->scripAmount -= 5;
            TriggerPerkEffect(data, FX_HORSE_SHOE, -5);
        }
    }
    if(data->perkTheCrownActiveForPlayer && card.isFaceCard == true){    // klädda kort: 25 extra scrip. Det behövs nog en bool som håller koll på om kortet i fråga är ett face card.
        data->perkBonusThisHand += 25;
        TriggerPerkEffect(data, FX_CROWN, 25);
    }
}

// Procentperkar som gäller insatsvinsten. Returnerar den slutliga vinsten.
int PerksOnHandWon(GameData* data, int winnings){
    int total = winnings;
    if(data->perkTheCrownActiveForPlayer){                       // Crown: 15 % extra på vinsten
        int extra = (int)round(winnings * 0.15f);
        total += extra;
        if(extra > 0) TriggerPerkEffect(data, FX_CROWN, extra);
    }
    if(data->perkLuckyStarActiveForPlayer && RollPercent(25)){   // LuckyStar: 25 % chans att dubbla vinsten
        total += winnings;
        if(winnings > 0) TriggerPerkEffect(data, FX_LUCKY_STAR, winnings);
    }
    return total;
}



void PerksOnIncorrectGuess(GameData* data){
    if(data->perkTheCrownActiveForPlayer){    data->luckyTokenAmount--; TriggerPerkEffect(data, FX_CROWN, -1); }
    if(data->perkCrystalBallActiveForPlayer){ data->luckyTokenAmount--; TriggerPerkEffect(data, FX_CRYSTAL_BALL, -1); }
    if(data->perkRabbitsFootActiveForPlayer){ data->scripAmount -= 5;   TriggerPerkEffect(data, FX_RABBITS_FOOT, -5); }
    if(data->perkLuckyCoinActiveForPlayer){   data->scripAmount -= 10;  TriggerPerkEffect(data, FX_LUCKY_COIN, -10); }
    if(data->perkLuckyStarActiveForPlayer){   data->scripAmount -= 5;   TriggerPerkEffect(data, FX_LUCKY_STAR, -5); }
    if(data->luckyTokenAmount < 0) data->luckyTokenAmount = 0;    // aldrig negativa tokens
}

