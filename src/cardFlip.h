//cardFlip.h
#pragma once
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"


struct CardFlip{
	bool isFlipping = false;
	bool isFlipped = false;		//baksidan visas
	float timer = 0.0f;
	float duration = 0.4f;		//hur lång är en flipp i sek?
	float liftAmount = 0.15;	//scaling för att simulera djup
};

void ResetFlip(CardFlip* flip);			//kortets baksida
void StartFlipp(CardFlip* flip);		//fram till bak eller bak till fram
void PlayRevealFlip(CardFlip* flip);
void UpdateFlip(CardFlip* flip, float dt);

//rect= kortets viloposition
void DrawFlip(CardFlip* flip, SDL_Renderer* renderer, SDL_Texture* back, SDL_Texture* front, SDL_FRect rect);