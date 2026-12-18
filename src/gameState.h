#pragma once
#include "arena.h"
#include "audioSystem.h"
#include "camera.h"
#include "fontLibrary.h"
#include "imgui/imgui_internal.h"
#include "input.h"
#include "perks.h"
#include "spriteLibrary.h"
#include "card.h"
#include "button.h"
#include <vector>

struct EditorData{
  float* fps_buffer;
  int fps_buffer_count;
  int fps_buffer_index;
};

struct GameData {
  EditorData editor_data;
  Input input;
  Sprite* spriteBuffer;
  AudioSystem audio;
  FontAtlas font; // not relevant
  bool running;
  Memory::Arena* arena_main;
  Memory::Arena* arena_images;
  Memory::Arena* arena_commands;
  Memory::Arena* arena_input;
  Memory::Arena* arena_scratch;
  Camera camera;
  ImGuiContext* imGui_context;
  const float* dt;  
  float* dt_scaler;



  static const int DECK_SIZE = 52;
  Card cards[DECK_SIZE];
  
  static const int HAND_SIZE = 5;

  Card cardsInPlayersHand[HAND_SIZE];
  int playersPlayedCard;

  Card cardsInOpponentsHand[HAND_SIZE];
  std::vector<Card> cardsInOpponentsHandVector;
  int opponentsPlayedCard;

  Perks perksAvailableInShop[12];
  Perks perksShownToPlayerInShop[3];

  int amountOfDiscards;
  bool timeForPlayerToPlayAgainstOpponentsCard;
  int timeToShuffleDeck;
  int roundIndex;
  int deckIndex;
  int levelIndex;
  int playerChoice;
  int drawTheCorrectCardOnScreen;
  int drawThePreviousCardOnScreen;
  int higherOrLower;
  int scripAmount;
  int scripAmountBetted;
  int luckyTokenAmount;
  int quotaOfTokensRequiredToWin;
  int equalCardBonus;
  int threeCorrectGuessesInARow;
  bool timeToGoToTheShop;
  int shopIndex;

  static const int AMOUNT_OF_PERKS_IN_GAME = 12;
  static const int AMOUNT_OF_PERKS_PLAYER_CAN_HAVE_AT_ONCE = 3;

  bool perkDaredevilActiveForPlayer;
  bool perkPadishahActiveForPlayer;
  bool perkHeartattackActiveForPlayer;
  bool testPerk4ActiveForPlayer;
  bool testPerk5ActiveForPlayer;
  bool testPerk6ActiveForPlayer;
  bool testPerk7ActiveForPlayer;
  bool testPerk8ActiveForPlayer;
  bool testPerk9ActiveForPlayer;
  bool testPerk10ActiveForPlayer;
  bool testPerk11ActiveForPlayer;
  bool testPerk12ActiveForPlayer;

  // knappstuff
  bool prevMouseDown = false;         // var musknappen nedtryckt förra framen?
  static const int MAX_BUTTONS = 32;  //Max knappar
  Button buttons[MAX_BUTTONS];        //knapparna
  int buttonCount = 0;                //Hur många knappar används/ritas. Sätts sen i Initialize.
  int pendingGuess = 0;
 };
