//panelControl.h
#pragma once

#include "SDL3/SDL_render.h"


struct GameData;

// Uppdaterar hover, pressed och klick för insatsknapparna.
void UpdatePanelButtons(GameData* data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow);

// Skickar spelets värden (tokens, scrip och insats) till siffrorna i bet-panelen.
void UpdatePanelValues(GameData* data);

void ResetPerkEffects(GameData* data);
void TriggerPerkEffect(GameData* data, int perk, int amount);   // perk = index 0-11, samma ordning som PERK_INFO
void UpdatePerkEffects(GameData* data, float dt);
void DrawPerkEffects(GameData* data, SDL_Renderer* renderer);

void DrawTrinketTooltip(GameData* data, SDL_Renderer* renderer);