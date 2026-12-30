// shop.cpp
#include "shop.h"
#include "gameState.h"
#include "spriteLibrary.h"
#include "input.h"
#include "rendering.h"
#include "valuebox.h"
#include "panel.h"
#include "SDL3/SDL_scancode.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>

using namespace std;

static const int PERK_COUNT = 12;               // ska vara samma som AMOUNT_OF_PERKS_IN_GAME
//static const int DEFAULT_PERK_COST;       // pris för alla perks tills de får egna

static_assert(PERK_COUNT == GameData::AMOUNT_OF_PERKS_IN_GAME, "Perk-listan i shop.cpp måste vara lika lång som AMOUNT_OF_PERKS_IN_GAME");

//Perk registry
struct PerkDefinition {
    int spriteID;
    const char* name;
    const char* description;
    int cost;
};

static const PerkDefinition perkDefinitions[PERK_COUNT] = {
    { (int)SPRITE_ID::Perk_Crown,       "Crown",       "Bonus tokens if you win a trick with one or more face cards on the table.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_CrystalBall, "CrystalBall", "Earn bonus tokens when face-up cards form a sequence.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_HorseShoe,   "HorseShoe",   "You get more tokens if you win a trick with black cards.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_LadyBug,     "LadyBug",     "You get more tokens if you win a trick with red cards.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_Lucky7,      "Lucky7",      "Bonus tokens if you win a trick with one or more 7’s on the table.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_LuckyCoin,   "LuckyCoin",   "Your cards value are worth +2 more.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_LuckyStar,   "LuckyStar",   "25 % chance to double the rewards you get.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::Perk_RabbitsFoot, "RabbitsFoot", "Your cards value are worth +1 more.", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::TestPerk9,        "test9",       "", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::TestPerk10,       "test10",      "", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::TestPerk11,       "test11",      "", DEFAULT_PERK_COST },
    { (int)SPRITE_ID::TestPerk12,       "test12",      "", DEFAULT_PERK_COST }
};

// Startvärden. GameData ligger i en arena, så vi sätter allt uttryckligen.
void InitShop(GameData* data){
    data->timeToGoToTheShop = false;
    data->shopIndex = 0;

    data->perkCrystalBallActiveForPlayer= false;
    data->perkLucky7ActiveForPlayer =  false;
    data->perkLuckyCoinActiveForPlayer = false;
    data->perkRabbitsFootActiveForPlayer = false;
    data->perkLadyBugActiveForPlayer = false;
    data->perkLuckyStarActiveForPlayer = false;
    data->perkTheCrownActiveForPlayer = false;
    data->perkHorseShoeActiveForPlayer = false;
    data->testPerk9ActiveForPlayer = false;
    data->testPerk10ActiveForPlayer = false;
    data->testPerk11ActiveForPlayer = false;
    data->testPerk12ActiveForPlayer = false;

    // Populate the complete perk catalogue.
    for (int i = 0; i < PERK_COUNT; ++i){
        data->perksAvailableInShop[i].spriteID =
            perkDefinitions[i].spriteID;

        data->perksAvailableInShop[i].name =
            perkDefinitions[i].name;

        data->perksAvailableInShop[i].description =
            perkDefinitions[i].description;

        data->perksAvailableInShop[i].cost =
            perkDefinitions[i].cost;

        data->perksAvailableInShop[i].isActiveForPlayer = false;
    }

    ShufflePerksAvailableInShop(data);

    // De tre första efter blandningen visas i butiken.
    for (int i = 0; i < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE; ++i)
    {
        data->perksShownToPlayerInShop[i] =
            data->perksAvailableInShop[i];
    }

    UpdateShopPanel(data->shopPanel, data);
}

/*
    static const int perkSpriteIDs[PERK_COUNT] = {
        (int)SPRITE_ID::Perk_Crown,
        (int)SPRITE_ID::Perk_CrystalBall,
        (int)SPRITE_ID::Perk_HorseShoe,
        (int)SPRITE_ID::Perk_LadyBug,
        (int)SPRITE_ID::Perk_Lucky7,
        (int)SPRITE_ID::Perk_LuckyCoin,
        (int)SPRITE_ID::Perk_LuckyStar,
        (int)SPRITE_ID::Perk_RabbitsFoot,
        (int)SPRITE_ID::TestPerk9,
        (int)SPRITE_ID::TestPerk10,
        (int)SPRITE_ID::TestPerk11,
        (int)SPRITE_ID::TestPerk12,
    };
    static const char* perkNames[PERK_COUNT] = {
        "Crown", "CrystalBall", "HorseShoe", "LadyBug", "Lucky7", "LuckyCoin",
        "LuckyStar", "RabbitsFoot", "test9", "test10", "test11", "test12"
    };

    for(int i = 0; i < PERK_COUNT; ++i){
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
*/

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
        case (int)SPRITE_ID::Perk_Crown:   data->perkTheCrownActiveForPlayer   = true; break;
        case (int)SPRITE_ID::Perk_CrystalBall:    data->perkCrystalBallActiveForPlayer    = true; break;
        case (int)SPRITE_ID::Perk_HorseShoe: data->perkHorseShoeActiveForPlayer = true; break;
        case (int)SPRITE_ID::Perk_LadyBug:  data->perkLadyBugActiveForPlayer  = true; break;
        case (int)SPRITE_ID::Perk_Lucky7:  data->perkLucky7ActiveForPlayer  = true; break;
        case (int)SPRITE_ID::Perk_LuckyCoin:  data->perkLuckyCoinActiveForPlayer  = true; break;
        case (int)SPRITE_ID::Perk_LuckyStar:  data->perkLuckyStarActiveForPlayer  = true; break;
        case (int)SPRITE_ID::Perk_RabbitsFoot:  data->perkRabbitsFootActiveForPlayer  = true; break;
        case (int)SPRITE_ID::TestPerk9:  data->testPerk9ActiveForPlayer  = true; break;
        case (int)SPRITE_ID::TestPerk10: data->testPerk10ActiveForPlayer = true; break;
        case (int)SPRITE_ID::TestPerk11: data->testPerk11ActiveForPlayer = true; break;
        case (int)SPRITE_ID::TestPerk12: data->testPerk12ActiveForPlayer = true; break;
    }

    // Markera rätt perk i listan (choice är platsen i butiken, inte platsen i listan)
    for(int i = 0; i < PERK_COUNT; ++i){
        if(data->perksAvailableInShop[i].spriteID == id) data->perksAvailableInShop[i].isActiveForPlayer = true;
    }
}

