#pragma once
#include "arena.h"
#include "audioSystem.h"
#include "camera.h"
#include "fontLibrary.h"
#include "imgui/imgui_internal.h"
#include "input.h"
#include "spriteLibrary.h"
#include "card.h"
#include "button.h"
#include "effects.h"
#include "cardFlip.h"
#include "converter.h" 

struct MainPanel;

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

struct GameData {
  EditorData editor_data;
  Input input;
  Sprite* spriteBuffer;
  AudioSystem audio;
  FontAtlas font;
  //FontAtlas font_matrix;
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
 };

