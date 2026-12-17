//convertControl.h

#pragma once

struct GameData;

void ResetConversion(GameData* data);                  // nollställer båda valen
void AdjustSellTokens(GameData* data, int delta);       // pilarna vid token-rutan: +1 eller -1 coin att sälja
void AdjustBuyTokens(GameData* data, int delta);        // pilarna vid scrip-rutan: +1 eller -1 coin att köpa
void ConfirmConversion(GameData* data);                // Convert-knappen