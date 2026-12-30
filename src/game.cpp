// game.cpp
#include "game.h"
#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_mouse.h"
#include "SDL3/SDL_oldnames.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_scancode.h"
#include "audioSystem.h"
#include "button.h"
#include "card.h"
#include "cardRules.h"
#include "convertControl.h"
#include "dev_gui.h"
#include "effects.h"
#include "fontLibrary.h"
#include "gameState.h"
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "input.h"
#include "panel.h"
#include "panelControl.h"
#include "perkEffects.h"
#include "rendering.h"
#include "spriteLibrary.h"
#include "shop.h"
#include <emmintrin.h>
#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
using namespace std;
using namespace Memory;

static const int HANDS_PER_LEVEL  = 3;    // händer per bana
static const int START_SCRIP      = 100;  // scrip vid start av varje bana
static const int TOKENS_PER_LEVEL = 10;   // lucky tokens att handla för efter varje klarad bana
static const float ROUND_BANNER_SECONDS = 2.0f;    // hur länge rundtexten visas
static const float ROUND_BANNER_FADE    = 0.5f;    // så länge tonas den ut i slutet

static const float PHASE_HINT_X     = 960.0f;   // mitten av texten, x
static const float PHASE_HINT_Y     = 540.0f;   // mitten av texten, y. Justera efter din layout
static const float PHASE_HINT_SCALE = 1.0f;     // storlek på texten
static const float PLAY_HINT_SECONDS = 2.0f;    // hur länge "Play a card" visas
static const float PLAY_HINT_FADE    = 0.5f;    // så länge tonas den ut i slutet
static const float LEVEL_RESULT_SECONDS = 2.5f;   // hur länge YouWin/YouLoose visas
static const float LEVEL_RESULT_FADE    = 0.5f;   // så länge tonas texten ut i slutet
static const float HAND_END_PAUSE_SECONDS = 2.0f;   // paus efter handens sista stick, så texten hinner läsas
static const float RESULT_TEXT_SCALE      = 0.6f;   // storlek på YouWin/YouLoose, justera efter kortens storlek
static const float TRICK_PAUSE_SECONDS = 2.0f;
static const float NEXT_HAND_DELAY_SECONDS = 0.8f;   // paus efter att sista sticket landat, innan nästa hand delas ut

static int ScripGoalForLevel(int level){  // bana 1 = 300, bana 2 = 500, bana 3 = 700 ...
    return 300 + 200 * (level - 1);
}

static const float INTRO_SECONDS = 3.0f;      // hur länge introt visas om man inte hoppar över det

static void SetPhase(GameData* data, GamePhase phase){
    
    data->phase = phase;
    data->phaseTimer = 0.0f;                  // sekunder sedan fasen började
}


/*
void StartCardReveal(GameData* data){
    GamePanel* g = &data->mainPanel->gamePanel;
    // Startar där korthögen ligger i förhållande till kortets viloplats
    data->cardFlip.startOffsetX = g->covererd_card_icon_rect.x - g->open_card_icon_rect.x;
    data->cardFlip.startOffsetY = g->covererd_card_icon_rect.y - g->open_card_icon_rect.y;
    PlayRevealFlip(&data->cardFlip);
}

void OnCorrectGuess(GameData* data, const Card& card){
*/

void OnCorrectGuess(GameData* data, const Card& card){
    data->tricksWon++;
    data->threeCorrectGuessesInARow++;

    SDL_FRect r = data->mainPanel->player_show_rect;          // ditt utspelade kort
    SpawnBurst(data, r.x + r.w / 2.0f, r.y + r.h / 2.0f, 40); // explosion från kortets mitt
    PerksOnCorrectGuess(data, 0, card);                       // perkbonus samlas till slutet av handen
}

void OnInCorrectGuess(GameData* data){
    data->threeCorrectGuessesInARow = 0;
    PerksOnIncorrectGuess(data);
}


