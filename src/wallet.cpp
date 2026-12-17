//wallet.cpp

#include "wallet.h"

bool CanAffordScrip(const Wallet* wallet, int amount){
	return wallet->scripAmount >= amount;
}

void AddScrip(Wallet* wallet, int amount){
	wallet->scripAmount += amount;

}

bool SpendScrip(Wallet* wallet, int amount){
	if(!CanAffordScrip(wallet, amount)) return false;
	wallet->scripAmount -= amount;
	return true;
}