void BuyPerk(GameData* data, int choice)
{
    if (choice < 0 || choice >= 3)
        return;

    Perks& perk = data->perksShownToPlayerInShop[choice];

    // Check affordability
    if (data->scripAmount < perk.cost)
        return;

    // Pay
    data->scripAmount -= perk.cost;

    if (data->scripAmountBetted > data->scripAmount)
        data->scripAmountBetted = data->scripAmount;

    // Activate purchased perk
    ActivatePerk(data, choice);

    // Refresh available offers
    ShufflePerksAvailableInShop(data);

    int i2 = 0;
    for (int i = 0; i < PERK_COUNT; ++i)
    {
        if (!data->perksAvailableInShop[i].isActiveForPlayer &&
            i2 < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE)
        {
            data->perksShownToPlayerInShop[i2] =
                data->perksAvailableInShop[i];
            i2++;
        }
    }

    // Refresh visual shop contents
    UpdateShopPanel(data->shopPanel, data);
}
/*
int GetPerkCost(int spriteID){
    switch(spriteID){
        case (int)SPRITE_ID::Perk_HorseShoe:    return 3;       //Vad kostar Perks
        case (int)SPRITE_ID::Perk_LadyBug:      return 3;
        case (int)SPRITE_ID::Perk_Lucky7:       return 4;
        case (int)SPRITE_ID::Perk_CrystalBall:  return 4;
        case (int)SPRITE_ID::Perk_LuckyCoin:    return 5;
        case (int)SPRITE_ID::Perk_Crown:        return 6;
        case (int)SPRITE_ID::Perk_LuckyStar:    return 7;
        case (int)SPRITE_ID::Perk_RabbitsFoot:  return 8;
        default: return DEFAULT_PERK_COST;      // testperksen
    }
}
*/
void OpenShop(GameData* data){
    data->timeToGoToTheShop = true;
}

// Räknar klarade nivåer sedan senaste butiken, och öppnar butiken när det är dags.
void ShopOnLevelCleared(GameData* data){
    data->shopIndex++;
    if(data->shopIndex >= LEVELS_PER_SHOP) OpenShop(data);
}

//Shop interaction and purchase
void UpdateShop(GameData* data){
    if(data->timeToGoToTheShop == false) return;

    // Hoppa över butiken utan att köpa något
    if(KeyPressed(&data->input, SDL_SCANCODE_SPACE)){
        data->timeToGoToTheShop = false;
        data->shopIndex = 0;
        return;
    }

    bool pickedPerk1 = KeyPressed(&data->input, SDL_SCANCODE_1);
    bool pickedPerk2 = KeyPressed(&data->input, SDL_SCANCODE_2);
    bool pickedPerk3 = KeyPressed(&data->input, SDL_SCANCODE_3);

    int choice = -1;
    if     (pickedPerk1 && !pickedPerk2 && !pickedPerk3) choice = 0;
    else if(!pickedPerk1 && pickedPerk2 && !pickedPerk3) choice = 1;
    else if(!pickedPerk1 && !pickedPerk2 && pickedPerk3) choice = 2;

    if(choice == -1) return;   // ingen (eller flera samtidigt): butiken står kvar öppen

    // Kostnaden. Har spelaren inte råd händer ingenting och butiken står kvar öppen.
    int cost = data->perksShownToPlayerInShop[choice].cost;
    if(data->scripAmount < cost) return;

    data->luckyTokenAmount -= cost;
    //if(data->scripAmountBetted > data->scripAmount) data->scripAmountBetted = data->scripAmount;

    ActivatePerk(data, choice);
    ShufflePerksAvailableInShop(data);

    // Fyll de tre platserna med perks spelaren inte har
    int i2 = 0;
    for(int i = 0; i < PERK_COUNT; ++i){
        if(data->perksAvailableInShop[i].isActiveForPlayer == false && i2 < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE){
            data->perksShownToPlayerInShop[i2] = data->perksAvailableInShop[i];
            i2++;
        }
    }

    data->timeToGoToTheShop = false;
    data->shopIndex = 0;

    UpdateShopPanel(data->shopPanel, data);
}

