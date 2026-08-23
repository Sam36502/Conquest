#include "../include/card.h"


//	
//	Global Variable Definitions
//	


//	
//	Function Definitions
//	


bool Card_IsValid(Card c) {
	int v = c & 0b00001111;
	if (v < 1 || v > 10) return false;
	if ((c & 0b11000000) != 0) return false;
	return true;
}

void Card_DeckSort(CardDeck *deck) {
	if (deck == NULL) return;

	for (int i=0; i<CARD_VALUE_COUNT; i++) {
		(*deck)[i + 0*CARD_VALUE_COUNT] = (Card)(CARDSUIT_SWORDS | i);
		(*deck)[i + 1*CARD_VALUE_COUNT] = (Card)(CARDSUIT_GOBLETS | i);
		(*deck)[i + 2*CARD_VALUE_COUNT] = (Card)(CARDSUIT_COINS | i);
		(*deck)[i + 3*CARD_VALUE_COUNT] = (Card)(CARDSUIT_BATONS | i);
	}
}

void Card_DeckShuffle(CardDeck *deck, uint32_t seed) {
	if (deck == NULL) return;

	// Swap all cards with another random one
	SetRandomSeed(seed);
	for (int i=0; i<CARD_DECK_COUNT; i++) {
		int r = GetRandomValue(0, CARD_DECK_COUNT-1);
		Card c = (*deck)[r];
		(*deck)[r] = (*deck)[i];
		(*deck)[i] = c;
	}
}

Card Card_DrawCard(CardDeck *deck) {
	if (deck == NULL) return CARD_NULL;

	for (int i=0; i<CARD_DECK_COUNT; i++) {
		if (!Card_IsValid((*deck)[i])) continue;
		Card c = (*deck)[i];
		(*deck)[i] = CARD_NULL;
		return c;
	}

	return CARD_NULL;
}

int Card_DeckCount(CardDeck *deck) {
	if (deck == NULL) return 0;

	int count = 0;
	for (int i=0; i<CARD_DECK_COUNT; i++) {
		if (!Card_IsValid((*deck)[i])) continue;
		count++;
	}

	return count;
}
