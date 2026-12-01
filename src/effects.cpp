//effects.cpp

#include "effects.h"
#include "gameState.h"
#include <cstdlib>		// rand() och RAND_MAX
#include <cmath>		// cosf och sinf


// rand() ger ett heltal mellan 0 och RAND_MAX. Delar vi det med RAND_MAX får vi ett tal
// mellan 0.0 och 1.0, som vi sedan skalar till intervallet a..b.
static float RandRange(float a, float b){
	return a + (b-a) * (rand() / (float)RAND_MAX);
}
//Skapar "count":st partiklar
void SpawnBurst(GameData *data, float x, float y, int count, float gravity, float drag){
	int total = count;	//antal partiklar
	int made = 0;		//hur många hittills?

	//Vi fyller arrayen med partiklar
	for(int i = 0; i<GameData::MAX_PARTICLES && made < total; i++){
		Particle* p = &data->particles[i];
		if(p->active) continue;		// platsen används redan, hoppa till nästa

		//fördelar partiklar jämt i 360 grader.
		float angle = (made / (float)total) * 6.2831853f + RandRange(-0.15f, 0.15f);

		//slumpad hastighet.
		float speed = RandRange(250.0f, 500.0f);		// lika fart ger en ring, varierad fart ger en fylld cirkel

		//"resetar" alla fält.
		p->active = true;
		p->x = x;
		p->y = y;
		p->vx = cosf(angle) * speed;
		p->vy = sinf(angle) * speed;
		p->gravity = gravity;
    	p->drag    = drag;
		p->maxLife = RandRange(0.6f, 1.2f);
		p->life = p->maxLife;
		p->size = RandRange(6.0f, 14.0f);
		made++;
		p->frame = rand() % 3; //slumpar sprite frame
	}
}

//Flyttar partiklar?
void UpdateParticles(GameData *data, float dt){
	for(int i=0; i<GameData::MAX_PARTICLES; i++){
		Particle* p = &data->particles[i];
		if(!p->active) continue;

   p->vy += p->gravity * dt;                  // gravitation per partikel (0 = rakt ut)

    float slow = 1.0f - p->drag * dt;          // luftmotstånd: partikeln bromsar in
    if(slow < 0.0f) slow = 0.0f;				//negativ speed går inte.
    p->vx *= slow;
    p->vy *= slow;



	//Flytt: position += hastighet * tid
	p->x += p->vx * dt;
	p->y += p->vy * dt;

	//Lifespan. Plats i array blir ledigt när den dör.
	p->life -= dt;
	if(p->life <= 0.0f) p->active = false;

	}
}

// effects.cpp, ersätter hela DrawParticles()
void DrawParticles(GameData* data, SDL_Renderer* renderer){
  Sprite* s = GetSprite(SPRITE_ID::Stars, data->spriteBuffer);   // hämtas en gång, inte per partikel

  int cols = (s->sprite_count_x < 1) ? 1 : s->sprite_count_x;    // antal rutor i bredd (3 hos dig)
  float frameW = s->width / (float)cols;                          // bredd på EN ruta i bilden
  float aspect = frameW / (float)s->height;                       // bredd/höjd, så stjärnan inte blir tillplattad

  SDL_SetTextureBlendMode(s->texture, SDL_BLENDMODE_BLEND);       // behövs för att alfa ska fungera

const float fps = 40.0f;   // antal ruteväxlingar per sekund. Högre = snabbare animation

  for(int i = 0; i < GameData::MAX_PARTICLES; i++){
    Particle* p = &data->particles[i];
    if(!p->active) continue;

    float t = p->life / p->maxLife;                               // 1.0 nyfödd, 0.0 döende
    SDL_SetTextureAlphaMod(s->texture, (Uint8)(255 * t));         // fade-out, ersätter alfa i DrawColor

     float age = p->maxLife - p->life;                       // hur länge partikeln levt, i sekunder
    int frame = ((int)(age * fps) + p->frame) % cols;       // åldern bestämmer rutan, p->frame ger startruta
    SDL_FRect src { frameW * frame, 0, frameW, (float)s->height };

    // dst = var på skärmen och hur stor. (x, y) är partikelns mittpunkt.
    float h = p->size;
    float w = p->size * aspect;
    SDL_FRect dst { p->x - w / 2, p->y - h / 2, w, h };

    SDL_RenderTexture(renderer, s->texture, &src, &dst);
  }

  SDL_SetTextureAlphaMod(s->texture, 255);                        // nollställ, annars ligger sista värdet kvar
}
