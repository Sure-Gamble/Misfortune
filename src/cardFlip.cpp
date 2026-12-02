//cardFlip.cpp

#include "cardFlip.h"
#include <cmath>	//cosf, sinf, fabsf

static const float PI = 3.14159265f;

//Nollställer allt. Anropas i Initialize
void ResetFlip(CardFlip* flip){
	flip->isFlipping = false;
	flip->isFlipped = false; //baksidan
	flip->timer = 0.0f;
	flip->duration = 0.4f;		//sek per flip
	flip->liftAmount = 0.15f;	//skalning-djup
	flip->startOffsetX = -200.0f;
  flip->startOffsetY = 0.0f;
}

//Startar en flip. Om en flip pågår ignoreras detta.
void StartFlip(CardFlip* flip){
  if(flip->isFlipping) return;
  flip->isFlipping = true;
  flip->timer = 0.0f;
}
//Börja på baksida o glippa till framsidan
void PlayRevealFlip(CardFlip* flip){
	flip->isFlipped = false;
	flip->isFlipping = true;
	flip->timer 	= 0.0f;
}
// Körs en gång per frame. dt är tiden sedan förra framen i sekunder.
void UpdateFlip(CardFlip *flip, float dt){
	if(!flip->isFlipping) return;

	flip->timer += dt / flip->duration;

	if(flip->timer >= 1.0f){
		flip->timer = 0.0f;			// tillbaka till 0, så ritkoden ger full storlek i vila
		flip->isFlipping = false;
		flip->isFlipped = !flip->isFlipped;	// kortet ligger nu på andra sidan
		if(flip->duration <= 0.0f) flip->duration = 0.4f;   // skydd mot division med noll
	}
}

//Ritar kort m flipp o skugga
void DrawFlip(CardFlip* flip, SDL_Renderer* renderer, SDL_Texture* back, SDL_Texture* front, SDL_FRect rect){
	float t = flip->timer; //0.0 -> 1.0

	// w går 1 -> 0 -> 1.
	float w = fabsf(cosf(t * PI));

	//scale to lift
	float lift = 1.0f + flip->liftAmount * sinf(t * PI);

	// Vilken sida syns? I vila: den sida isFlipped säger.
	bool showFront = flip->isFlipped;
	if(flip->isFlipping && t >= 0.5f) showFront = !showFront;

	//Kortets mittpunkt
	//float cx = rect.x + rect.w / 2.0f;
	//float cy = rect.y + rect.h / 2.0f;

  float slide = 0.0f;
  if(flip->isFlipping){
    float inv = 1.0f - t;
    slide = inv * inv;
  }

  float cx = rect.x + rect.w / 2.0f + flip->startOffsetX * slide;   // mittpunkt x: startar offset pixlar bort
  float cy = rect.y + rect.h / 2.0f + flip->startOffsetY * slide;   // mittpunkt y

	//Var ritas kortet?
	SDL_FRect dst;
	dst.w = rect.w * w * lift;
	dst.h = rect.h * lift;
	dst.x = cx - dst.w / 2.0f;
	dst.y = cy - dst.h / 2.0f;

	SDL_Texture* tex = showFront ? front : back;


	//Skuggning
	//w = 1 ger 255 (ingen skuggning), w = 0 ger ungefär 150.
	Uint8 shade = (Uint8)(255.0f * (0.6f + 0.4f * w));
	SDL_SetTextureColorMod(tex, shade, shade, shade);

	SDL_RenderTexture(renderer, tex, NULL, &dst);

	SDL_SetTextureColorMod(tex, 255, 255, 255);
}

