//convertControl.cpp

#include "convertControl.h"
#include "gameState.h"

void ResetConversion(GameData *data){
	data->convertSellTokens = 0;
	data->convertBuyTokens = 0;
}



// Välj hur många coins som ska säljas. Max är det spelaren äger.
void AdjustSellTokens(GameData* data, int delta){
	data->convertBuyTokens = 0;                        // ett håll i taget
	int value = data->convertSellTokens + delta;
	if(value < 0) value = 0;
	if(value > data->luckyTokenAmount) value = data->luckyTokenAmount;
	data->convertSellTokens = value;
}

// Välj hur många coins som ska köpas. Max är det spelaren har råd med.
void AdjustBuyTokens(GameData* data, int delta){
	data->convertSellTokens = 0;                       // ett håll i taget
	int value = data->convertBuyTokens + delta;
	if(value < 0) value = 0;
	int maxCoins = data->scripAmount / data->converter.scripExchange;   // heltalsdivision: avrundar ned
	if(value > maxCoins) value = maxCoins;
	data->convertBuyTokens = value;
}

// Utför växlingen med din Converter. Plånboken är tillfällig, och resultatet kopieras tillbaka om det gick.
void ConfirmConversion(GameData* data){
	Wallet wallet(data->scripAmount, data->luckyTokenAmount);
	bool ok = false;

	if(data->convertSellTokens > 0)
		ok = data->converter.SellLuckyCoins(&wallet, data->convertSellTokens);
	else if(data->convertBuyTokens > 0)
		ok = data->converter.BuyLuckyCoins(&wallet, data->convertBuyTokens);

	if(ok){
		data->scripAmount      = wallet.scripAmount;
		data->luckyTokenAmount = wallet.luckyTokenAmount;
		// Insatsen får inte bli större än scrip som finns kvar
		if(data->scripAmountBetted > data->scripAmount) data->scripAmountBetted = data->scripAmount;
	}
	ResetConversion(data);
}