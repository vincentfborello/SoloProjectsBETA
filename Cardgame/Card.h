#ifndef CARD_H
#define CARD_H

#include <string>

class Card {
public:
    // Enumeration for the four suits.
    enum class Suit { Hearts, Diamonds, Spades, Clubs };

    // Constructor. Rank should be in the range 1 (Ace) to 13 (King).
    Card(Suit suit, int rank);

    // Accessor for the suit.
    Suit getSuit() const;

    // Accessor for the rank.
    int getRank() const;

    // Returns a string representation of the card (e.g., "H5" for Five of Hearts).
    std::string toString() const;

private:
    Suit suit;
    int rank;
};

#endif // CARD_H
