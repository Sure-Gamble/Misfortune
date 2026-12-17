//gamePhase.h
#pragma once

enum class GamePhase     { INTRO, MENU, GAMEPLAY, SHOP, VICTORY, GAME_OVER };
enum class GameplayPhase { DISCARD, BET, PLAY, RESOLVE };   // gäller bara när GamePhase == GAMEPLAY