//cardRules.h

#pragma once
#include "SDL3/SDL_render.h"
#include "card.h"
#include "gamePhase.h"

struct GameData;

enum class TrickResult { NONE, PLAYER_WINS, OPPONENT_WINS, TIE };

struct TrickOutcome {
  TrickResult result = TrickResult::NONE;
  Card playerCard;      // spelarens spelade kort (giltigt när result inte är NONE)
  Card opponentCard;
};

SDL_FRect GetPlayerCardRect(const GameData* data, int i);   // kortets plats i spelarens hand (ej lyft)


void DealHands(GameData* data);                 // delar ut 5 kort var, från data->deckIndex
bool HandsAreEmpty(const GameData* data);       // true när spelaren spelat alla sina kort
TrickOutcome HandleCardInput(GameData* data, float mx, float my, bool mousePressedNow);   // läser tangent 1-5, P (spela) och D (kasta)
void DrawHands(GameData* data, SDL_Renderer* renderer);
void PlaceBet(GameData* data);
void SettleHand(GameData* data);
void ClearTable(GameData* data);
void SetOpponentCount(GameData* data, int n);

GameplayPhase GetGameplayPhase(const GameData* data);

SDL_FRect GetOpponentShowRect(const GameData* data, int opp);

void UpdateCardAnimations(GameData* data, float dt);
void UpdateDeckPile(GameData* data, float dt);
bool CardsAreMoving(const GameData* data);
void CollectLastTrick(GameData* data);