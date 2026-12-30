#pragma once
#pragma pack(push, 8)

struct Card{
	int rank;
	int suit; // spades is 4, hearts is 3, diamonds is 2, and clubs is 1.
	bool has_been_played;
	bool isAce;
	bool isFaceCard = false;
	bool is7Card = false;
	int cardImageNumber;   // sprite-numret för kortets bild
};

#pragma pack(pop)

void ShuffleDeck(Card* cards[52]);