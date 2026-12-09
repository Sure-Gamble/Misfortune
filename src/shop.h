//shop.h

#pragma once
#include "SDL3/SDL_render.h"

struct GameData;

struct Perk{
	int spriteID = 0;
	const char* name = "";
	bool isActiveForPlayer = false;
};

void InitShop(GameData* data);                          // perklistan, blandning och de tre första perksen
void ShufflePerksAvailableInShop(GameData* data);       // blandar perklistan
void ActivatePerk(GameData* data, int choice);          // spelaren väljer perk 0, 1 eller 2
void UpdateShop(GameData* data);                        // körs varje frame från Update()
void DrawShop(GameData* data, SDL_Renderer* renderer);  // körs varje frame från Draw(), allra sist

const int LEVELS_PER_SHOP = 1;                 // hur många klarade nivåer mellan butikerna

void OpenShop(GameData* data);                 // öppnar butiken direkt
void ShopOnLevelCleared(GameData* data);       // anropas varje gång en nivå är klarad