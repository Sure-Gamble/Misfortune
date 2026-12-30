//gamePhase.h
#pragma once
#pragma pack(push, 8)

enum class GamePhase     { INTRO, MENU, GAMEPLAY, SHOP, VICTORY, GAME_OVER };
enum class GameplayPhase { DISCARD, BET, PLAY, RESOLVE };   // gäller bara när GamePhase == GAMEPLAY

#pragma pack(pop)