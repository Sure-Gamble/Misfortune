//shop.cpp

#include "shop.h"
#include "gameState.h"
#include "spriteLibrary.h"
#include "input.h"
#include "SDL3/SDL_scancode.h"
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;

static const int PERK_COUNT = 12;	// ska vara samma som AMOUNT_OF_PERKS_IN_GAME
static_assert(PERK_COUNT == GameData::AMOUNT_OF_PERKS_IN_GAME, "Perk-listan i shop.cpp måste vara lika lång som AMOUNT_OF_PERKS_IN_GAME");

void InitShop(GameData* data){
    data->timeToGoToTheShop = false;
    data->shopIndex = 0;

    data->perkDaredevilActiveForPlayer 	= false;
    data->perkPadishahActiveForPlayer 	= false;
    data->perkHeartattackActiveForPlayer = false;
    data->testPerk4ActiveForPlayer 		= false;
    data->testPerk5ActiveForPlayer 		= false;
    data->testPerk6ActiveForPlayer 		= false;
    data->testPerk7ActiveForPlayer 		= false;
    data->testPerk8ActiveForPlayer 		= false;
    data->testPerk9ActiveForPlayer 		= false;
    data->testPerk10ActiveForPlayer 	= false;
    data->testPerk11ActiveForPlayer 	= false;
    data->testPerk12ActiveForPlayer 	= false;

    // Samma tolv perks som i kollegans Initialize(). Numren är PLATSHÅLLARE (se punkt 1 ovan).
    static const int   perkSpriteIDs[PERK_COUNT] = { 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92 };
    static const char* perkNames[PERK_COUNT]     = { "Daredevil", "Padishah", "Heartattack", "test4", "test5", "test6",
                                                     "test7", "test8", "test9", "test10", "test11", "test12" };
for(int i = 0; i < PERK_COUNT; i++){
    data->perksAvailableInShop[i].spriteID = perkSpriteIDs[i];
    data->perksAvailableInShop[i].name = perkNames[i];
    data->perksAvailableInShop[i].isActiveForPlayer = false;
}

ShufflePerksAvailableInShop(data);

// De tre första efter blandningen visas i butiken
for(int i = 0; i < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE; ++i){
    data->perksShownToPlayerInShop[i].spriteID = data->perksAvailableInShop[i].spriteID;
    data->perksShownToPlayerInShop[i].name = data->perksAvailableInShop[i].name;
    data->perksShownToPlayerInShop[i].isActiveForPlayer = data->perksAvailableInShop[i].isActiveForPlayer;
    }
}

void ShufflePerksAvailableInShop(GameData* data){
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    int n = sizeof(data->perksAvailableInShop) / sizeof(data->perksAvailableInShop[0]);
    shuffle(data->perksAvailableInShop, data->perksAvailableInShop + n, default_random_engine(seed));
}

// choice är platsen i butiken: 0, 1 eller 2.
void ActivatePerk(GameData* data, int choice){
    if(choice < 0 || choice >= data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE) return;

    int id = data->perksShownToPlayerInShop[choice].spriteID;

    switch(id){
        case 81: data->perkDaredevilActiveForPlayer = true;
        	break;
        case 82: data->perkPadishahActiveForPlayer = true;
        	break;
        case 83: data->perkHeartattackActiveForPlayer = true;
        	break;
        case 84: data->testPerk4ActiveForPlayer = true;
        	break;
        case 85: data->testPerk5ActiveForPlayer = true;
        	break;
        case 86: data->testPerk6ActiveForPlayer = true;
        	break;
        case 87: data->testPerk7ActiveForPlayer = true;
        	break;
        case 88: data->testPerk8ActiveForPlayer = true;
        	break;
        case 89: data->testPerk9ActiveForPlayer = true;
        	break;
        case 90: data->testPerk10ActiveForPlayer = true;
        	break;
        case 91: data->testPerk11ActiveForPlayer = true;
        	break;
        case 92: data->testPerk12ActiveForPlayer = true;
        	break;
    }

    // ENDA ÄNDRINGEN mot Daniels logik: markera rätt perk i listan.
    // Förut stod perksAvailableInShop[choice], men choice är platsen i butiken och inte platsen i listan.
    // Det stämde bara första gången, innan listan blandats om.
    for(int i = 0; i < PERK_COUNT; ++i){
        if(data->perksAvailableInShop[i].spriteID == id) data->perksAvailableInShop[i].isActiveForPlayer = true;
    }
}

void OpenShop(GameData* data){
    data->timeToGoToTheShop = true;
}

// Räknar klarade nivåer sedan senaste butiken, och öppnar butiken när det är dags.
void ShopOnLevelCleared(GameData* data){
    data->shopIndex++;
    if(data->shopIndex >= LEVELS_PER_SHOP) OpenShop(data);
}

void UpdateShop(GameData* data){
    if(data->timeToGoToTheShop == false) return;

    bool pickedPerk1 = KeyPressed(&data->input, SDL_SCANCODE_1);
    bool pickedPerk2 = KeyPressed(&data->input, SDL_SCANCODE_2);
    bool pickedPerk3 = KeyPressed(&data->input, SDL_SCANCODE_3);

    int choice = -1;
    if     (pickedPerk1 && !pickedPerk2 && !pickedPerk3) choice = 0;
    else if(!pickedPerk1 && pickedPerk2 && !pickedPerk3) choice = 1;
    else if(!pickedPerk1 && !pickedPerk2 && pickedPerk3) choice = 2;

    if(choice == -1) return;   // ingen (eller flera samtidigt): butiken står kvar öppen

    ActivatePerk(data, choice);
    ShufflePerksAvailableInShop(data);

    // Fyll de tre platserna med perks spelaren inte har
    int i2 = 0;
    for(int i = 0; i < PERK_COUNT; ++i){
        if(data->perksAvailableInShop[i].isActiveForPlayer == false && i2 < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE){
            data->perksShownToPlayerInShop[i2].spriteID = data->perksAvailableInShop[i].spriteID;
            data->perksShownToPlayerInShop[i2].name = data->perksAvailableInShop[i].name;
            data->perksShownToPlayerInShop[i2].isActiveForPlayer = data->perksAvailableInShop[i].isActiveForPlayer;
            i2++;
        }
    }

    data->timeToGoToTheShop = false;
    data->shopIndex = 0;
}

void DrawShop(GameData* data, SDL_Renderer* renderer){
    if(data->timeToGoToTheShop == false) return;

    // Samma rektanglar som i kollegans Draw(), hårdkodade för 1920 x 1080
    SDL_FRect shop_pos { 0, 0, 1920, 1080 };
    SDL_FRect perk_pos[3]       = { {300, 800, 300, 300}, {600, 800, 300, 300}, {900, 800, 300, 300} };   // ramarna
    SDL_FRect perk_above_pos[3] = { {300, 500, 300, 300}, {600, 500, 300, 300}, {900, 500, 300, 300} };   // perk-bilderna
    SPRITE_ID frames[3]         = { SPRITE_ID::ShopPerk1, SPRITE_ID::ShopPerk2, SPRITE_ID::ShopPerk3 };

    SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::ShopScreen, data->spriteBuffer)->texture, NULL, &shop_pos);

    for(int i = 0; i < 3; ++i){
        SDL_RenderTexture(renderer, GetSprite(frames[i], data->spriteBuffer)->texture, NULL, &perk_pos[i]);
        SDL_Texture* perkTex = GetSprite((SPRITE_ID)(data->perksShownToPlayerInShop[i].spriteID), data->spriteBuffer)->texture;
        SDL_RenderTexture(renderer, perkTex, NULL, &perk_above_pos[i]);
    }
}