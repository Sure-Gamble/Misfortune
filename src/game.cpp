#include "game.h"
#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_oldnames.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_scancode.h"
#include "SDL3/SDL_video.h"
#include "audioSystem.h"
#include "button.h"
#include "dev_gui.h"
#include "fontLibrary.h"
#include "gameState.h"
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "input.h"
#include "spriteLibrary.h"
#include "card.h"
#include <algorithm>
#include <emmintrin.h>
#include <iostream>
#include <random>
#include <chrono>
#include <string>
using namespace std;
using namespace Memory;

extern "C" {

  void SetUpBoilerplate(GameData* data, SDL_Window* window, SDL_Renderer* renderer){
    DEV::Initialize(window, renderer);
    InitializeAudioSystem(&data->audio, data->arena_main);
    AssetManagement::LoadAllSFX(&data->audio);
    AssetManagement::LoadAllSprites(data->spriteBuffer, renderer);
    data->imGui_context = ImGui::GetCurrentContext();
    AssetManagement::LoadFont(renderer, "assets/fonts/ByteBounce.ttf", &data->font, 48);

    SDL_Texture* blackfade = GetSprite(SPRITE_ID::black_1x1, data->spriteBuffer)->texture;
    SDL_SetTextureBlendMode(blackfade, SDL_BLENDMODE_BLEND);
    // PlaySong(SONG_ID::THEME); // just muted for my sanity
  }
  
  void Initialize(GameData* data, SDL_Window* window, SDL_Renderer* renderer){
    SetUpBoilerplate(data, window, renderer);
  


    // Initialize Buttons
    SetupButton(&data->buttons[0], ButtonType::HIGHER, data->spriteBuffer, SDL_FRect{950, 600, 300, 120}, Alignment::Centered, nullptr, "");
    SetupButton(&data->buttons[1], ButtonType::LOWER, data->spriteBuffer, SDL_FRect{1300, 600, 300, 120}, Alignment::Centered, nullptr, "");
    data->buttonCount = 2;
    data->prevMouseDown = false;    //start value
    data->higherOrLower = 0;        //start value



  data->equalCardBonus = 1;
  data->luckyTokenAmount = 0;
  data->quotaOfTokensRequiredToWin = 15;
  data->scripAmount = 100;  
  data->scripAmountBetted = 25;
  data->amountOfDiscards = 0;
  data->roundIndex = 0;
  data->deckIndex = 10;
  data->levelIndex = 1;
  data->threeCorrectGuessesInARow = 0;
  data->drawTheCorrectCardOnScreen = 0;
  data->drawThePreviousCardOnScreen = 0;
  data->timeToGoToTheShop = false;
  data->shopIndex = 0;
  data->timeToShuffleDeck = 0;
  data->timeForPlayerToPlayAgainstOpponentsCard = false;

  data->perksAvailableInShop[0].spriteID = 81;
  data->perksAvailableInShop[0].name = "Daredevil";
  data->perksAvailableInShop[0].isActiveForPlayer = false;

  data->perksAvailableInShop[1].spriteID = 82;
  data->perksAvailableInShop[1].name = "Padishah";
  data->perksAvailableInShop[1].isActiveForPlayer = false;

  data->perksAvailableInShop[2].spriteID = 83;
  data->perksAvailableInShop[2].name = "Heartattack";
  data->perksAvailableInShop[2].isActiveForPlayer = false;

  data->perksAvailableInShop[3].spriteID = 84;
  data->perksAvailableInShop[3].name = "test4";
  data->perksAvailableInShop[3].isActiveForPlayer = false;

  data->perksAvailableInShop[4].spriteID = 85;
  data->perksAvailableInShop[4].name = "test5";
  data->perksAvailableInShop[4].isActiveForPlayer = false;

  data->perksAvailableInShop[5].spriteID = 86;
  data->perksAvailableInShop[5].name = "test6";
  data->perksAvailableInShop[5].isActiveForPlayer = false;

  data->perksAvailableInShop[6].spriteID = 87;
  data->perksAvailableInShop[6].name = "test7";
  data->perksAvailableInShop[6].isActiveForPlayer = false;

  data->perksAvailableInShop[7].spriteID = 88;
  data->perksAvailableInShop[7].name = "test8";
  data->perksAvailableInShop[7].isActiveForPlayer = false;

  data->perksAvailableInShop[8].spriteID = 89;
  data->perksAvailableInShop[8].name = "test9";
  data->perksAvailableInShop[8].isActiveForPlayer = false;

  data->perksAvailableInShop[9].spriteID = 90;
  data->perksAvailableInShop[9].name = "test10";
  data->perksAvailableInShop[9].isActiveForPlayer = false;

  data->perksAvailableInShop[10].spriteID = 91;
  data->perksAvailableInShop[10].name = "test11";
  data->perksAvailableInShop[10].isActiveForPlayer = false;

  data->perksAvailableInShop[11].spriteID = 92;
  data->perksAvailableInShop[11].name = "test12";
  data->perksAvailableInShop[11].isActiveForPlayer = false;


 // To obtain a time-based seed
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();;

    int n = sizeof(data->perksAvailableInShop) / sizeof(data->perksAvailableInShop[0]);

    // Shuffling our array
    shuffle(data->perksAvailableInShop, data->perksAvailableInShop + n,
            default_random_engine(seed));


    for (int i = 0; i < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE; ++i)
    {
        data->perksShownToPlayerInShop[i].spriteID = data->perksAvailableInShop[i].spriteID;
        data->perksShownToPlayerInShop[i].name = data->perksAvailableInShop[i].name;
        data->perksShownToPlayerInShop[i].isActiveForPlayer = data->perksAvailableInShop[i].isActiveForPlayer;
    }



//   for (int i = 0; i < data->DECK_SIZE; ++i){
//   // Card* card = &data->cards[i];

//   data->cards[i].suit = i % 4 + 1;
//   data->cards[i].rank = i % 13 + 1; 
//   data->cards[i].has_been_played = false;
//   data->cards[i].isAce = false;
//   data->cards[i].cardImageNumber = 18 + i;

//   if (data->cards[i].rank == 1)
//   {
//       data->cards[i].isAce = true;
//   }





//   // card[i].suit = i % 4 + 1; // 4 suits
//   // card[i].rank = i % 13 + 1; // 13 values
//   // card[i].has_been_played = false;

//   // std::cout << "New Card";
//   // std::cout << "\n";
//   // std::cout << card[i].suit;
//   // std::cout << "\n";
//   // std::cout << "\n";
//   // std::cout << card[i].rank;
//   // std::cout << "\n";
//   // std::cout << "\n";
//   // std::cout << card[i].has_been_played;
//   // std::cout << "\n";
//   // std::cout << "\n";
// };





    data->cards[0].rank = 14;
    data->cards[0].suit = 1;
    data->cards[0].has_been_played = false;
    data->cards[0].isAce = true;
    data->cards[0].cardImageNumber = 18;

    data->cards[1].rank = 14;
    data->cards[1].suit = 2;
    data->cards[1].has_been_played = false;
    data->cards[1].isAce = true;
    data->cards[1].cardImageNumber = 19;

    data->cards[2].rank = 14;
    data->cards[2].suit = 3;
    data->cards[2].has_been_played = false;
    data->cards[2].isAce = true;
    data->cards[2].cardImageNumber = 20;

    data->cards[3].rank = 14;
    data->cards[3].suit = 4;
    data->cards[3].has_been_played = false;
    data->cards[3].isAce = true;
    data->cards[3].cardImageNumber = 21;

    data->cards[4].rank = 2;
    data->cards[4].suit = 1;
    data->cards[4].has_been_played = false;
    data->cards[4].isAce = false;
    data->cards[4].cardImageNumber = 22;

    data->cards[5].rank = 2;
    data->cards[5].suit = 2;
    data->cards[5].has_been_played = false;
    data->cards[5].isAce = false;
    data->cards[5].cardImageNumber = 23;

    data->cards[6].rank = 2;
    data->cards[6].suit = 3;
    data->cards[6].has_been_played = false;
    data->cards[6].isAce = false;
    data->cards[6].cardImageNumber = 24;

    data->cards[7].rank = 2;
    data->cards[7].suit = 4;
    data->cards[7].has_been_played = false;
    data->cards[7].isAce = false;
    data->cards[7].cardImageNumber = 25;

    data->cards[8].rank = 3;
    data->cards[8].suit = 1;
    data->cards[8].has_been_played = false;
    data->cards[8].isAce = false;
    data->cards[8].cardImageNumber = 26;

    data->cards[9].rank = 3;
    data->cards[9].suit = 2;
    data->cards[9].has_been_played = false;
    data->cards[9].isAce = false;
    data->cards[9].cardImageNumber = 27;

    data->cards[10].rank = 3;
    data->cards[10].suit = 3;
    data->cards[10].has_been_played = false;
    data->cards[10].isAce = false;
    data->cards[10].cardImageNumber = 28;

    data->cards[11].rank = 3;
    data->cards[11].suit = 4;
    data->cards[11].has_been_played = false;
    data->cards[11].isAce = false;
    data->cards[11].cardImageNumber = 29;

    data->cards[12].rank = 4;
    data->cards[12].suit = 1;
    data->cards[12].has_been_played = false;
    data->cards[12].isAce = false;
    data->cards[12].cardImageNumber = 30;

    data->cards[13].rank = 4;
    data->cards[13].suit = 2;
    data->cards[13].has_been_played = false;
    data->cards[13].isAce = false;
    data->cards[13].cardImageNumber = 31;

    data->cards[14].rank = 4;
    data->cards[14].suit = 3;
    data->cards[14].has_been_played = false;
    data->cards[14].isAce = false;
    data->cards[14].cardImageNumber = 32;

    data->cards[15].rank = 4;
    data->cards[15].suit = 4;
    data->cards[15].has_been_played = false;
    data->cards[15].isAce = false;
    data->cards[15].cardImageNumber = 33;

    data->cards[16].rank = 5;
    data->cards[16].suit = 1;
    data->cards[16].has_been_played = false;
    data->cards[16].isAce = false;
    data->cards[16].cardImageNumber = 34;

    data->cards[17].rank = 5;
    data->cards[17].suit = 2;
    data->cards[17].has_been_played = false;
    data->cards[17].isAce = false;
    data->cards[17].cardImageNumber = 35;

    data->cards[18].rank = 5;
    data->cards[18].suit = 3;
    data->cards[18].has_been_played = false;
    data->cards[18].isAce = false;
    data->cards[18].cardImageNumber = 36;

    data->cards[19].rank = 5;
    data->cards[19].suit = 4;
    data->cards[19].has_been_played = false;
    data->cards[19].isAce = false;
    data->cards[19].cardImageNumber = 37;

    data->cards[20].rank = 6;
    data->cards[20].suit = 1;
    data->cards[20].has_been_played = false;
    data->cards[20].isAce = false;
    data->cards[20].cardImageNumber = 38;

    data->cards[21].rank = 6;
    data->cards[21].suit = 2;
    data->cards[21].has_been_played = false;
    data->cards[21].isAce = false;
    data->cards[21].cardImageNumber = 39;

    data->cards[22].rank = 6;
    data->cards[22].suit = 3;
    data->cards[22].has_been_played = false;
    data->cards[22].isAce = false;
    data->cards[22].cardImageNumber = 40;

    data->cards[23].rank = 6;
    data->cards[23].suit = 4;
    data->cards[23].has_been_played = false;
    data->cards[23].isAce = false;
    data->cards[23].cardImageNumber = 41;

    data->cards[24].rank = 7;
    data->cards[24].suit = 1;
    data->cards[24].has_been_played = false;
    data->cards[24].isAce = false;
    data->cards[24].cardImageNumber = 42;

    data->cards[25].rank = 7;
    data->cards[25].suit = 2;
    data->cards[25].has_been_played = false;
    data->cards[25].isAce = false;
    data->cards[25].cardImageNumber = 43;

    data->cards[26].rank = 7;
    data->cards[26].suit = 3;
    data->cards[26].has_been_played = false;
    data->cards[26].isAce = false;
    data->cards[26].cardImageNumber = 44;

    data->cards[27].rank = 7;
    data->cards[27].suit = 4;
    data->cards[27].has_been_played = false;
    data->cards[27].isAce = false;
    data->cards[27].cardImageNumber = 45;

    data->cards[28].rank = 8;
    data->cards[28].suit = 1;
    data->cards[28].has_been_played = false;
    data->cards[28].isAce = false;
    data->cards[28].cardImageNumber = 46;

    data->cards[29].rank = 8;
    data->cards[29].suit = 2;
    data->cards[29].has_been_played = false;
    data->cards[29].isAce = false;
    data->cards[29].cardImageNumber = 47;

    data->cards[30].rank = 8;
    data->cards[30].suit = 3;
    data->cards[30].has_been_played = false;
    data->cards[30].isAce = false;
    data->cards[30].cardImageNumber = 48;

    data->cards[31].rank = 8;
    data->cards[31].suit = 4;
    data->cards[31].has_been_played = false;
    data->cards[31].isAce = false;
    data->cards[31].cardImageNumber = 49;

    data->cards[32].rank = 9;
    data->cards[32].suit = 1;
    data->cards[32].has_been_played = false;
    data->cards[32].isAce = false;
    data->cards[32].cardImageNumber = 50;

    data->cards[33].rank = 9;
    data->cards[33].suit = 2;
    data->cards[33].has_been_played = false;
    data->cards[33].isAce = false;
    data->cards[33].cardImageNumber = 51;

    data->cards[34].rank = 9;
    data->cards[34].suit = 3;
    data->cards[34].has_been_played = false;
    data->cards[34].isAce = false;
    data->cards[34].cardImageNumber = 52;

    data->cards[35].rank = 9;
    data->cards[35].suit = 4;
    data->cards[35].has_been_played = false;
    data->cards[35].isAce = false;
    data->cards[35].cardImageNumber = 53;

    data->cards[36].rank = 10;
    data->cards[36].suit = 1;
    data->cards[36].has_been_played = false;
    data->cards[36].isAce = false;
    data->cards[36].cardImageNumber = 54;

    data->cards[37].rank = 10;
    data->cards[37].suit = 2;
    data->cards[37].has_been_played = false;
    data->cards[37].isAce = false;
    data->cards[37].cardImageNumber = 55;

    data->cards[38].rank = 10;
    data->cards[38].suit = 3;
    data->cards[38].has_been_played = false;
    data->cards[38].isAce = false;
    data->cards[38].cardImageNumber = 56;

    data->cards[39].rank = 10;
    data->cards[39].suit = 4;
    data->cards[39].has_been_played = false;
    data->cards[39].isAce = false;
    data->cards[39].cardImageNumber = 57;

    data->cards[40].rank = 11;
    data->cards[40].suit = 1;
    data->cards[40].has_been_played = false;
    data->cards[40].isAce = false;
    data->cards[40].cardImageNumber = 58;

    data->cards[41].rank = 11;
    data->cards[41].suit = 2;
    data->cards[41].has_been_played = false;
    data->cards[41].isAce = false;
    data->cards[41].cardImageNumber = 59;

    data->cards[42].rank = 11;
    data->cards[42].suit = 3;
    data->cards[42].has_been_played = false;
    data->cards[42].isAce = false;
    data->cards[42].cardImageNumber = 60;

    data->cards[43].rank = 11;
    data->cards[43].suit = 4;
    data->cards[43].has_been_played = false;
    data->cards[43].isAce = false;
    data->cards[43].cardImageNumber = 61;

    data->cards[44].rank = 12;
    data->cards[44].suit = 1;
    data->cards[44].has_been_played = false;
    data->cards[44].isAce = false;
    data->cards[44].cardImageNumber = 62;

    data->cards[45].rank = 12;
    data->cards[45].suit = 2;
    data->cards[45].has_been_played = false;
    data->cards[45].isAce = false;
    data->cards[45].cardImageNumber = 63;

    data->cards[46].rank = 12;
    data->cards[46].suit = 3;
    data->cards[46].has_been_played = false;
    data->cards[46].isAce = false;
    data->cards[46].cardImageNumber = 64;

    data->cards[47].rank = 12;
    data->cards[47].suit = 4;
    data->cards[47].has_been_played = false;
    data->cards[47].isAce = false;
    data->cards[47].cardImageNumber = 65;

    data->cards[48].rank = 13;
    data->cards[48].suit = 1;
    data->cards[48].has_been_played = false;
    data->cards[48].isAce = false;
    data->cards[48].cardImageNumber = 66;

    data->cards[49].rank = 13;
    data->cards[49].suit = 2;
    data->cards[49].has_been_played = false;
    data->cards[49].isAce = false;
    data->cards[49].cardImageNumber = 67;

    data->cards[50].rank = 13;
    data->cards[50].suit = 3;
    data->cards[50].has_been_played = false;
    data->cards[50].isAce = false;
    data->cards[50].cardImageNumber = 68;

    data->cards[51].rank = 13;
    data->cards[51].suit = 4;
    data->cards[51].has_been_played = false;
    data->cards[51].isAce = false;
    data->cards[51].cardImageNumber = 69;









    // To obtain a time-based seed
     seed = std::chrono::system_clock::now().time_since_epoch().count();;

     n = sizeof(data->cards) / sizeof(data->cards[0]);

    // Shuffling our array
    shuffle(data->cards, data->cards + n,
            default_random_engine(seed));

    // Printing our array
    for (int i = 0; i < n; ++i)
        std::cout << data->cards[i].rank << " ";
    std::cout << std::endl;
    std::cout << "\n";
   // std::cout << data->cards[51].rank;




    data->cardsInPlayersHand[0] = data->cards[0];
    data->cardsInPlayersHand[1] = data->cards[1];
    data->cardsInPlayersHand[2] = data->cards[2];
    data->cardsInPlayersHand[3] = data->cards[3];
    data->cardsInPlayersHand[4] = data->cards[4];

    data->cardsInOpponentsHand[0] = data->cards[5];
    data->cardsInOpponentsHand[1] = data->cards[6];
    data->cardsInOpponentsHand[2] = data->cards[7];
    data->cardsInOpponentsHand[3] = data->cards[8];
    data->cardsInOpponentsHand[4] = data->cards[9];

    // data->cardsInOpponentsHandVector.insert(data->cardsInOpponentsHandVector.begin() + 0, data->cards[5]);
    // data->cardsInOpponentsHandVector.insert(data->cardsInOpponentsHandVector.begin() + 1, data->cards[6]);
    // data->cardsInOpponentsHandVector.insert(data->cardsInOpponentsHandVector.begin() + 2, data->cards[7]);
    // data->cardsInOpponentsHandVector.insert(data->cardsInOpponentsHandVector.begin() + 3, data->cards[8]);
    // data->cardsInOpponentsHandVector.insert(data->cardsInOpponentsHandVector.begin() + 4, data->cards[9]);

    data->cardsInOpponentsHandVector.push_back(data->cards[5]);
    data->cardsInOpponentsHandVector.push_back(data->cards[6]);
    data->cardsInOpponentsHandVector.push_back(data->cards[7]);
    data->cardsInOpponentsHandVector.push_back(data->cards[8]);
    data->cardsInOpponentsHandVector.push_back(data->cards[9]);



    // for (int i = 0; i < data->HAND_SIZE * 2; ++i)
    // {
    //     if (i < 5)
    //     {
    //        data->cardsInPlayersHand[i] = data->cards[i];
    //     }
        
    //     if (i >= 5 && i < 10)
    //     {
    //        data->cardsInOpponentsHand[i - 5] = data->cards[i];
    //     }
    // }

    

// std::cout << "hello!";
// std::cout << data->cards[3].suit;
// std::cout << "\n";
// std::cout << data->cards[3].rank;
// std::cout << "\n";
// std::cout << data->cards[3].has_been_played;
  }
   
   bool HandleEvents(GameData *data, SDL_Event event){
    DEV::ProcessEvents(&event);

    if(event.type != SDL_EVENT_KEY_DOWN){
        return true;
    }
    if(event.key.key == SDLK_ESCAPE){
        return false;
    }

     return true;
  }

void AddButton(GameData* data, ButtonType type, SDL_FRect rect){
    if(data->buttonCount >= GameData::MAX_BUTTONS) return;   // skydd mot att fylla arrayen
    SetupButton(&data->buttons[data->buttonCount], type, data->spriteBuffer, rect, Alignment::Centered, nullptr, "");
    data->buttonCount++;                                      // ökar automatiskt
}

  void ShuffleDeck(GameData* data){
    // To obtain a time-based seed
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();;

    int n = sizeof(data->cards) / sizeof(data->cards[0]);

    // Shuffling our array
    shuffle(data->cards, data->cards + n,
            default_random_engine(seed));
  }

  int FindTheLowestRankedCard(GameData* data){

    int lowestFound = data->cardsInOpponentsHand[0].rank;
    int positionOfLowest = 0;

    for (int i = 1; i < data->HAND_SIZE; ++i)
      {
          if (data->cardsInOpponentsHand[i].has_been_played == false && positionOfLowest < data->cardsInOpponentsHand[i].rank)
          {
              lowestFound = data->cardsInOpponentsHand[i].rank;
              positionOfLowest = i;
          }
      }  
    
    return positionOfLowest;
  }

  void AssignCardsToPlayersAndOpponentsHands(GameData* data){

    for (int i = 0; i < data->HAND_SIZE * 2; ++i)
    {
        if (i < 5)
        {
           data->cardsInPlayersHand[i] = data->cards[i];
        }
        
        if (i >= 5 && i < 10)
        {
           data->cardsInOpponentsHand[i - 5] = data->cards[i];
        }
    }
  }

  void ShufflePerksAvailableInShop(GameData* data){
    // To obtain a time-based seed
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();;

    int n = sizeof(data->perksAvailableInShop) / sizeof(data->perksAvailableInShop[0]);

    // Shuffling our array
    shuffle(data->perksAvailableInShop, data->perksAvailableInShop + n,
            default_random_engine(seed));
  }

   void OnCorrectGuess(GameData* data)
    {
        data->luckyTokenAmount++;
        data->scripAmount += (data->scripAmountBetted * data->equalCardBonus);
        data->equalCardBonus = 1;
        data->threeCorrectGuessesInARow++;


        if (data->perkDaredevilActiveForPlayer == true)
        {
           int roundedNumber = round((data->scripAmountBetted * data->equalCardBonus) * 1.15);
           data->scripAmount += roundedNumber - (data->scripAmountBetted * data->equalCardBonus);
        }
    
        if (data->perkPadishahActiveForPlayer == true)
        {
            if (data->cards[data->roundIndex + 1].rank == 13)
            {
                data->luckyTokenAmount++;
            }          
        }

        if (data->perkHeartattackActiveForPlayer == true)
        {
           if (data->cards[data->roundIndex + 1].suit == 3)
           {
             data->luckyTokenAmount += 3;
           }
        }
    }

    void OnInCorrectGuess(GameData* data)
    {
        data->scripAmount -= (data->scripAmountBetted * data->equalCardBonus);
        data->equalCardBonus = 1;
        data->threeCorrectGuessesInARow = 0;


        if (data->perkDaredevilActiveForPlayer == true)
        {
           data->luckyTokenAmount--;
        }

        if (data->perkHeartattackActiveForPlayer == true)
        {
           data->luckyTokenAmount--;
        }
    }

    void ActivatePerk(GameData* data, int choice)
    {
          if (data->perksShownToPlayerInShop[choice].spriteID == 81)
          {
             data->perkDaredevilActiveForPlayer = true;
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 82)
          {
             data->perkPadishahActiveForPlayer = true;
        
           
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 83)
          {
             data->perkHeartattackActiveForPlayer = true;
        
           
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 84)
          {
             data->testPerk4ActiveForPlayer = true;   
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 85)
          {
             data->testPerk5ActiveForPlayer = true;
        
             
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 86)
          {
             data->testPerk6ActiveForPlayer = true;
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 87)
          {
             data->testPerk7ActiveForPlayer = true;
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 88)
          {
             data->testPerk8ActiveForPlayer = true;  
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 89)
          {
             data->testPerk9ActiveForPlayer = true;
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 90)
          {
             data->testPerk10ActiveForPlayer = true;
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 91)
          {
             data->testPerk11ActiveForPlayer = true;
        
            
          }

          if (data->perksShownToPlayerInShop[choice].spriteID == 92)
          {
              data->testPerk12ActiveForPlayer = true;
        
            
          }

           data->perksAvailableInShop[choice].isActiveForPlayer = true;
    }


    void PlayerToPlayAgainstOpponentsCard(GameData* data){


        int opponentsCardRank;
        int opponentsCardSuit;

        for (int i = 0; i < data->HAND_SIZE; ++i)
        {
            if (data->opponentsPlayedCard == data->cardsInOpponentsHand[i].cardImageNumber)
            {
               opponentsCardRank = data->cardsInOpponentsHand[i].rank;
               opponentsCardSuit = data->cardsInOpponentsHand[i].suit;
            }
        }

        bool playerHasACardWithTheSameSuitAsOpponent = false;

        for (int i = 0; i < data->HAND_SIZE; ++i)
        {
            if (data->cardsInPlayersHand[i].has_been_played == false)
            {
                if (data->cardsInPlayersHand[i].suit == opponentsCardSuit)
                {
                    playerHasACardWithTheSameSuitAsOpponent = true;
                }
            }
        }

        bool aCardWithSameSuitWasPlayed = false;

        if (playerHasACardWithTheSameSuitAsOpponent == true && aCardWithSameSuitWasPlayed == false)
        {
            if (data->cardsInPlayersHand[data->playerChoice - 1].suit == opponentsCardSuit)
            {
                if (data->cardsInPlayersHand[data->playerChoice - 1].rank > opponentsCardRank)
                {
                    data->luckyTokenAmount++;

                    // Spelaren vinner sticket

                    data->timeForPlayerToPlayAgainstOpponentsCard = false;
                }
                if (data->cardsInPlayersHand[data->playerChoice - 1].rank <= opponentsCardRank)
                {
                    data->cardsInPlayersHand[data->playerChoice - 1].has_been_played = true;

                    // Datorn vinner sticket

                    // Datorn måste nu lägga ut nästa kort och spelaren måste spela mot den.

                    for (int i = 0; i < 5; ++i)
                    {
                        if (data->cardsInOpponentsHand[i].has_been_played == false)
                        {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            i = 5;
                        }
                    }
                

                    // Call to function that allows player to play a card?
                }
                

                aCardWithSameSuitWasPlayed = true;
            }
        }
        if (playerHasACardWithTheSameSuitAsOpponent == false && aCardWithSameSuitWasPlayed == false)
        {
            if (data->cardsInPlayersHand[data->playerChoice - 1].suit != opponentsCardSuit)
            {
                data->cardsInPlayersHand[data->playerChoice - 1].has_been_played = true;

                // Datorn vinner sticket

                // Datorn måste nu lägga ut nästa kort och spelaren måste spela mot den.

                for (int i = 0; i < 5; ++i)
                    {
                        if (data->cardsInOpponentsHand[i].has_been_played == false)
                        {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            i = 5;
                        }
                    }

                // Call to function that allows player to play a card?
            }
        }



        data->playerChoice = 0;
    }


    void DiscardOrPlay(GameData* data, bool play){
            
           if (play == true && data->cardsInPlayersHand[data->playerChoice - 1].has_been_played == false)
           {
               data->playersPlayedCard = data->cardsInPlayersHand[data->playerChoice - 1].cardImageNumber;
               data->cardsInPlayersHand[data->playerChoice - 1].has_been_played = true;

               

                int minValDifferentSuit = data->cardsInOpponentsHand[0].rank;
                int maxValDifferentSuit = data->cardsInOpponentsHand[0].rank;
                int minValSameSuit = data->cardsInOpponentsHand[0].rank;
                int maxValSameSuit = data->cardsInOpponentsHand[0].rank;
                
                for (int i = 1; i < 5; i++)
                {
                    if (data->cardsInOpponentsHand[i].rank <= minValDifferentSuit && data->cardsInOpponentsHand[i].has_been_played == false && data->cardsInOpponentsHand[i].suit != data->cardsInPlayersHand[data->playerChoice - 1].suit)
                    {
                       minValDifferentSuit = data->cardsInOpponentsHand[i].rank;
                    }
                    if (data->cardsInOpponentsHand[i].rank >= maxValDifferentSuit && data->cardsInOpponentsHand[i].has_been_played == false && data->cardsInOpponentsHand[i].suit != data->cardsInPlayersHand[data->playerChoice - 1].suit)
                    {
                       maxValDifferentSuit = data->cardsInOpponentsHand[i].rank;
                    }  
                    
                    if (data->cardsInOpponentsHand[i].rank <= minValSameSuit && data->cardsInOpponentsHand[i].has_been_played == false && data->cardsInOpponentsHand[i].suit == data->cardsInPlayersHand[data->playerChoice - 1].suit)
                    {
                       minValSameSuit = data->cardsInOpponentsHand[i].rank;
                    }
                    if (data->cardsInOpponentsHand[i].rank >= maxValSameSuit && data->cardsInOpponentsHand[i].has_been_played == false && data->cardsInOpponentsHand[i].suit == data->cardsInPlayersHand[data->playerChoice - 1].suit)
                    {
                       maxValSameSuit = data->cardsInOpponentsHand[i].rank;
                    }
                }




               // int lowest = 0; // = std::min({data->cardsInOpponentsHand[0].rank, data->cardsInOpponentsHand[1].rank, data->cardsInOpponentsHand[2].rank, data->cardsInOpponentsHand[3].rank, data->cardsInOpponentsHand[4].rank});
               // int highest = 0; // = std::max({data->cardsInOpponentsHand[0].rank, data->cardsInOpponentsHand[1].rank, data->cardsInOpponentsHand[2].rank, data->cardsInOpponentsHand[3].rank, data->cardsInOpponentsHand[4].rank});
               
               // int tempI = 0;
               // int tempArray[5 - data->roundIndex];
               
               // for (int i = 0; i < 5; ++i)
               // {
               //    if (data->cardsInOpponentsHand[i].has_been_played == false)
               //    {
               //      tempArray[tempI] = data->cardsInOpponentsHand[i].rank;
               //      tempI++;
               //    }
               // }



               // if (data->roundIndex == 0)
               // {
               //    lowest = std::min({tempArray[0], tempArray[1], tempArray[2], tempArray[3], tempArray[4]});
               //    highest = std::max({tempArray[0], tempArray[1], tempArray[2], tempArray[3], tempArray[4]});
               // }
               // if (data->roundIndex == 1)
               // {
               //    lowest = std::min({tempArray[0], tempArray[1], tempArray[2], tempArray[3]});
               //    highest = std::max({tempArray[0], tempArray[1], tempArray[2], tempArray[3]});
               // }
               // if (data->roundIndex == 2)
               // {
               //    lowest = std::min({tempArray[0], tempArray[1], tempArray[2]});
               //    highest = std::max({tempArray[0], tempArray[1], tempArray[2]});
               // }
               // if (data->roundIndex == 3)
               // {
               //    lowest = std::min({tempArray[0], tempArray[1]});
               //    highest = std::max({tempArray[0], tempArray[1]});
               // }
               // if (data->roundIndex == 4)
               // {
               //    lowest = std::min({tempArray[0]});
               //    highest = std::max({tempArray[0]});
               // }




               bool cardHasBeenPlayed = false;
               for (int i = 0; i < data->HAND_SIZE; ++i)
               {
                  if (data->cardsInPlayersHand[data->playerChoice - 1].suit == data->cardsInOpponentsHand[i].suit && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                  {
                     if (data->cardsInOpponentsHand[i].rank > data->cardsInPlayersHand[data->playerChoice - 1].rank && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                     {
                        data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                        data->cardsInOpponentsHand[i].has_been_played = true;
                        cardHasBeenPlayed = true;


                        data->timeForPlayerToPlayAgainstOpponentsCard = true;


                       // std::rotate(data->cardsInOpponentsHandVector.begin(), data->cardsInOpponentsHandVector.begin() + i, data->cardsInOpponentsHandVector.end());
                       // data->cardsInOpponentsHandVector.erase(data->cardsInOpponentsHandVector.begin()+3);
                     }


                        // int minVal = data->cardsInOpponentsHand[0].rank;

                        // for (int i = 1; i < 5; i++)
                        // {
                        //     if (data->cardsInOpponentsHand[i].rank < minVal && data->cardsInOpponentsHand[i].has_been_played == false)
                        //     {
                        //     minVal = data->cardsInOpponentsHand[i].rank;
                        //     }  

                        //     if (data->cardsInOpponentsHand[i].rank == minVal && data->cardsInOpponentsHand[i].suit == data->cardsInPlayersHand[data->playerChoice - 1].suit && data->cardsInOpponentsHand[i].has_been_played == false)
                        //     {
                        //     data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                        //     data->cardsInOpponentsHand[i].has_been_played = true;
                        //     }
                        // }
                  }
                  
                  // if (data->cardsInOpponentsHand[i].suit != data->cardsInPlayersHand[data->playerChoice - 1].suit && data->cardsInOpponentsHand[i].has_been_played == false)
                  // {
                  //    if (data->cardsInOpponentsHand[i].rank == lowest)
                  //    {
                  //       data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                  //       data->cardsInOpponentsHand[i].has_been_played = true;
                  //    }
                  // }




                  // if (data->cardsInOpponentsHand[i].rank == highest && data->cardsInOpponentsHand[i].rank > data->cardsInPlayersHand[data->playerChoice - 1].rank && data->cardsInOpponentsHand[i].suit == data->cardsInPlayersHand[data->playerChoice - 1].suit && data->cardsInOpponentsHand[i].has_been_played == false)
                  // {
                  //    data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                  //    data->cardsInOpponentsHand[i].has_been_played = true;

                    
                  // }

                  // if (data->cardsInOpponentsHand[i].rank == lowest && data->cardsInOpponentsHand[i].rank <= data->cardsInPlayersHand[data->playerChoice - 1].rank && data->cardsInOpponentsHand[i].suit != data->cardsInPlayersHand[data->playerChoice - 1].suit && data->cardsInOpponentsHand[i].has_been_played == false)
                  // {
                  //    data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                  //    data->cardsInOpponentsHand[i].has_been_played = true;

                     
                  // }









                  // if (data->cardsInOpponentsHand[i].rank == highest)
                  // {
                      

                  //     if (data->cardsInOpponentsHand[i].rank > data->cardsInPlayersHand[data->playerChoice - 1].rank && data->cardsInOpponentsHand[i].suit == data->cardsInPlayersHand[data->playerChoice - 1].suit)
                  //     {
                  //         /* code */
                  //     }

                  //     data->cardsInOpponentsHand[i].cardImageNumber = data->opponentsPlayedCard;
                  // }
                  
               
                }

                for (int i = 0; i < data->HAND_SIZE; ++i)
                {
                    if (data->cardsInPlayersHand[data->playerChoice - 1].suit == data->cardsInOpponentsHand[i].suit && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                    {
                        if (data->cardsInOpponentsHand[i].rank == data->cardsInPlayersHand[data->playerChoice - 1].rank && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                        {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            cardHasBeenPlayed = true;

                           // data->cardsInOpponentsHandVector.erase (data->cardsInOpponentsHandVector.begin()+i);
                        }  
                    }                   
                }

                for (int i = 0; i < data->HAND_SIZE; ++i)
                {
                    if (data->cardsInPlayersHand[data->playerChoice - 1].suit == data->cardsInOpponentsHand[i].suit && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                    {
                        if (data->cardsInOpponentsHand[i].rank < data->cardsInPlayersHand[data->playerChoice - 1].rank && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                        {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            cardHasBeenPlayed = true;

                           // data->cardsInOpponentsHandVector.erase (data->cardsInOpponentsHandVector.begin()+i);
                        }  
                    }                   
                }

                for (int i = 0; i < data->HAND_SIZE; ++i)
                {
                    if (data->cardsInPlayersHand[data->playerChoice - 1].suit != data->cardsInOpponentsHand[i].suit && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                    {
                       // if (!data->cardsInOpponentsHandVector.empty())
                       // {
                           // auto min_rank = std::min_element(data->cardsInOpponentsHandVector.begin(), data->cardsInOpponentsHandVector.end(), [](const Card& a, const Card& b) {return a.rank < b.rank;});

                           // if (data->cardsInOpponentsHandVector[i].rank == min_rank->rank)
                           // {
                              // data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                              // data->cardsInOpponentsHand[i].has_been_played = true;
                              // cardHasBeenPlayed = true;

                              // data->cardsInOpponentsHandVector.erase (data->cardsInOpponentsHandVector.begin()+i);
                           // }
                       // }


                         if (data->cardsInOpponentsHand[i].rank < data->cardsInPlayersHand[data->playerChoice - 1].rank && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                         {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            cardHasBeenPlayed = true; 
                         }
                    }
                }

                for (int i = 0; i < data->HAND_SIZE; ++i)
                {
                    if (data->cardsInPlayersHand[data->playerChoice - 1].suit != data->cardsInOpponentsHand[i].suit && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                    {                       
                         if (data->cardsInOpponentsHand[i].rank == data->cardsInPlayersHand[data->playerChoice - 1].rank && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                         {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            cardHasBeenPlayed = true; 
                         }
                    }
                }

                for (int i = 0; i < data->HAND_SIZE; ++i)
                {
                    if (data->cardsInPlayersHand[data->playerChoice - 1].suit != data->cardsInOpponentsHand[i].suit && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                    {                       
                         if (data->cardsInOpponentsHand[i].rank > data->cardsInPlayersHand[data->playerChoice - 1].rank && cardHasBeenPlayed == false && data->cardsInOpponentsHand[i].has_been_played == false)
                         {
                            data->opponentsPlayedCard = data->cardsInOpponentsHand[i].cardImageNumber;
                            data->cardsInOpponentsHand[i].has_been_played = true;
                            cardHasBeenPlayed = true; 
                         }
                    }
                }

                 data->roundIndex++;
                 if (data->roundIndex == 5)
                 {
                    for (int i = 0; i < data->HAND_SIZE; ++i)
                    {
                        if (data->cardsInOpponentsHand[i].cardImageNumber == data->opponentsPlayedCard && data->cardsInOpponentsHand[i].rank < data->cardsInPlayersHand[data->playerChoice - 1].rank)
                        {
                           data->luckyTokenAmount++;
                        }
                    }

                    data->cardsInPlayersHand[0] = data->cards[0 + data->deckIndex];
                    data->cardsInPlayersHand[1] = data->cards[1 + data->deckIndex];
                    data->cardsInPlayersHand[2] = data->cards[2 + data->deckIndex];
                    data->cardsInPlayersHand[3] = data->cards[3 + data->deckIndex];
                    data->cardsInPlayersHand[4] = data->cards[4 + data->deckIndex];

                    data->cardsInOpponentsHand[0] = data->cards[5 + data->deckIndex];
                    data->cardsInOpponentsHand[1] = data->cards[6 + data->deckIndex];
                    data->cardsInOpponentsHand[2] = data->cards[7 + data->deckIndex];
                    data->cardsInOpponentsHand[3] = data->cards[8 + data->deckIndex];
                    data->cardsInOpponentsHand[4] = data->cards[9 + data->deckIndex];

                    data->deckIndex += 10;
                    data->roundIndex = 0;
                    data->amountOfDiscards = 0;


                    data->timeToShuffleDeck++;
                    if (data->timeToShuffleDeck == 3)
                    {
                        ShuffleDeck(data);

                        data->cardsInPlayersHand[0] = data->cards[0];
                        data->cardsInPlayersHand[1] = data->cards[1];
                        data->cardsInPlayersHand[2] = data->cards[2];
                        data->cardsInPlayersHand[3] = data->cards[3];
                        data->cardsInPlayersHand[4] = data->cards[4];

                        data->cardsInOpponentsHand[0] = data->cards[5];
                        data->cardsInOpponentsHand[1] = data->cards[6];
                        data->cardsInOpponentsHand[2] = data->cards[7];
                        data->cardsInOpponentsHand[3] = data->cards[8];
                        data->cardsInOpponentsHand[4] = data->cards[9];

                        data->timeToGoToTheShop = true;
                        data->deckIndex = 10;
                        data->levelIndex++;
                        data->timeToShuffleDeck = 0;
                    }
                 }

                data->playerChoice = 0;
           }
           
           if (play == false && data->amountOfDiscards < 3)
           {
               data->cardsInPlayersHand[data->playerChoice - 1] = data->cards[data->deckIndex];
               data->deckIndex++;
               

               int lowest = std::min({data->cardsInOpponentsHand[0].rank, data->cardsInOpponentsHand[1].rank, data->cardsInOpponentsHand[2].rank, data->cardsInOpponentsHand[3].rank, data->cardsInOpponentsHand[4].rank});
               
               for (int i = 0; i < 5; ++i)
               {
                  if (data->cardsInOpponentsHand[i].rank == lowest)
                  {
                      data->cardsInOpponentsHand[i] = data->cards[data->deckIndex];
                      data->deckIndex++;
                  }
               }

               data->amountOfDiscards++;
               data->playerChoice = 0;
           }
}


  void Update(GameData* data, float dt){
    EditorData* editorData = &data->editor_data;

    




    bool playerPressed1 = false;
    bool playerPressed2 = false;
    bool playerPressed3 = false;
    bool playerPressed4 = false;
    bool playerPressed5 = false;

    bool playerPressedP = false;
    bool playerPressedD = false;



    if (data->timeToGoToTheShop == false)
    {
        playerPressed1 = KeyPressed(&data->input, SDL_SCANCODE_1);
        playerPressed2 = KeyPressed(&data->input, SDL_SCANCODE_2);
        playerPressed3 = KeyPressed(&data->input, SDL_SCANCODE_3);
        playerPressed4 = KeyPressed(&data->input, SDL_SCANCODE_4);
        playerPressed5 = KeyPressed(&data->input, SDL_SCANCODE_5);

        playerPressedP = KeyPressed(&data->input, SDL_SCANCODE_P);
        playerPressedD = KeyPressed(&data->input, SDL_SCANCODE_D);
    }



    if (playerPressedP == true && playerPressedD == false && data->playerChoice > 0)
    {        
        if (data->timeForPlayerToPlayAgainstOpponentsCard == false)
        {
            DiscardOrPlay(data, true);
        }

        if (data->timeForPlayerToPlayAgainstOpponentsCard == true)
        {
            PlayerToPlayAgainstOpponentsCard(data);
        }
    }
    if (playerPressedP == false && playerPressedD == true && data->playerChoice > 0)
    {
        DiscardOrPlay(data, false);
    }



    if (playerPressed1 == true || playerPressed2 == true || playerPressed3 == true || playerPressed4 == true || playerPressed5 == true)
    {
        if (playerPressed1 == true)
        {
          data->playerChoice = 1;
        }

        if (playerPressed2 == true)
        {
          data->playerChoice = 2;
        }

        if (playerPressed3 == true)
        {
          data->playerChoice = 3;
        }

        if (playerPressed4 == true)
        {
          data->playerChoice = 4;
        }

        if (playerPressed5 == true)
        {
          data->playerChoice = 5;
        }
    }

































//     if (data->roundIndex < 51 && data->luckyTokenAmount < data->quotaOfTokensRequiredToWin && data->timeToGoToTheShop == false && (data->scripAmount > 0 || data->luckyTokenAmount > 0))
//     {
//         if (data->scripAmount > 0 || data->luckyTokenAmount > 0 || data->luckyTokenAmount < data->quotaOfTokensRequiredToWin)
//         {

//          int currentlyShownCardRank = data->cards[data->roundIndex].rank;
//          int pickedCardRank = data->cards[data->roundIndex + 1].rank; // will crash if deck does not contain any cards!



//          bool convertLuckyTokensToScrip = KeyPressed(&data->input, SDL_SCANCODE_S);

//          if (convertLuckyTokensToScrip == true && data->luckyTokenAmount >= 1)
//          {
//              data->luckyTokenAmount -= 1;
//              data->scripAmount += 25;
//          }

//          bool convertScripToLuckyTokens = KeyPressed(&data->input, SDL_SCANCODE_L);

//          if (convertScripToLuckyTokens == true && data->scripAmount >= 25)
//          {
//              data->luckyTokenAmount += 1;
//              data->scripAmount -= 25;
//          }



//          bool playerIncreasedBet = KeyPressed(&data->input, SDL_SCANCODE_RIGHT);
//          bool playerDecreasedBet = KeyPressed(&data->input, SDL_SCANCODE_LEFT);

//      if (playerIncreasedBet == true || playerDecreasedBet == true)
//      {
//         if (playerIncreasedBet == true && playerDecreasedBet == false)
//          {
//              data->scripAmountBetted += 25;
//          }
   
//          if (playerIncreasedBet == false && playerDecreasedBet == true) 
//          {
//              data->scripAmountBetted -= 25;
//          }
//      }

//     if (data->scripAmountBetted > 100)
//     {
//         data->scripAmountBetted = 100;
//     }

//     if (data->scripAmountBetted < 0)
//     {
//         data->scripAmountBetted = 0;
//     }






//          // mouse position
//     float mx, my;
//     SDL_MouseButtonFlags flags = SDL_GetMouseState(&mx, &my);

//     bool mouseDown          = (flags & SDL_BUTTON_LMASK) !=0;
//     bool mousePressedNow    = mouseDown && !data->prevMouseDown;
//     bool mouseReleasedNow   = !mouseDown && data->prevMouseDown;
//     data->prevMouseDown     = mouseDown;

//     for(int i = 0; i<data->buttonCount; i++)
//     {
//         UpdateButton(&data->buttons[i], data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
//     }






       





//     bool playerPressedUp = KeyPressed(&data->input, SDL_SCANCODE_UP);
//     bool playerPressedDown = KeyPressed(&data->input, SDL_SCANCODE_DOWN);



//     bool pickedCardRankIsHigher = pickedCardRank > currentlyShownCardRank;
//     bool pickedCardRankIsLower = pickedCardRank < currentlyShownCardRank;

//     if (playerPressedUp == true && playerPressedDown == true)
//     {
//      playerPressedUp = true;
//      playerPressedDown = false;
//  }

//  if(playerPressedUp == true || playerPressedDown == true && data->timeToGoToTheShop == false && data->roundIndex < 51 && (data->scripAmount > 0 || data->luckyTokenAmount > 0))
//  {
//     if (playerPressedUp == true && (pickedCardRankIsHigher == true || data->cards[data->roundIndex + 1].isAce == true) && pickedCardRank != currentlyShownCardRank)
//     {
//                 // Player guessed right!

//         OnCorrectGuess(data);

//         data->higherOrLower = 70;
//     }
//     if (playerPressedUp == true && (pickedCardRankIsHigher == false && data->cards[data->roundIndex + 1].isAce == false) && pickedCardRank != currentlyShownCardRank)
//     {
//                 // Player guessed wrong!

//         OnInCorrectGuess(data);

//         data->higherOrLower = 72;
//     }
//     else if (playerPressedDown == true && (pickedCardRankIsLower == true || data->cards[data->roundIndex].isAce == true) && pickedCardRank != currentlyShownCardRank)
//     {
//                 // Player guessed right!

//         OnCorrectGuess(data);

//         data->higherOrLower = 71;
//     }
//     else if (playerPressedDown == true && (pickedCardRankIsLower == false && data->cards[data->roundIndex].isAce == false) && pickedCardRank != currentlyShownCardRank)
//     {
//                 // Player guessed wrong!

//         OnInCorrectGuess(data);

//         data->higherOrLower = 72;
//     }
//     else if (pickedCardRank == currentlyShownCardRank)
//     {
//         data->equalCardBonus = 2; // Player gets a bonus on their next guess if they get 2 cards of the same rank in a row.
//         data->higherOrLower = 73;
//     }       

//     data->roundIndex++;
                
//             if (data->threeCorrectGuessesInARow == 3)
//             {
//                data->scripAmount += 25;
//                data->threeCorrectGuessesInARow = 0;
//             }
//         }  
//     }    
// }






    if (data->luckyTokenAmount >= data->quotaOfTokensRequiredToWin)
    {
     data->levelIndex++;
     data->shopIndex++;
     data->roundIndex = 0;
     data->luckyTokenAmount = 0;
     data->scripAmount = 100;
     data->quotaOfTokensRequiredToWin += 5;
     ShuffleDeck(data);
    }

 if (data->shopIndex == 3)
 {
    data->timeToGoToTheShop = true;
 }

if (data->timeToGoToTheShop == true)
{
    bool pickedPerk1 = KeyPressed(&data->input, SDL_SCANCODE_1);
    bool pickedPerk2 = KeyPressed(&data->input, SDL_SCANCODE_2);
    bool pickedPerk3 = KeyPressed(&data->input, SDL_SCANCODE_3);

    if (pickedPerk1 == true || pickedPerk2 == true || pickedPerk3 == true)
    {
    
        if (pickedPerk1 == true && pickedPerk2 == false && pickedPerk3 == false)
        {
          ActivatePerk(data, 0);
        }
    
        else if (pickedPerk1 == false && pickedPerk2 == true && pickedPerk3 == false)
        {
          ActivatePerk(data, 1);
        }
    
        else if (pickedPerk1 == false && pickedPerk2 == false && pickedPerk3 == true) 
        {
          ActivatePerk(data, 2);  
        } 

    ShufflePerksAvailableInShop(data);

    int i2 = 0;

    for (int i = 0; i < data->AMOUNT_OF_PERKS_IN_GAME; ++i)
    {
       if (data->perksAvailableInShop[i].isActiveForPlayer == false && i2 < data->AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE)
       {          
                data->perksShownToPlayerInShop[i2].spriteID = data->perksAvailableInShop[i].spriteID;
                data->perksShownToPlayerInShop[i2].name = data->perksAvailableInShop[i].name;
                data->perksShownToPlayerInShop[i2].isActiveForPlayer = data->perksAvailableInShop[i].isActiveForPlayer;        
            
            i2++;
       }
    }
    
     data->timeToGoToTheShop = false;
     data->shopIndex = 0;
    }


}   

       



































         // if(KeyPressed(&data->input, SDL_SCANCODE_UP) && pickedCardRank > currentlyShownCardRank)
         // {

         //     // increase the score here

         //    data->roundIndex++;

         //     std::cout << "\n";
         //     std::cout << "The picked card was higher than the shown one! You win!";
         //     std::cout << "\n";
         //     std::cout << "test";

            
         // }

         // if (KeyPressed(&data->input, SDL_SCANCODE_DOWN) && pickedCardRank < currentlyShownCardRank)
         // {

         //     data->roundIndex++;

         //     // game over here(?)

         //     std::cout << "\n";
         //     std::cout << "The picked card was lower than the shown one! You lose!";
         //     std::cout << "\n";

             
         // }



    // fetch pointers
    

//     int i = 0;
//     while(i < data->DECK_SIZE)
//     {
//       int currentlyShownCardRank = data->cards[i].rank;
//       int pickedCardRank = data->cards[i + 1].rank; // will crash if deck does not contain any cards!

//       int currentlyShownCardSuit = data->cards[i].suit;
//       int pickedCardSuit = data->cards[i + 1].suit;

//       if (data->cards[i].has_been_played == false)
//       {

//        // std::cout << "\n";
//        // std::cout << currentlyShownCardRank;
//        // std::cout << "\n";
//        // std::cout << pickedCardRank;



//         //  bool higherOrLower = SDL_WaitEvent(KeyPressed(&data->input, SDL_SCANCODE_UP));



//         if(KeyPressed(&data->input, SDL_SCANCODE_UP) && pickedCardRank > currentlyShownCardRank)
//         {

//             // increase the score here

//             std::cout << "\n";
//             std::cout << "The picked card was higher than the shown one! You win!";
//             std::cout << "\n";
//             std::cout << "test";

//             data->cards[i].has_been_played = true;
//             i++;
//         }

//         if (KeyPressed(&data->input, SDL_SCANCODE_DOWN) && pickedCardRank <= currentlyShownCardRank)
//         {

//             // game over here(?)

//             std::cout << "\n";
//             std::cout << "The picked card was lower than the shown one! You lose!";
//             std::cout << "\n";

//             data->cards[i].has_been_played = true;        


//         }
//     }  
// }



//     for (int i = 0; i < data->DECK_SIZE; i++)
//     {
//       int currentlyShownCardRank = data->cards[i].rank;
//       int pickedCardRank = data->cards[i + 1].rank; // will crash if deck does not contain any cards!

//       int currentlyShownCardSuit = data->cards[i].suit;
//       int pickedCardSuit = data->cards[i + 1].suit;

//       if (data->cards[i].has_been_played == false)
//       {

//        // std::cout << "\n";
//        // std::cout << currentlyShownCardRank;
//        // std::cout << "\n";
//        // std::cout << pickedCardRank;



//        //  bool higherOrLower = SDL_WaitEvent(KeyPressed(&data->input, SDL_SCANCODE_UP));



//         if(KeyPressed(&data->input, SDL_SCANCODE_UP) && pickedCardRank > currentlyShownCardRank)
//         {

//             // increase the score here

//             std::cout << "\n";
//             std::cout << "The picked card was higher than the shown one! You win!";
//             std::cout << "\n";
//             std::cout << "test";

            
//         }

//         if(KeyPressed(&data->input, SDL_SCANCODE_DOWN) && pickedCardRank < currentlyShownCardRank)
//         {

//             // game over here(?)

//             std::cout << "\n";
//             std::cout << "The picked card was lower than the shown one! You lose!";
//             std::cout << "\n";

            


//         }
//     }
// }
}    

   void Draw(GameData* data, SDL_Renderer* renderer){
     DEV::PreDraw(data->imGui_context);
     SDL_SetRenderDrawColor(renderer, 155, 155, 155, 255);
     SDL_RenderClear(renderer);

    // // test draw card
    // Card card;
    // card.rank = 1;
    // card.suit = 1;
    // card.has_been_played = false;

    // // int card_x = 200;
    // // int card_y = 200;
    // SDL_FRect card_pos {200, 200, 200, 200};

    // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Card, data->spriteBuffer)->texture, NULL, &card_pos);

// test draw the deck of cards
// int deck_x = data->cards->has_been_played = false;
// int deck_y = data->cards->has_been_played = false;
    
    SDL_FRect card_pos3 {16, 256, 200, 300};
    
    SDL_FRect cardInPlayersHand_pos {300, 650, 200, 200};
    SDL_FRect cardInPlayersHand_pos2 {450, 650, 200, 200};
    SDL_FRect cardInPlayersHand_pos3 {600, 650, 200, 200};
    SDL_FRect cardInPlayersHand_pos4 {750, 650, 200, 200};
    SDL_FRect cardInPlayersHand_pos5 {900, 650, 200, 200};

    SDL_FRect playersPlayedCard_pos {400, 400, 200, 200};
    SDL_FRect opponentsPlayedCard_pos {800, 300, 200, 200};

    SDL_FRect cardInOpponentsHand_pos {300, 50, 200, 200};
    SDL_FRect cardInOpponentsHand_pos2 {450, 50, 200, 200};
    SDL_FRect cardInOpponentsHand_pos3 {600, 50, 200, 200};
    SDL_FRect cardInOpponentsHand_pos4 {750, 50, 200, 200};
    SDL_FRect cardInOpponentsHand_pos5 {900, 50, 200, 200};

    SDL_FRect layoutTest {0, 0, 1920, 1080};
    SDL_FRect card_pos5 {0, 0, 1920, 1080};
    SDL_FRect card_pos6 {0, 0, 1920, 1080};

    SDL_FRect level_pos {0, 0, 200, 200};
    SDL_FRect shop_pos {0, 0, 1920, 1080};

    SDL_FRect perk_1_pos {300, 800, 300, 300};    
    SDL_FRect perk_2_pos {600, 800, 300, 300};
    SDL_FRect perk_3_pos {900, 800, 300, 300};

    SDL_FRect perk_above_1_pos {300, 500, 300, 300};    
    SDL_FRect perk_above_2_pos {600, 500, 300, 300};
    SDL_FRect perk_above_3_pos {900, 500, 300, 300};





























    // for (int i = 0; i < data->DECK_SIZE; ++i)
    // {
    //   if (data->cards[i].has_been_played == false)
    //   {
     
    //    if (data->cards[i].rank == 1 && data->cards[i].suit == 1)
    //    {
        
    //     // std::cout << data->cards[i].rank << "\n";
    //     // std::cout << data->cards[i].suit << "\n";

    //     data->cards[i].has_been_played = true;

    //     std::cout << "The ace_of_diamond was in postion:";
    //     std::cout << i;

    //    // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_club, data->spriteBuffer)->texture, NULL, &card_pos);
       
    //    }
        
    //   }
    // }





    // card_pos.w = 64;
    // card_pos.h = 1.5 * card_pos.w;
    // for (int i = (int)SPRITE_ID::Fallback; i <= (int)SPRITE_ID::King_of_spade; ++i) {
    //     card_pos.x = (i % 12) * card_pos.w;
    //     card_pos.y = (i / 12) * card_pos.h;
    //     SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)i, data->spriteBuffer)->texture, NULL, &card_pos);
    // }

   

   if (data->cards[data->roundIndex].rank == 1 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 17;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 1 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 18;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 1 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 19;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 1 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 20;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 2 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 21;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 2 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 22;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 2 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 23;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 2 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 24;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 3 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 25;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 3 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 26;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 3 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 27;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 3 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 28;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 4 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 29;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 4 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 30;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 4 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 31;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 4 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 32;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 5 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 33;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 5 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 34;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 5 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 35;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 5 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 36;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 6 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 37;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 6 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 38;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 6 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 39;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 6 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 40;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 7 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 41;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 7 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 42;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 7 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 43;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 7 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 44;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 8 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 45;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 8 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 46;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 8 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 47;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 8 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 48;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 9 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 49;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 9 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 50;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 9 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 51;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 9 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 52;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 10 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 53;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 10 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 54;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 10 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 55;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 10 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 56;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 11 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 57;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 11 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 58;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 11 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 59;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 11 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 60;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 12 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 61;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 12 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 62;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 12 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 63;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 12 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 64;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }

   if (data->cards[data->roundIndex].rank == 13 && data->cards[data->roundIndex].suit == 1)
   {
       data->drawTheCorrectCardOnScreen = 65;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 13 && data->cards[data->roundIndex].suit == 2)
   {
       data->drawTheCorrectCardOnScreen = 66;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 13 && data->cards[data->roundIndex].suit == 3)
   {
       data->drawTheCorrectCardOnScreen = 67;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }
   if (data->cards[data->roundIndex].rank == 13 && data->cards[data->roundIndex].suit == 4)
   {
       data->drawTheCorrectCardOnScreen = 68;
        std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].rank;
       std::cout << "\n";
       std::cout << ">The cards ranks was"; std::cout << data->cards[data->roundIndex].suit;
       std::cout << "\n";
   }


   data->drawThePreviousCardOnScreen = data->drawTheCorrectCardOnScreen;



   
    SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::layoutTest), data->spriteBuffer)->texture, NULL, &layoutTest);
   // SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->drawTheCorrectCardOnScreen + 1), data->spriteBuffer)->texture, NULL, &card_pos);
   // SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->higherOrLower), data->spriteBuffer)->texture, NULL, &card_pos2);





    if (data->cardsInPlayersHand[0].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInPlayersHand[0].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInPlayersHand_pos);
    }
    if (data->cardsInPlayersHand[1].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInPlayersHand[1].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInPlayersHand_pos2);
    }
    if (data->cardsInPlayersHand[2].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInPlayersHand[2].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInPlayersHand_pos3);
    }
    if (data->cardsInPlayersHand[3].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInPlayersHand[3].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInPlayersHand_pos4);
    }
    if (data->cardsInPlayersHand[4].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInPlayersHand[4].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInPlayersHand_pos5);
    }
     
     SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->playersPlayedCard), data->spriteBuffer)->texture, NULL, &playersPlayedCard_pos);
     SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->opponentsPlayedCard), data->spriteBuffer)->texture, NULL, &opponentsPlayedCard_pos);

    if (data->cardsInOpponentsHand[0].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInOpponentsHand[0].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInOpponentsHand_pos);
    }
    if (data->cardsInOpponentsHand[1].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInOpponentsHand[1].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInOpponentsHand_pos2);
    }
    if (data->cardsInOpponentsHand[2].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInOpponentsHand[2].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInOpponentsHand_pos3);
    }
    if (data->cardsInOpponentsHand[3].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInOpponentsHand[3].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInOpponentsHand_pos4);
    }
    if (data->cardsInOpponentsHand[4].has_been_played == false)
    {
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->cardsInOpponentsHand[4].cardImageNumber), data->spriteBuffer)->texture, NULL, &cardInOpponentsHand_pos5);
    }
     
     
     
     
     






    

    switch (data->levelIndex)
    {
    case 1:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_1), data->spriteBuffer)->texture, NULL, &level_pos);
        break;

    case 2:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_2), data->spriteBuffer)->texture, NULL, &level_pos);
        break;

    case 3:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_3), data->spriteBuffer)->texture, NULL, &level_pos);
        break;
    
    case 4:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_4), data->spriteBuffer)->texture, NULL, &level_pos);
        break;

    case 5:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_5), data->spriteBuffer)->texture, NULL, &level_pos);
        break;
    
    case 6:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_6), data->spriteBuffer)->texture, NULL, &level_pos);
        break;
    
    case 7:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_7), data->spriteBuffer)->texture, NULL, &level_pos);
        break;
    
    case 8:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_8), data->spriteBuffer)->texture, NULL, &level_pos);
        break;
        
    case 9:
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::Level_9), data->spriteBuffer)->texture, NULL, &level_pos);
        break;
    }
    
    
    


    // Right Button pic at the right time
    for(int i = 0; i < data->buttonCount; i++){
        Button* b = &data->buttons[i];
        Sprite* s = b->sprite;

int cols = (s->sprite_count_x < 1) ? 1 : s->sprite_count_x; //I think this is for how many sprites

        float frameW = s->width / (float)cols;      //width of one column/button
        int frame = (cols > 1) ? (int)b->state : 0; //Wich "frame" are currently showing.

 SDL_FRect src { frameW * (int)b->state, 0, frameW, (float)s->height };
       // SDL_RenderTexture(renderer, s->texture, &src, &b->rect);        //Where and how big button
    }



    if (data->roundIndex > 50 || (data->scripAmount <= 0 && data->luckyTokenAmount <= 0))
    {
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::GameOverScreen), data->spriteBuffer)->texture, NULL, &card_pos5); 
    }
    // if (data->levelIndex >= 4)
    // {
    //    SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::VictoryScreen), data->spriteBuffer)->texture, NULL, &card_pos6); 
    // }
    if (data->timeToGoToTheShop == true)
    {
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::ShopScreen), data->spriteBuffer)->texture, NULL, &shop_pos);  

       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::ShopPerk1), data->spriteBuffer)->texture, NULL, &perk_1_pos); 
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::ShopPerk2), data->spriteBuffer)->texture, NULL, &perk_2_pos);
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::ShopPerk3), data->spriteBuffer)->texture, NULL, &perk_3_pos);

       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->perksShownToPlayerInShop[0].spriteID), data->spriteBuffer)->texture, NULL, &perk_above_1_pos); 
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->perksShownToPlayerInShop[1].spriteID), data->spriteBuffer)->texture, NULL, &perk_above_2_pos);
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->perksShownToPlayerInShop[2].spriteID), data->spriteBuffer)->texture, NULL, &perk_above_3_pos);       
    }

     // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_diamond, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_diamond, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_diamond, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_diamond, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_spade, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;

     //SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_heart, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     //SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_diamond, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     //SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_spade, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
     //SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_club, data->spriteBuffer)->texture, NULL, &card_pos); card_pos.x += card_pos.w;
    // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Ace_of_diamond, data->spriteBuffer)->texture, NULL, &card_pos2);


    // // test draw higherButton
    // int higherButton_x = 400;
    // int higherButton_y = 500;
    // SDL_FRect higherButton_pos {400, 500, 400, 500};

    // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::HigherButton, data->spriteBuffer)->texture, NULL, &higherButton_pos);
        
    // // test draw lowerButton
    // int lowerButton_x = 400;
    // int lowerButton_y = 300;
    // SDL_FRect lowerButton_pos {400, 300, 400, 300};

    // SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::LowerButton, data->spriteBuffer)->texture, NULL, &lowerButton_pos);

    DEV::Draw(data, renderer);
    SDL_RenderPresent(renderer);
  }

  void OnQuit(SDL_Renderer* renderer){
    SDL_DestroyRenderer(renderer);
  }

}
