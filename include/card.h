#ifndef CARD_H
#define CARD_H

//
//	Napoletane Card-Deck Module
//
//	Handles card functionality and drawing
//

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <raylib.h>
#include <raymath.h>
#include "raygui.h"

#include "config.h"


//	
//	Macro Constants
//	

#define CARD_SUIT_COUNT		4		// 4 Suits
#define CARD_VALUE_COUNT	10		// 10 Cards per suit
#define CARD_DECK_COUNT		(CARD_SUIT_COUNT * CARD_VALUE_COUNT)
#define CARD_ASPECT_RATIO	2.0f	// 2:1


//
//	Type Definitions
//	

typedef uint8_t Card;
#define CARD_NULL			((Card) 0b00000000)

typedef uint8_t CardSuit;
#define CARDSUIT_SWORDS		((CardSuit) 0b000000)
#define CARDSUIT_GOBLETS	((CardSuit) 0b010000)
#define CARDSUIT_COINS		((CardSuit) 0b100000)
#define CARDSUIT_BATONS		((CardSuit) 0b110000)

typedef uint8_t CardValue;
#define CARDVAL_ACE			((CardValue) 1)
#define CARDVAL_TWO			((CardValue) 2)
#define CARDVAL_THREE		((CardValue) 3)
#define CARDVAL_FOUR		((CardValue) 4)
#define CARDVAL_FIVE		((CardValue) 5)
#define CARDVAL_SIX			((CardValue) 6)
#define CARDVAL_SEVEN		((CardValue) 7)
#define CARDVAL_BOY			((CardValue) 8)
#define CARDVAL_HORSE		((CardValue) 9)
#define CARDVAL_KING		((CardValue) 10)

typedef Card CardDeck[40];


//	
//	Global Variables
//	

//	Returns whether a card is valid or not
//	
bool Card_IsValid(Card c);

//	Sorts/Initialises a new deck
//	
void Card_DeckSort(CardDeck *deck);

//	Shuffles a deck of cards to a random order
//	
void Card_DeckShuffle(CardDeck *deck, uint32_t seed);

//	Draws a single card from a deck
//	
//	Returns `CARD_NULL` if the deck is empty
Card Card_DrawCard(CardDeck *deck);

//	Returns the number of cards left in a deck
//	
int Card_DeckCount(CardDeck *deck);

//	
//	Function Declarations
//	


#endif
