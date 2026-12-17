// converter.cpp
#include "converter.h"

void Converter::SetRate(int newRate){
	if(newRate < 1) newRate = 1;	//aldrig 0 eller minus.
	scripExchange = newRate;
}

// Köp lucky coins för scrip. Returnerar true om köpet gick igenom.
bool Converter::BuyLuckyCoins(Wallet *wallet, int luckyCoinAmount) const{
	if(luckyCoinAmount <= 0) return false;
	int cost = luckyCoinAmount * scripExchange;        // kostnaden i scrip
	if(!::SpendScrip(wallet, cost)) return false;      // :: = den fria funktionen i wallet.h. Misslyckas om spelaren inte har råd
	wallet->luckyTokenAmount += luckyCoinAmount;       // betalat, nu får spelaren sina coins
	return true;
}

// Sälj lucky coins och få scrip. Returnerar true om försäljningen gick igenom.
bool Converter::SellLuckyCoins(Wallet *wallet, int luckyCoinAmount) const{
	if(luckyCoinAmount <= 0) return false;
	if(wallet->luckyTokenAmount < luckyCoinAmount) return false;   // spelaren har inte så många
	wallet->luckyTokenAmount -= luckyCoinAmount;
	::AddScrip(wallet, luckyCoinAmount * scripExchange);           // scrip in till plånboken
	return true;
}