extern "C" {

  void SetUpBoilerplate(GameData* data, SDL_Window* window, SDL_Renderer* renderer){
    data->mainPanel = new MainPanel();
    DEV::Initialize(window, renderer);
    InitializeAudioSystem(&data->audio, data->arena_main);
    AssetManagement::LoadAllSFX(&data->audio);
    AssetManagement::LoadAllSprites(data->spriteBuffer, renderer);
    AssetManagement::LoadFont(renderer, "assets/fonts/Bernard MT Condensed Regular.ttf", &data->font, 48);
    AssetManagement::LoadFont(renderer, "assets/fonts/ByteBounce.ttf", &data->menuFont, 48);
    InitializeLayout(data->mainPanel, data);
    data->imGui_context = ImGui::GetCurrentContext();

    SDL_Texture* blackfade = GetSprite(SPRITE_ID::black_1x1, data->spriteBuffer)->texture;
    SDL_SetTextureBlendMode(blackfade, SDL_BLENDMODE_BLEND);
    // PlaySong(SONG_ID::THEME); // just muted for my sanity
  }
  
  


  void Initialize(GameData* data, SDL_Window* window, SDL_Renderer* renderer){
    
    SetUpBoilerplate(data, window, renderer);

    InitBetSlider(data, SDL_FRect{162, 255, 190, 3});   // plats och storlek på slider, flytta efter layouten



    data->buttonCount = 0;
    data->prevMouseDown = false;    //start value
    data->higherOrLower = 0;        //start value
    data->pendingGuess = 0;
    data->trickPauseTimer = 0.0f;
    data->roundBannerTimer = 0.0f;
    data->playHintTimer = 0.0f;
    data->levelResult = 0;
    data->levelResultTimer = 0.0f;
    data->jackpotTimer = 0;     //EFFECTS
    for(int i = 0; i < GameData::MAX_PARTICLES; i++) data->particles[i].active = false;    //EFFECTS


  data->equalCardBonus = 1;
  data->luckyTokenAmount = 0;                  // tokens kommer från avklarade banor

  data->scripAmount = START_SCRIP;
  data->scripAmountBetted = 25;
  data->roundIndex = 0;
  //data->drawTheCorrectCardOnScreen = 0;
  //data->drawThePreviousCardOnScreen = 0;
  data->threeCorrectGuessesInARow = 0;
  data->levelIndex = 1;
  SetPhase(data, GamePhase::INTRO);           // spelet startar i introt
  data->gameplayPhase = GameplayPhase::DISCARD;
  data->handsPlayedThisLevel = 0;
  data->scripGoal = ScripGoalForLevel(data->levelIndex);
  InitShop(data);




  //FLIPP
  ResetFlip(&data->cardFlip);
  //PlayRevealFlip(&data->cardFlip); //Kort flippar in vid start
//    StartCardReveal(data);

//HÄR FÅR KORTEN RÄTT SPRITE
    int k = 0;                                     // plats i leken, 0 till 51
    for(int r = 0; r < 13; ++r){                   // r = 0 är ess, 1 till 12 är 2 till kung
        for(int s = 1; s <= 4; ++s){               // färg 1 till 4
            Card& c = data->cards[k];
            c.rank = (r == 0) ? 14 : r + 1;        // ess räknas högst
            c.suit = s;
            c.has_been_played = false;
            c.isAce = (r == 0);
            c.cardImageNumber = (int)SPRITE_ID::Ace_of_club + k;
            k++;
        }
    }

    for (int i = 0; i < data->DECK_SIZE; ++i)
    {
        if (data->cards[i].rank >= 11 && data->cards[i].rank < 14)
        {
            data->cards[i].isFaceCard = true;
        }
        if (data->cards[i].rank == 7)
        {
            data->cards[i].is7Card = true;
        }
    }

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

    
    data->opponentCountNext = 1;     // starta med en motståndare
    data->deckIndex = 0;   // nästa kort att dra ur leken

    data->deckRect = data->mainPanel->deckBox.deck_inactive_rect;
    data->dealing = false;
    data->discardRect = data->mainPanel->deckBox.deck_inactive_rect;

    ResetPerkEffects(data);
   
    DealHands(data);       // fem kort var till spelaren och motståndaren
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

// Startar en ny bana: scrip nollställs till 100, ny lek och ny hand.
static void StartLevel(GameData* data){
    data->handsPlayedThisLevel = 0;
    data->scripAmount = START_SCRIP;
    if(data->scripAmountBetted > data->scripAmount) data->scripAmountBetted = data->scripAmount;
    data->scripGoal = ScripGoalForLevel(data->levelIndex);
    SetPhase(data, GamePhase::GAMEPLAY);       // INTE intro: det är här spelet startar efter menyn
    data->roundBannerTimer = ROUND_BANNER_SECONDS;      // visa vilken runda det är
    ShuffleDeck(data);
    data->deckIndex = 0;
    data->trickPauseTimer = 0.0f;
    data->playHintTimer = 0.0f;
    DealHands(data);
}

// Banan klarad: butiken öppnas. Nästa bana startar när butiken stängs (se Update).
void OnLevelCleared(GameData* data){
    data->levelIndex++;
    data->luckyTokenAmount += TOKENS_PER_LEVEL;   // sparas om de inte används i butiken
    OpenShop(data);
}

static void GameOver(GameData* data){
    SetPhase(data, GamePhase::GAME_OVER);
}

// Anropas när sista stickets paus är slut och handen är betald.
static void OnHandFinished(GameData* data){
    data->handsPlayedThisLevel++;

    CollectLastTrick(data);                                              // sista sticket flyger ner i ruta 5

    bool outOfScrip  = (data->scripAmount <= 0);                         // slut på scrip: förlorat direkt
    bool lastHand    = (data->handsPlayedThisLevel >= HANDS_PER_LEVEL);  // sista handen på banan
    if(outOfScrip || lastHand){
        bool won = !outOfScrip && data->scripAmount >= data->scripGoal;
        data->levelResult = won ? 1 : 2;
        data->levelResultTimer = LEVEL_RESULT_SECONDS;
        return;
    }

    data->nextHandPending = true;                                        // UpdateGameplay blandar och delar ut när korten landat
    data->nextHandTimer   = NEXT_HAND_DELAY_SECONDS;
}

// Börjar om från bana 1. Perks nollställs och butiken startas om.
static void RestartGame(GameData* data){

    InitShop(data);                      // nollställer alla perks och butiken
    data->timeToGoToTheShop = false;
    data->levelIndex = 1;
    data->luckyTokenAmount = 0;
    StartLevel(data);
}




void ApplyTrickOutcome(GameData* data, const TrickOutcome& t){
    switch(t.result){
        case TrickResult::PLAYER_WINS:
            OnCorrectGuess(data, t.playerCard);
            PlaySFX(SFX_ID::TRICK_WON, 1.0f);
            //data->higherOrLower = (int)SPRITE_ID::Higher;
            break;
        case TrickResult::OPPONENT_WINS:
            OnInCorrectGuess(data);
            PlaySFX(SFX_ID::TRICK_LOOSE, 1.0f);
            //data->higherOrLower = (int)SPRITE_ID::PlayerGuessedWrong;
            break;
        case TrickResult::TIE:
            data->equalCardBonus = 2;                         // bonus på nästa vinst, som förut
            //data->higherOrLower = (int)SPRITE_ID::BothCardsWereEqual;
            break;
        default:
            return;
    }

    PerksOnCardPlayed(data, t.playerCard);

    data->lastTrickWon = (t.result == TrickResult::PLAYER_WINS);
    if(HandsAreEmpty(data)) SettleHand(data);          // sista sticket: betala ut handen
}







  // ---------- Update per fas ----------

  static void UpdateIntro(GameData* data, bool mousePressedNow){
    bool skip = KeyPressed(&data->input, SDL_SCANCODE_RETURN) || KeyPressed(&data->input, SDL_SCANCODE_SPACE) || mousePressedNow;
    if(skip || data->phaseTimer > INTRO_SECONDS) SetPhase(data, GamePhase::MENU);
  }

  static void UpdateMenu(GameData* data){

    // game.cpp (i UpdateMenu, före if-satsen)
    if(KeyPressed(&data->input, SDL_SCANCODE_RETURN)) std::cout << "Enter i menyn" << std::endl;

    if(KeyPressed(&data->input, SDL_SCANCODE_RETURN)) RestartGame(data);   // Enter startar nytt spel (Esc stänger spelet)
  }

  // Gäller både GAME_OVER och VICTORY
  static void UpdateEndScreen(GameData* data){
    if(KeyPressed(&data->input, SDL_SCANCODE_R))      RestartGame(data);                 // R börjar om direkt
    if(KeyPressed(&data->input, SDL_SCANCODE_RETURN)) SetPhase(data, GamePhase::MENU);   // Enter tillbaka till menyn
  }

  static void UpdateGameplay(GameData* data, float dt, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow){
    if(data->roundBannerTimer > 0.0f) data->roundBannerTimer -= dt;
    GameplayPhase newPhase = GetGameplayPhase(data);
    if(newPhase == GameplayPhase::PLAY && data->gameplayPhase != GameplayPhase::PLAY) data->playHintTimer = PLAY_HINT_SECONDS;
    data->gameplayPhase = newPhase;
    if(data->playHintTimer > 0.0f) data->playHintTimer -= dt;

    UpdateCardAnimations(data, dt);
    UpdateDeckPile(data, dt);
    UpdatePerkEffects(data, dt);

        // Banan är slut: visa resultatet en stund, sedan butik eller game over
    if(data->levelResult != 0){
        UpdatePanelValues(data);
        data->levelResultTimer -= dt;
        if(data->levelResultTimer <= 0.0f){
            bool won = (data->levelResult == 1);
            data->levelResult = 0;
            data->levelResultTimer = 0.0f;
            if(won) OnLevelCleared(data);
            else    GameOver(data);
        }
        return;                                      // ingen inmatning medan resultatet visas
    }


//TEST
#ifdef _DEBUG   // TEST-TOOLS
    if(KeyPressed(&data->input, SDL_SCANCODE_B)) OpenShop(data);               // öppnar butiken direkt
    if(KeyPressed(&data->input, SDL_SCANCODE_N)) OnLevelCleared(data);         // simulerar en klarad nivå
#endif

    if(data->timeToGoToTheShop == false){
        for(int i = 0; i < data->buttonCount; i++){
            UpdateButton(&data->buttons[i], data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
        }
    }

    UpdatePanelButtons(data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
    if(!data->betLocked) UpdateBetSlider(data, mx, my, mouseDown, mousePressedNow, mouseReleasedNow);
    UpdatePanelValues(data);
    bool shopWasOpen = data->timeToGoToTheShop;
    UpdateShop(data);
    if(shopWasOpen && !data->timeToGoToTheShop) StartLevel(data);   // butiken har just stängts: ny bana

    // Insatsen läggs med place_bet (Enter fungerar också, för test)
    Button* placeBet = &data->mainPanel->tokenBox.place_bet;
    if(!data->timeToGoToTheShop && mouseReleasedNow && IsHoveredOver(placeBet, mx, my)) PlaceBet(data);
    if(!data->timeToGoToTheShop && KeyPressed(&data->input, SDL_SCANCODE_RETURN)) PlaceBet(data);

    // Duellen: tangent 1-5 eller klick väljer kort, P spelar, D kastar
    if(!shopWasOpen && data->timeToGoToTheShop == false && data->phase == GamePhase::GAMEPLAY){
        if(data->trickPauseTimer > 0.0f){
            // Paus efter ett stick: ingen inmatning, korten ligger kvar så man ser vem som spelade vad
            data->trickPauseTimer -= dt;
            if(data->trickPauseTimer <= 0.0f){
                data->trickPauseTimer = 0.0f;
                if(HandsAreEmpty(data)) OnHandFinished(data);
                else                    ClearTable(data);      // bordet rensas, motståndarens ledarkort läggs ut
            }
        }

        else if(data->nextHandPending){
        if(!CardsAreMoving(data)){
            data->nextHandTimer -= dt;                                   // byt dt mot det din deltatid heter
            if(data->nextHandTimer <= 0.0f){
                data->nextHandPending = false;
                ShuffleDeck(data);                                       // ny blandning inför nästa hand
                data->deckIndex = 0;
                DealHands(data);
            }
        }
    }

        
        else if(!CardsAreMoving(data)){
            int tricksBefore = data->tricksPlayed;
            TrickOutcome outcome = HandleCardInput(data, mx, my, mousePressedNow);
            ApplyTrickOutcome(data, outcome);
            if(data->tricksPlayed != tricksBefore) data->trickPauseTimer = HandsAreEmpty(data) ? HAND_END_PAUSE_SECONDS : TRICK_PAUSE_SECONDS;
        }
    }
    data->pendingGuess = 0;   // den gamla gissningen används inte längre
  }

  void Update(GameData* data, float dt){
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

    data->phaseTimer += dt;

    switch(data->phase){
        case GamePhase::INTRO:     UpdateIntro(data, mousePressedNow); break;
        case GamePhase::MENU:      UpdateMenu(data); break;
        case GamePhase::GAMEPLAY:  UpdateGameplay(data, dt, mx, my, mouseDown, mousePressedNow, mouseReleasedNow); break;
        case GamePhase::SHOP:      break;   // butiken styrs än så länge av timeToGoToTheShop inne i GAMEPLAY
        case GamePhase::VICTORY:
        case GamePhase::GAME_OVER: UpdateEndScreen(data); break;
    }
  }

  // ---------- Draw per fas ----------

  static void DrawIntro(GameData* data, SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    RenderText(&data->font, "MISFORTUNE", renderer, nullptr, 960.0f, 450.0f, Alignment::Centered);
    if(fmodf(data->phaseTimer, 1.0f) < 0.6f){      // blinkande hjälptext
        RenderText(&data->font, "Press ENTER", renderer, nullptr, 960.0f, 600.0f, Alignment::Centered);
    }
  }

  static void DrawMenu(GameData* data, SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_FRect fullScreen {0, 0, 1920, 1080};
    SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::MenueScreen, data->spriteBuffer)->texture, NULL, &fullScreen);

    RenderText(&data->menuFont, "ENTER - Start game", renderer, nullptr, 960.0f, 500.0f, Alignment::Centered);
    RenderText(&data->menuFont, "ESC - Quit",         renderer, nullptr, 960.0f, 600.0f, Alignment::Centered);
  }


  static void DrawRoundBanner(GameData* data, SDL_Renderer* renderer){
    if(data->roundBannerTimer <= 0.0f) return;

    float alpha = data->roundBannerTimer / ROUND_BANNER_FADE;     // 1 tills de sista 0,5 sekunderna
    if(alpha > 1.0f) alpha = 1.0f;

    int level = data->levelIndex;
    if(level >= 1 && level <= 9){
        Sprite* s = GetSprite((SPRITE_ID)((int)SPRITE_ID::Level_1 + (level - 1)), data->spriteBuffer);
        float scale = 1.0f;                                       // ändra om bilden är för stor eller liten
        SDL_FRect r { 960.0f - s->width * scale / 2.0f, 540.0f - s->height * scale / 2.0f, s->width * scale, s->height * scale };
        SDL_SetTextureAlphaMod(s->texture, (Uint8)(255 * alpha));
        SDL_RenderTexture(renderer, s->texture, NULL, &r);
        SDL_SetTextureAlphaMod(s->texture, 255);                  // nollställ, texturen kan delas
    }
    else{
        char text[32];
        snprintf(text, sizeof(text), "Round %d", level);
        RenderText(&data->font, text, renderer, nullptr, 960.0f, 500.0f, Alignment::Centered);
    }
  }


  static void DrawPhaseHint(GameData* data, SDL_Renderer* renderer){
    if(data->timeToGoToTheShop || data->dealing || data->roundBannerTimer > 0.0f || data->trickPauseTimer > 0.0f) return;

    SPRITE_ID id;
    float alpha = 1.0f;
    switch(GetGameplayPhase(data)){
        case GameplayPhase::DISCARD: id = SPRITE_ID::DiscardCard; break;
        case GameplayPhase::BET:     id = SPRITE_ID::PlaceBet;    break;
        case GameplayPhase::PLAY:
            if(data->playHintTimer <= 0.0f) return;               // texten har tonat ut
            alpha = data->playHintTimer / PLAY_HINT_FADE;
            if(alpha > 1.0f) alpha = 1.0f;
            id = SPRITE_ID::PlayCard;
            break;
        default: return;                                          // RESOLVE: ingen text
    }

    Sprite* s = GetSprite(id, data->spriteBuffer);
    float w = s->width  * PHASE_HINT_SCALE;
    float h = s->height * PHASE_HINT_SCALE;
    SDL_FRect r { PHASE_HINT_X - w / 2.0f, PHASE_HINT_Y - h / 2.0f, w, h };
    SDL_SetTextureAlphaMod(s->texture, (Uint8)(255 * alpha));
    SDL_RenderTexture(renderer, s->texture, NULL, &r);
    SDL_SetTextureAlphaMod(s->texture, 255);                      // nollställ, texturen kan delas
  }


  // YouWin på ditt kort om du tog handens sista stick, annars YouLoose på vinnande motståndarens kort
  static void DrawHandResult(GameData* data, SDL_Renderer* renderer){
    if(!HandsAreEmpty(data)) return;                          // bara efter handens sista stick
    float t = (data->levelResult != 0) ? data->levelResultTimer : data->trickPauseTimer;
    if(t <= 0.0f) return;

    float alpha = t / LEVEL_RESULT_FADE;                      // 1 tills de sista 0,5 sekunderna
    if(alpha > 1.0f) alpha = 1.0f;

    bool playerWon = (data->lastTrickWinner < 0);
    SDL_FRect card = playerWon ? data->mainPanel->player_show_rect
                               : GetOpponentShowRect(data, data->lastTrickWinner);

    Sprite* s = GetSprite(playerWon ? SPRITE_ID::YouWin : SPRITE_ID::YouLoose, data->spriteBuffer);
    float w = s->width  * RESULT_TEXT_SCALE;
    float h = s->height * RESULT_TEXT_SCALE;
    SDL_FRect r { card.x + card.w / 2.0f - w / 2.0f, card.y + card.h / 2.0f - h / 2.0f, w, h };   // mitt på kortet
    SDL_SetTextureAlphaMod(s->texture, (Uint8)(255 * alpha));
    SDL_RenderTexture(renderer, s->texture, NULL, &r);
    SDL_SetTextureAlphaMod(s->texture, 255);                  // nollställ, texturen kan delas
  }



  static void DrawGameplay(GameData* data, SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, 155, 155, 155, 255);
    SDL_RenderClear(renderer);

    RenderMainPanel(data->mainPanel, data, renderer, &data->font, &data->camera);
    DrawHands(data, renderer);

    if(data->timeToGoToTheShop == false) DrawBetSlider(data, renderer);

    //if(data->higherOrLower != 0)
    //        SDL_RenderTexture(renderer, GetSprite((SPRITE_ID)(data->higherOrLower), data->spriteBuffer)->texture, NULL, &data->mainPanel->gamePanel.result_rect);

    //EFFECTS
    DrawParticles(data, renderer);
    if(data->jackpotTimer > 0 && fmodf(data->jackpotTimer, 0.3f) > 0.15f){
        SDL_FRect jackpotPos {560, 400, 800, 200};
        SDL_RenderTexture(renderer, GetSprite(SPRITE_ID::Jackpot, data->spriteBuffer)->texture, NULL, &jackpotPos);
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

    DrawRoundBanner(data, renderer);
    
    DrawPhaseHint(data, renderer);
    DrawHandResult(data, renderer);
    //DrawOwnedPerks(data, renderer);
    DrawShop(data, renderer);
    DrawPerkEffects(data, renderer);
    DrawTrinketTooltip(data, renderer);
  }

  static void DrawEndScreen(GameData* data, SDL_Renderer* renderer, SPRITE_ID screen){
    SDL_FRect fullScreen {0, 0, 1920, 1080};
    SDL_RenderTexture(renderer, GetSprite(screen, data->spriteBuffer)->texture, NULL, &fullScreen);
    RenderText(&data->font, "R - Restart     ENTER - Menu", renderer, nullptr, 960.0f, 980.0f, Alignment::Centered);
  }

  void Draw(GameData* data, SDL_Renderer* renderer){
    DEV::PreDraw(data->imGui_context);







    switch(data->phase){
        case GamePhase::INTRO:     DrawIntro(data, renderer); break;
        case GamePhase::MENU:      DrawMenu(data, renderer); break;
        case GamePhase::GAMEPLAY:
        case GamePhase::SHOP:      DrawGameplay(data, renderer); break;
        case GamePhase::VICTORY:   DrawGameplay(data, renderer); DrawEndScreen(data, renderer, SPRITE_ID::VictoryScreen); break;
        case GamePhase::GAME_OVER: DrawGameplay(data, renderer); DrawEndScreen(data, renderer, SPRITE_ID::GameOverScreen); break;
    }

    DEV::Draw(data, renderer);
    SDL_RenderPresent(renderer);
  }

  void OnQuit(SDL_Renderer* renderer){
    SDL_DestroyRenderer(renderer);
  }



}