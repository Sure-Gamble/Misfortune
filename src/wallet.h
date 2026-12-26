//wallet.h
#pragma once
#pragma pack(push, 8)

struct Wallet{
	int scripAmount = 0;
	int luckyTokenAmount = 0;


	Wallet(int scripStart, int luckyStart)
	{
		scripAmount = scripStart;
		luckyTokenAmount = luckyStart;

	}
};

#pragma pack(pop)

bool CanAffordScrip(const Wallet* wallet, int amount);
//Har du tillräckligt m scrip?
void AddScrip(Wallet* wallet, int amount);
//Fyll på m scrip
bool SpendScrip(Wallet* wallet, int amount);


