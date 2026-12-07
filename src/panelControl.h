//panelControl.h
#pragma once

struct GameData;

// Uppdaterar hover, pressed och klick för insatsknapparna.
void UpdatePanelButtons(GameData* data, float mx, float my, bool mouseDown, bool mousePressedNow, bool mouseReleasedNow);

// Skickar spelets värden (tokens, scrip och insats) till siffrorna i bet-panelen.
void UpdatePanelValues(GameData* data);