#pragma once
#include "arena.h"
#include "audioSystem.h"
#include "bet.h"
#include "button.h"
#include "camera.h"
#include "card.h"
#include "cardFlip.h"
#include "converter.h"
#include "effects.h"
#include "fontLibrary.h"
#include "gamePhase.h"
#include "imgui/imgui_internal.h"
#include "input.h"
#include "perks.h"
#include "spriteLibrary.h"

//#include "shop.h"

struct MainPanel;

struct CardHand {
    Card cards[5];
};

struct EditorData{
  float* fps_buffer;
  int fps_buffer_count;
  int fps_buffer_index;
};

struct ScreenInfo{
  int monitor_width = 0;
  int monitor_height = 0;
  SDL_FRect viewport{};
  float scale = 1.0f;
};

static const int MAX_OPPONENTS = 3;

static const int MAX_FLYING_CARDS = 64;
static const int FLIGHT_TO_HAND    = 0;   // landar på en handplats (utdelning och ersättningskort), startar från dealer-högen
static const int FLIGHT_TO_DISCARD = 1;   // landar på discard-högen
static const int FLIGHT_TO_TABLE   = 2;   // landar på sin plats på bordet (utspelat kort)
static const int FLIGHT_TO_TRICK   = 3;   // landar i högen för ett vunnet/förlorat stick (nere till vänster)

struct FlyingCard {
    bool      active;
    int       kind;         // FLIGHT_TO_HAND / FLIGHT_TO_DISCARD / FLIGHT_TO_TABLE
    int       spriteID;
    SDL_FRect from;
    SDL_FRect to;
    float     delay;
    float     t;
    float     duration;
    float     angleFrom;    // vinkel vid start: 0, eller 90 för sidospelarnas hand
    float     angleTo;
    int       owner;        // -1 = spelaren, 0-2 = motståndare
    int       slot;         // handplats 0-4 (bara FLIGHT_TO_HAND), annars -1
};

struct GameData {
  EditorData editor_data;
  Input input;
  Sprite* spriteBuffer;
  AudioSystem audio;
  FontAtlas font;
  FontAtlas menuFont;
  bool running;
  Memory::Arena* arena_main;
  Memory::Arena* arena_images;
  Memory::Arena* arena_commands;
  Memory::Arena* arena_input;
  Memory::Arena* arena_scratch;
  Camera camera;
  ScreenInfo screen;
  MainPanel* mainPanel;
  ImGuiContext* imGui_context;
  const float* dt;  
  float* dt_scaler;



  static const int DECK_SIZE = 52;
  Card cards[DECK_SIZE];
  CardHand cpu1_hand;
  CardHand cpu2_hand;
  CardHand cpu3_hand;
  CardHand player_hand;
  int roundIndex;
  int levelIndex;
  int levelDifficultyModifier;
  int drawTheCorrectCardOnScreen;
  int drawThePreviousCardOnScreen;
  int higherOrLower;
  int scripAmount;
  int scripAmountBetted;
  int luckyTokenAmount;
  int quotaOfTokensRequiredToWin;
  int equalCardBonus;
  int threeCorrectGuessesInARow;

  // knappstuff
  bool prevMouseDown = false;         // var musknappen nedtryckt förra framen?
  static const int MAX_BUTTONS = 32;  //Max knappar
  Button buttons[MAX_BUTTONS];        //knapparna
  int buttonCount = 0;                //Hur många knappar används/ritas. Sätts sen i Initialize.
  int pendingGuess = 0;

  // effekter
  static const int MAX_PARTICLES = 512;   // NYTT: max antal partiklar på skärmen samtidigt
  Particle particles[MAX_PARTICLES];      // NYTT: själva partiklarna
  float jackpotTimer = 0;                 // NYTT: sekunder kvar som JACKPOTT-bilden visas. 0 = dold

  // flipp
  CardFlip cardFlip;                      // NYTT: flipp-animationen för kortet

  //Converterstuff
  Converter converter;
  int convertSellTokens = 0;
  int convertBuyTokens  = 0;


  //ShopStuff
  bool timeToGoToTheShop;
  int shopIndex;    // räknar klarade nivåer, vid 3 öppnas butiken

  static const int AMOUNT_OF_PERKS_IN_GAME = 12;
  static const int AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE = 3;
  Perks perksAvailableInShop[AMOUNT_OF_PERKS_IN_GAME];               // hela listan, blandas
  Perks perksShownToPlayerInShop[AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE];   // de tre som visas just nu
 
  bool perkTheCrownActiveForPlayer = false; 
  bool perkCrystalBallActiveForPlayer= false;
  bool perkHorseShoeActiveForPlayer = false;
  bool perkLadyBugActiveForPlayer = false;
  bool perkLucky7ActiveForPlayer =  false;
  bool perkLuckyCoinActiveForPlayer = false;
  bool perkLuckyStarActiveForPlayer = false;
  bool perkRabbitsFootActiveForPlayer = false;

