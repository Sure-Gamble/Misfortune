//effects.h
#pragma once
#pragma pack(push, 8)
#include "SDL3/SDL_render.h"

struct GameData;

struct Particle{
	bool active = false;
	float x = 0, y = 0;		//position
	float vx = 0, vy = 0;	//speed
	float life = 0;
	float maxLife =1;
	float size = 8;			//size in pixels
	float gravity = 0;
	float drag = 0;
	int frame = 0;
};

#pragma pack(pop)

void SpawnBurst(GameData* data, float x, float y, int count, float gravity = 0.0f, float drag = 2.5f);
void UpdateParticles(GameData* data, float dt);
void DrawParticles(GameData* data, SDL_Renderer* renderer);