#include "game.h"
#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_oldnames.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include "audioSystem.h"
#include "button.h"
#include "dev_gui.h"
#include "effects.h"
#include "fontLibrary.h"
#include "gameState.h"
#include "panelControl.h"
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "input.h"
#include "spriteLibrary.h"
#include "card.h"
#include "panel.h"
#include "shop.h"
#include "convertControl.h"
#include <emmintrin.h>
#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
using namespace std;
using namespace Memory;

void StartCardReveal(GameData* data){
    GamePanel* g = &data->mainPanel->gamePanel;
    // Startar där korthögen ligger i förhållande till kortets viloplats
    data->cardFlip.startOffsetX = g->covererd_card_icon_rect.x - g->open_card_icon_rect.x;
    data->cardFlip.startOffsetY = g->covererd_card_icon_rect.y - g->open_card_icon_rect.y;
    PlayRevealFlip(&data->cardFlip);
}

extern "C" {

  void SetUpBoilerplate(GameData* data, SDL_Window* window, SDL_Renderer* renderer){
    data->mainPanel = new MainPanel();
    DEV::Initialize(window, renderer);
    InitializeAudioSystem(&data->audio, data->arena_main);
    AssetManagement::LoadAllSFX(&data->audio);
    AssetManagement::LoadAllSprites(data->spriteBuffer, renderer);
    AssetManagement::LoadFont(renderer, "assets/fonts/ByteBounce.ttf", &data->font, 48);
    InitializeLayout(data->mainPanel, data);
    data->imGui_context = ImGui::GetCurrentContext();

    SDL_Texture* blackfade = GetSprite(SPRITE_ID::black_1x1, data->spriteBuffer)->texture;
    SDL_SetTextureBlendMode(blackfade, SDL_BLENDMODE_BLEND);
    // PlaySong(SONG_ID::THEME); // just muted for my sanity
  }
  
  void Initialize(GameData* data, SDL_Window* window, SDL_Renderer* renderer){
    SetUpBoilerplate(data, window, renderer);
    //StartCardReveal(data);


    // Initialize Buttons
    SetupButton(&data->buttons[0], ButtonType::HIGHER, data->spriteBuffer, SDL_FRect{1750, 540, 300, 120}, Alignment::Centered, nullptr, "");
    SetupButton(&data->buttons[1], ButtonType::LOWER, data->spriteBuffer, SDL_FRect{1750, 660, 300, 120}, Alignment::Centered, nullptr, "");
    data->buttonCount = 2;
    data->prevMouseDown = false;    //start value
    data->higherOrLower = 0;        //start value
    data->pendingGuess = 0;
    data->jackpotTimer = 0;     //EFFECTS
    data->converter.SetRate(100);   //Växlingskurs, 1 Lucky mot 100 scrip
    ResetConversion(data);
    for(int i = 0; i < GameData::MAX_PARTICLES; i++) data->particles[i].active = false;    //EFFECTS


  data->equalCardBonus = 1;
  data->luckyTokenAmount = 1;
  data->quotaOfTokensRequiredToWin = 200;
  data->scripAmount = 1000;  
  data->scripAmountBetted = 25;
  data->roundIndex = 0;
  data->drawTheCorrectCardOnScreen = 0;
  data->drawThePreviousCardOnScreen = 0;
  data->threeCorrectGuessesInARow = 0;

  //FLIPP
  ResetFlip(&data->cardFlip);
  //PlayRevealFlip(&data->cardFlip); //Kort flippar in vid start
    StartCardReveal(data);

  for (int i = 0; i < data->DECK_SIZE; ++i){
  // Card* card = &data->cards[i];

  data->cards[i].suit = i % 4 + 1;
  data->cards[i].rank = i % 13 + 1; 
  data->cards[i].has_been_played = false;
  data->cards[i].isAce = false;

  if (data->cards[i].rank == 1)
  {
      data->cards[i].isAce = true;
  }

  // card[i].suit = i % 4 + 1; // 4 suits
  // card[i].rank = i % 13 + 1; // 13 values
  // card[i].has_been_played = false;

  // std::cout << "New Card";
  // std::cout << "\n";
  // std::cout << card[i].suit;
  // std::cout << "\n";
  // std::cout << "\n";
  // std::cout << card[i].rank;
  // std::cout << "\n";
  // std::cout << "\n";
  // std::cout << card[i].has_been_played;
  // std::cout << "\n";
  // std::cout << "\n";
};


    // To obtain a time-based seed
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();;

    int n = sizeof(data->cards) / sizeof(data->cards[0]);

    // Shuffling our array
    shuffle(data->cards, data->cards + n,
            default_random_engine(seed));

    // Printing our array
    for (int i = 0; i < n; ++i)
        std::cout << data->cards[i].rank << " ";
    std::cout << std::endl;
    std::cout << "\n";
   // std::cout << data->cards[51].rank;

   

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

void OnLevelCleared(GameData* data){
    data->levelIndex++;
    data->roundIndex = 0;
    data->luckyTokenAmount = 0;
    data->scripAmount = 100;
    data->quotaOfTokensRequiredToWin += 5;
    ShuffleDeck(data);
    PlayRevealFlip(&data->cardFlip);   // första kortet på nya nivån flippar in
    ShopOnLevelCleared(data);          // räknar nivån och öppnar butiken var tredje gång
}

  void Update(GameData* data, float dt){
    EditorData* editorData = &data->editor_data;

//TEST
    if(KeyPressed(&data->input, SDL_SCANCODE_B)) OpenShop(data);               // öppnar butiken direkt
    if(KeyPressed(&data->input, SDL_SCANCODE_N)) OnLevelCleared(data);         // simulerar en klarad nivå


    //EFFECTS
    UpdateParticles(data, dt);
    if(data->jackpotTimer > 0) data->jackpotTimer -= dt;

    //FLIP
    UpdateFlip(&data->cardFlip, dt);

     // mouse position
         float mx, my;
         SDL_MouseButtonFlags flags = SDL_GetMouseState(&mx, &my);

         bool mouseDown          = (flags & SDL_BUTTON_LMASK) !=0;
         bool mousePressedNow    = mouseDown && !data->prevMouseDown;
         bool mouseReleasedNow   = !mouseDown && data->prevMouseDown;
         data->prevMouseDown     = mouseDown;   //spara till nästa frame



        for(int i = 0; i<data->buttonCount; i++){
        UpdateButton(&data->buttons[i], data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
        }

    UpdatePanelButtons(data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
    UpdatePanelValues(data);

    if (data->roundIndex < 51)
    {
        if (data->scripAmount > 0 || data->luckyTokenAmount > data->quotaOfTokensRequiredToWin)
        {
         int currentlyShownCardRank = data->cards[data->roundIndex].rank;
         int pickedCardRank = data->cards[data->roundIndex + 1].rank; // will crash if deck does not contain any cards!

        // bool playerPressedUp = KeyPressed(&data->input, SDL_SCANCODE_UP);
        // bool playerPressedDown = KeyPressed(&data->input, SDL_SCANCODE_DOWN);

        // bool playerPressedUp = data->buttons[0].is_active;
        // bool playerPressedDown = MouseReleased(&data->input, SDL_MOUSEBUTTONDOWN);




         // mouse position
         float mx, my;
         SDL_MouseButtonFlags flags = SDL_GetMouseState(&mx, &my);

         bool mouseDown          = (flags & SDL_BUTTON_LMASK) !=0;
         bool mousePressedNow    = mouseDown && !data->prevMouseDown;
         bool mouseReleasedNow   = !mouseDown && data->prevMouseDown;
         data->prevMouseDown     = mouseDown;

         //FLIP
         UpdateFlip(&data->cardFlip, dt);

         //UPDATE PANEL BUTTONS

        for(int i = 0; i<data->buttonCount; i++)
        {
            UpdateButton(&data->buttons[i], data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
        }
        // Update the six pay-off buttons stored directly in SidePanel.
        if (data->mainPanel && data->mainPanel->is_active) {
            //UpdateButton(&sidePanel->pay_off_1, data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
            //UpdateButton(&sidePanel->pay_off_2, data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
            //UpdateButton(&sidePanel->pay_off_3, data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
            //UpdateButton(&sidePanel->pay_off_4, data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
            //UpdateButton(&sidePanel->pay_off_5, data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
            //UpdateButton(&sidePanel->pay_off_6, data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);

            SidePanel* side = &data->mainPanel->sidePanel;
            if (side->is_active)
                {
                    Button* sidePanelButtons[] = {
                        &side->pay_off_1,
                        &side->pay_off_2,
                        &side->pay_off_3,
                        &side->pay_off_4,
                        &side->pay_off_5,
                        &side->pay_off_6,
                        &side->lucky_token_up,
                        &side->lucky_token_down,
                        &side->scrip_up,
                        &side->scrip_down,
                        &side->convert,
                    };
                for (Button* button : sidePanelButtons){
                    UpdateButton(button, data, mx, my, mouseDown,
                                mousePressedNow, mouseReleasedNow);
                    }
                }

                ValueBox* quota_boxes[] = {
                    &side-> quota_int_1,
                    &side-> quota_int_2,
                    &side-> quota_int_3,
                    &side-> quota_int_4,
                    &side-> quota_int_5,
                };

                SetValueBoxDigits(data->quotaOfTokensRequiredToWin, quota_boxes, 5);

            }

            GamePanel* game = &data->mainPanel->gamePanel;

            if (game->is_active)
            {
                Button* gamePanelButtons[] = {
                    &game->higher_button,
                    &game->lower_button,
                };

                for (Button* button : gamePanelButtons)
                {
                    UpdateButton(button, data, mx, my, mouseDown,
                                mousePressedNow, mouseReleasedNow);
                }
            }

            BetPanel* bet = &data->mainPanel->betPanel;

            if (bet->is_active)
            {
                Button* betPanelButtons[] = {
                    &bet->bet_scrip_button,
                    &bet->reset_bet_button,
                    &bet->value_1_button,
                    &bet->value_2_button,
                    &bet->value_3_button,
                    &bet->value_4_button,
                };

                for (Button* button : betPanelButtons)
                {
                    UpdateButton(button, data, mx, my, mouseDown,
                                mousePressedNow, mouseReleasedNow);
                }

                ValueBox* total_bet[] = {
                    &bet->bet_int_1,
                    &bet->bet_int_2,
                    &bet->bet_int_3,
                    &bet->bet_int_4,
                    &bet->bet_int_5,
                };

                SetValueBoxDigits(data->scripAmountBetted, total_bet, 5);

            }


//DELETE
        if(mousePressedNow)
            std::cout << "mus " << mx << "," << my
                      << " | knapp0 x=" << data->buttons[0].rect.x << " y=" << data->buttons[0].rect.y
                      << " w=" << data->buttons[0].rect.w << " h=" << data->buttons[0].rect.h
                      << " aktiv=" << data->buttons[0].is_active
                      << " state=" << (int)data->buttons[0].state
                      << " antal=" << data->buttonCount << std::endl;



        Button* b1 = &data->buttons[0];
        Button* b2 = &data->buttons[1];




         bool playerPressedUp   = KeyPressed(&data->input, SDL_SCANCODE_UP)   || data->pendingGuess == 1;
         bool playerPressedDown = KeyPressed(&data->input, SDL_SCANCODE_DOWN) || data->pendingGuess == 2;
         data->pendingGuess = 0;   // gissningen är konsumerad, så den inte räknas två gånger


         bool pickedCardRankIsHigher = pickedCardRank > currentlyShownCardRank;
         bool pickedCardRankIsLower = pickedCardRank < currentlyShownCardRank;

         if (playerPressedUp == true && playerPressedDown == true)
         {
             playerPressedUp = true;
             playerPressedDown = false;
         }

         if(playerPressedUp == true || playerPressedDown == true)
         {
            if (playerPressedUp == true && (pickedCardRankIsHigher == true || data->cards[data->roundIndex + 1].isAce == true) && pickedCardRank != currentlyShownCardRank)
            {
                // Player guessed right!

                data->luckyTokenAmount++;
                data->scripAmount += (data->scripAmountBetted * data->equalCardBonus);

                //EFFECTS
                SpawnBurst(data, 1275, 275, 40);   // explosion från kortets mitt (card_pos = {1125, 75, 300, 400})
                if(data->equalCardBonus == 2){      // två lika kort i rad, sedan rätt gissning
                    data->jackpotTimer = 2.0f;      // JACKPOTT blinkar i 2 sekunder
                    SpawnBurst(data, 960, 500, 80); // extra stor explosion
                    }


                data->equalCardBonus = 1;

                //data->higherOrLower = 72;
                data->higherOrLower = (int)SPRITE_ID::Higher; 
            }
            if (playerPressedUp == true && (pickedCardRankIsHigher == false && data->cards[data->roundIndex + 1].isAce == false) && pickedCardRank != currentlyShownCardRank)
            {
                // Player guessed wrong!

                data->scripAmount -= data->scripAmountBetted;
                data->scripAmount -= (data->scripAmountBetted * data->equalCardBonus);  //Why two minus scrip?

                data->equalCardBonus = 1;

                //data->higherOrLower = 74;
                data->higherOrLower = (int)SPRITE_ID::PlayerGuessedWrong;
            }
            else if (playerPressedDown == true && (pickedCardRankIsLower == true || data->cards[data->roundIndex].isAce == true) && pickedCardRank != currentlyShownCardRank)
            {
                // Player guessed right!

                data->luckyTokenAmount++;
                data->scripAmount += (data->scripAmountBetted * data->equalCardBonus);

                //EFFECTS
                 SpawnBurst(data, 1275, 275, 40);   // explosion från kortets mitt (card_pos = {1125, 75, 300, 400})
                if(data->equalCardBonus == 2){      // två lika kort i rad, sedan rätt gissning
                    data->jackpotTimer = 2.0f;      // JACKPOTT blinkar i 2 sekunder
                    SpawnBurst(data, 960, 500, 80); // extra stor explosion
                }


                data->equalCardBonus = 1;

                //data->higherOrLower = 73;
                data->higherOrLower = (int)SPRITE_ID::Lower; 
            }
            else if (playerPressedDown == true && (pickedCardRankIsLower == false && data->cards[data->roundIndex].isAce == false) && pickedCardRank != currentlyShownCardRank)
            {
                // Player guessed wrong!

                data->scripAmount -= data->scripAmountBetted;
                data->scripAmount -= (data->scripAmountBetted * data->equalCardBonus);  //Why two minus scrip?

                data->equalCardBonus = 1;

                //data->higherOrLower = 74;
                data->higherOrLower = (int)SPRITE_ID::PlayerGuessedWrong;
            }
            else if (pickedCardRank == currentlyShownCardRank)
            {
                    data->equalCardBonus = 2; // Player gets a bonus on their next guess if they get 2 cards of the same rank in a row.

                    //data->higherOrLower = 75;
                    data->higherOrLower = (int)SPRITE_ID::BothCardsWereEqual;
                }
                data->roundIndex++;

    if(data->timeToGoToTheShop == false && data->luckyTokenAmount >= data->quotaOfTokensRequiredToWin){
        OnLevelCleared(data);
    }

//TEST
    std::cout << "roundIndex=" << data->roundIndex << " rank=" << data->cards[data->roundIndex].rank << std::endl;

                //FLIPP
                PlayRevealFlip(&data->cardFlip);    //Nytt kort baksida till framsida
            }  
        }
    }

    if(data->timeToGoToTheShop){
        data->pendingGuess = 0;   // inga gissningar medan butiken är öppen
    }
   
data->pendingGuess = 0; //Stops buttons from working when game over.
         
        

       

       



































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
    SDL_FRect card_pos {1125, 75, 300, 400};
    SDL_FRect card_pos2 {1200, 40, 500, 500};
    //SDL_FRect card_pos4 {0, 0, 1920, 1080};
    SDL_FRect card_pos5 {0, 0, 1920, 1080};
    SDL_FRect card_pos6 {0, 0, 1920, 1080};
    
 for(int i = 0; i < data->buttonCount; i++){
        if(!data->buttons[i].is_active) continue;
        RenderButton(&data->buttons[i], true, renderer);   // true = full ljusstyrka, false = lite mörkare (230/255)
    }

/*
// Right Button pic at the right time
    for(int i = 0; i < data->buttonCount; i++){
        Button* b = &data->buttons[i];
        Sprite* s = b->sprite;

int cols = (s->sprite_count_x < 1) ? 1 : s->sprite_count_x; //I think this is for how many sprites

        float frameW = s->width / (float)cols;      //width of one column/button
        int frame = (cols > 1) ? (int)b->state : 0; //Wich "frame" are currently showing.

 SDL_FRect src { frameW * (int)b->state, 0, frameW, (float)s->height };
        SDL_RenderTexture(renderer, s->texture, &src, &b->rect);        //Where and how big button
    }
*/





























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



   
    //SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::layoutTest), data->spriteBuffer)->texture, NULL, &card_pos4);

RenderMainPanel(data->mainPanel, renderer, data, &data->font, &data->camera);

    //FLIPP SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->drawTheCorrectCardOnScreen + 1), data->spriteBuffer)->texture, NULL, &card_pos);
    SDL_Texture* backTex  = GetSprite(SPRITE_ID::Back, data->spriteBuffer)->texture;
    SDL_Texture* frontTex = GetSprite((SPRITE_ID)(data->drawTheCorrectCardOnScreen + 1), data->spriteBuffer)->texture;
    //DrawFlip(&data->cardFlip, renderer, backTex, frontTex, card_pos);
    DrawFlip(&data->cardFlip, renderer, backTex, frontTex, data->mainPanel->gamePanel.open_card_icon_rect);



   // if (data->roundIndex > 0)
   // {
   //    SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->drawTheCorrectCardOnScreen + 1), data->spriteBuffer)->texture, NULL, &card_pos3);
   
   //    // Jag måste kolla var någonstans den är i Arrayen
   // }
    //SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->higherOrLower), data->spriteBuffer)->texture, NULL, &card_pos2);

if(data->higherOrLower != 0)
        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->higherOrLower), data->spriteBuffer)->texture, NULL, &data->mainPanel->gamePanel.result_rect);


    //EFFECTS
    DrawParticles(data, renderer);
        if(data->jackpotTimer > 0 && fmodf(data->jackpotTimer, 0.3f) > 0.15f){
            SDL_FRect jackpotPos {560, 400, 800, 200};
            SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Jackpot, data->spriteBuffer)->texture, NULL, &jackpotPos);
        }


    if (data->scripAmount <= 0 || data->roundIndex == 51)
    {
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::GameOverScreen), data->spriteBuffer)->texture, NULL, &card_pos5); 
    }
    if (data->luckyTokenAmount >= data->quotaOfTokensRequiredToWin)
    {
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::VictoryScreen), data->spriteBuffer)->texture, NULL, &card_pos6); 
    }
    

    
    for(int i = 0; i<data->buttonCount; i++){
        Button* b = &data-> buttons[i];
        if(!b->is_active) continue;

        Sprite* s = b->sprite;
        int cols = (s->sprite_count_x < 1) ? 1 : s->sprite_count_x;   // antal rutor i bredd, minst 1
        float frameW = s->width / (float)cols;                         // bredd på en ruta
        int frame = (cols > 1) ? (int)b->state : 0;                    // 0 idle, 1 over, 2 pressed

        SDL_FRect src { frameW * frame, 0, frameW, (float)s->height }; // frame, inte (int)b->state
        SDL_RenderTexture(renderer, s->texture, &src, &b->rect);
    }


    DEV::Draw(data, renderer);
    SDL_RenderPresent(renderer);

/*Dead code:

    // Right Button pic at the right time
    for(int i = 0; i < data->buttonCount; i++){
        Button* b = &data->buttons[i];
        Sprite* s = b->sprite;

int cols = (s->sprite_count_x < 1) ? 1 : s->sprite_count_x; //I think this is for how many sprites

        float frameW = s->width / (float)cols;      //width of one column/button
        int frame = (cols > 1) ? (int)b->state : 0; //Wich "frame" are currently showing.

 SDL_FRect src { frameW * (int)b->state, 0, frameW, (float)s->height };
        SDL_RenderTexture(renderer, s->texture, &src, &b->rect);        //Where and how big button
    }


    if (data->scripAmount == 0 || data->roundIndex == 51)
    {
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::GameOverScreen), data->spriteBuffer)->texture, NULL, &card_pos5); 
    }
    if (data->luckyTokenAmount == data->quotaOfTokensRequiredToWin)
    {
       SDL_RenderTexture(renderer, GetSprite((SPRITE_ID::VictoryScreen), data->spriteBuffer)->texture, NULL, &card_pos6); 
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

Dead code*/
  }



  void OnQuit(SDL_Renderer* renderer){
    SDL_DestroyRenderer(renderer);
  }

}
