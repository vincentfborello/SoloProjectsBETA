#ifndef DECK_H
#define DECK_H

#include <vector>
#include "Card.h"

class Deck {
public:
  // Default constructor: creates a standard deck of 52 cards.
  Deck();

  // Constructor that accepts a vector of Card objects.
  Deck(const std::vector<Card>& cards);

  // Destructor.
  ~Deck();

  // Shuffle the deck.
  void shuffle();

  // Deal the top card from the deck and remove it.
  Card dealCard();

  // Print deck contents (for debugging).
  void print() const;

  // Sort the deck's cards. Accepts "suit" or "number" as the sort type.
  void sortCards(const std::string& sortType);

private:
  std::vector<Card> cards;
};

#endif // DECK_H
