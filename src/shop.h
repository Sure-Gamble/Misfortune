// shop.h
#pragma once
#include "SDL3/SDL_render.h"

struct GameData;
struct ShopPanel;

// ANVÄNDNING (butiken rör bara GameData, aldrig spelloopen):
//   InitShop(data)                  en gång vid start
//   UpdateShop(data)                varje frame (läser tangent 1-3 och SPACE)
//   DrawShop(data, renderer)        sist i Draw(), så butiken hamnar överst
//   DrawOwnedPerks(data, renderer)  ikoner för perks spelaren har
//   ShopOnLevelCleared(data)        när en nivå är klarad (öppnar butiken var LEVELS_PER_SHOP:e gång)
//   data->timeToGoToTheShop         true = spelet ska pausa (inga gissningar, inga knappklick)

const int LEVELS_PER_SHOP = 1;   // hur många klarade nivåer mellan butikerna

void InitShop(GameData* data);                          // perklistan, blandning och de tre första perksen
void ShufflePerksAvailableInShop(GameData* data);       // blandar perklistan
void ActivatePerk(GameData* data, int choice);   
void BuyPerk(GameData* data, int choice);       // spelaren väljer perk 0, 1 eller 2
                      
void DrawShop(GameData* data, SDL_Renderer* renderer);  // körs varje frame från Draw(), allra sist

void OpenShop(GameData* data);                 // öppnar butiken direkt
void ShopOnLevelCleared(GameData* data);       // anropas varje gång en nivå är klarad
void UpdateShop(GameData* data);  // körs varje frame från Update()
void UpdateShopPanel(ShopPanel* shop_panel, GameData* data);
void DrawOwnedPerks(GameData* data, SDL_Renderer* renderer);   // en rad ikoner för perks spelaren har