  bool testPerk9ActiveForPlayer = false;
  bool testPerk10ActiveForPlayer = false;
  bool testPerk11ActiveForPlayer = false;
  bool testPerk12ActiveForPlayer = false;

//PhaseStuff
  GamePhase     phase        = GamePhase::INTRO;
  GameplayPhase gameplayPhase = GameplayPhase::DISCARD;
  float         phaseTimer   = 0.0f;   // sekunder sedan fasen började
  int           betRound     = 0;      // 0 = första insatsen, 1 = andra
  bool          paused       = false;


  static const int HAND_SIZE = 5;           // antal kort i varje hand
  Card cardsInPlayersHand[HAND_SIZE];       // spelarens hand
  Card cardsInOpponentsHand[MAX_OPPONENTS][HAND_SIZE];     // motståndarnas händer
  int deckIndex;            // nästa kort att dra ur leken
  int playerChoice;         // 0 = inget valt, 1 till 5 = valt kort
  int playersPlayedCard;    // bildnummer för spelarens spelade kort
  int opponentsPlayedCard[MAX_OPPONENTS];  // bildnummer för varje motståndares spelade kort

  int  amountOfDiscards;      // antal kast i den här handen
  int  tricksPlayed;          // antal stick spelade i den här handen
  bool opponentHasLead;       // datorn har lagt ut ett kort och väntar på spelaren
  int opponentCount;        // antal motståndare i nuvarande hand (1-3)
  int opponentCountNext;    // antal till nästa utdelning
  int opponentLeader;       // vilken motståndare som leder, gäller när opponentHasLead är true

  Card opponentLeadCard;      // datorns utlagda ledarkort
  bool betLocked;           // insatsen är lagd, slidern och kasten är låsta
  int  tricksWon;           // vunna stick i den här handen
  bool lastTrickWon;        // vann spelaren det senaste sticket
  int  perkBonusThisHand;   // perkbonusar som betalas ut i slutet av handen
  float trickPauseTimer;    // sekunder kvar av pausen efter ett stick, 0 = ingen paus

  int handsPlayedThisLevel;   // antal avslutade händer på nuvarande bana
  int scripGoal;              // scrip du ska ha efter sista handen för att klara banan
  float roundBannerTimer;     // sekunder kvar som banderollen visas, 0 = den syns inte
  float playHintTimer;        // sekunder kvar som "Play a card" visas, 0 = den syns inte
  int   levelResult;          // 0 = inget resultat visas, 1 = banan klarad, 2 = banan förlorad
  float levelResultTimer;     // sekunder kvar som resultattexten visas
  int lastTrickWinner;        // vem som tog senaste sticket: -1 = spelaren, 0-2 = motståndare

  BetSlider betSlider;

  FlyingCard flyingCards[MAX_FLYING_CARDS];
  bool       playerCardVisible[HAND_SIZE];                    // false medan kortet är på väg
  bool       opponentCardVisible[MAX_OPPONENTS][HAND_SIZE];
  SDL_FRect  deckRect;       // var dealer-högen ritas just nu, den glider mellan platserna
  bool       dealing;        // true medan korten delas ut

  bool       playerPlayedVisible;                   // false medan det utspelade kortet är på väg
  bool       opponentPlayedVisible[MAX_OPPONENTS];
  int        opponentLeadSlot;                      // handplatsen som ledarkortet kom från
  bool       opponentLeadWaiting;   // ledarkortet ligger kvar i handen tills det flyger ut
  SDL_FRect  discardRect;                           // var discard-högen ritas just nu
  int        discardPileCount;                      // antal kort som landat i discard-högen
  int        trickPileCount[5];   // antal kort som landat i stickhögen 1-5
  bool       nextHandPending;    // true medan sista sticket flyger och nästa hand väntar
  float      nextHandTimer;      // sekunder kvar innan nästa hand delas ut
  int        trickPileTop[5];     // bildnummer på översta kortet (baksidan eller spelarens kort)
  int        discardPileTop;                        // bildnummer på översta kortet

  float      perkEffectTimer[12];    // sekunder kvar av effekten per perk (samma index som PERK_INFO), 0 = ingen
  int        perkEffectAmount[12];   // beloppet som ska visas ovanför ikonen, t.ex. 25
  bool       perkEffectPending[12];  // effekten väntar på att alla kort ska landa

  float wiggleTimer;      // sekunder kvar av wigglen, 0 = ingen
  int   wiggleSeat;       // vem som wigglar: -1 = spelaren, 0-2 = motståndare
  bool  wigglePending;    // true tills alla kort landat, då startar wigglen


 };

