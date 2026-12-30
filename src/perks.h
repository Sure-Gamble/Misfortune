//perks.h

#pragma once
#pragma pack(push, 8)
#include <string>
#include "common.h"


struct Perks
{
	int spriteID;
	std::string name;
	bool isActiveForPlayer;
	std::string description;
	int cost = DEFAULT_PERK_COST;
};

#pragma pack(pop)