void UpdateShopPanel(ShopPanel* shop_panel, GameData* data){
    Perks& perk_1 = data->perksShownToPlayerInShop[0];
    Perks& perk_2 = data->perksShownToPlayerInShop[1];
    Perks& perk_3 = data->perksShownToPlayerInShop[2];

    shop_panel->itemBox_1.image_1 = GetSprite((SPRITE_ID)perk_1.spriteID, data->spriteBuffer);
    shop_panel->itemBox_1.description_1.content = ValueBoxContent::TEXT;
    shop_panel->itemBox_1.description_1.text = perk_1.name + "\n" + perk_1.description + "\n" + "Cost: " + std::to_string(perk_1.cost);

    shop_panel->itemBox_2.image_2 = GetSprite((SPRITE_ID)perk_2.spriteID, data->spriteBuffer);
    shop_panel->itemBox_2.description_2.content = ValueBoxContent::TEXT;
    shop_panel->itemBox_2.description_2.text = perk_2.name + "\n" + perk_2.description + "\n" + "Cost: " + std::to_string(perk_2.cost);

    shop_panel->itemBox_3.image_3 = GetSprite((SPRITE_ID)perk_3.spriteID, data->spriteBuffer);
    shop_panel->itemBox_3.description_3.content = ValueBoxContent::TEXT;
    shop_panel->itemBox_3.description_3.text = perk_3.name + "\n" + perk_3.description + "\n" + "Cost: " + std::to_string(perk_3.cost);
}
/*
void DrawShop(GameData* data, SDL_Renderer* renderer){
    if(data->timeToGoToTheShop == false) return;

    SDL_FRect shop_pos { 0, 0, 1920, 1080 };
    SDL_FRect perk_pos[3]       = { {300, 800, 300, 300}, {600, 800, 300, 300}, {900, 800, 300, 300} };   // ramarna
    SDL_FRect perk_above_pos[3] = { {300, 500, 300, 300}, {600, 500, 300, 300}, {900, 500, 300, 300} };   // perk-bilderna
    SPRITE_ID frames[3]         = { SPRITE_ID::ShopPerk1, SPRITE_ID::ShopPerk2, SPRITE_ID::ShopPerk3 };

    SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::ShopScreen, data->spriteBuffer)->texture, NULL, &shop_pos);

    char tokenText[32];
    snprintf(tokenText, sizeof(tokenText), "Tokens: %d", data->luckyTokenAmount);
    RenderText(&data->font, tokenText, renderer, nullptr, 960.0f, 400.0f, Alignment::Centered);   // justera y efter din bild


    for(int i = 0; i < 3; ++i){
        SDL_RenderTexture(renderer, GetSprite(frames[i], data->spriteBuffer)->texture, NULL, &perk_pos[i]);

        int id   = data->perksShownToPlayerInShop[i].spriteID;
        int cost = GetPerkCost(id);
        bool canAfford = data->luckyTokenAmount >= cost;

        SDL_Texture* perkTex = GetSprite((SPRITE_ID)id, data->spriteBuffer)->texture;
        Uint8 shade = canAfford ? 255 : 110;                      // mörkare om spelaren inte har råd
        SDL_SetTextureColorMod(perkTex, shade, shade, shade);
        SDL_RenderTexture(renderer, perkTex, NULL, &perk_above_pos[i]);
        SDL_SetTextureColorMod(perkTex, 255, 255, 255);           // nollställ, texturen delas med andra ritningar

        // Priset, mitt i ramen. y är textens överkant. Justera efter din bild.
        char costText[16];
        snprintf(costText, sizeof(costText), "%d", cost);
        RenderText(&data->font, costText, renderer, nullptr,
                   perk_pos[i].x + perk_pos[i].w / 2.0f, perk_pos[i].y + 40.0f, Alignment::Centered);
    }
}
*/


// En rad ikoner för perks spelaren har
void DrawOwnedPerks(GameData* data, SDL_Renderer* renderer){
    const float size   = 64.0f;     // storlek per ikon, i pixlar
    const float startX = 380.0f;    // var raden börjar, x. Justera efter din layout
    const float startY = 20.0f;     // var raden börjar, y

    int shown = 0;                  // antal ikoner ritade hittills
    for(int i = 0; i < PERK_COUNT; ++i){
        if(!data->perksAvailableInShop[i].isActiveForPlayer) continue;   // bara perks spelaren har

        SDL_FRect r { startX + shown * (size + 8.0f), startY, size, size };
        SDL_Texture* tex = GetSprite((SPRITE_ID)data->perksAvailableInShop[i].spriteID, data->spriteBuffer)->texture;
        SDL_RenderTexture(renderer, tex, NULL, &r);
        shown++;
    }
}