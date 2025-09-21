#include "Deck.h"
#include <algorithm>   // For std::shuffle and std::sort
#include <random>      // For random engine
#include <chrono>      // For seeding
#include <iostream>
#include <stdexcept>

// Default constructor builds a standard deck of 52 cards.
Deck::Deck() {
    for (int s = 0; s < 4; s++) {
        for (int r = 1; r <= 13; r++) {
            cards.push_back(Card(static_cast<Card::Suit>(s), r));
        }
    }
}

// Parameterized constructor.
Deck::Deck(const std::vector<Card>& cards) : cards(cards) {}

Deck::~Deck() {
    // No explicit cleanup needed.
}

void Deck::shuffle() {
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
}

Card Deck::dealCard() {
    if (cards.empty()) {
        throw std::out_of_range("No more cards to deal");
    }
    Card card = cards.back();
    cards.pop_back();
    return card;
}

void Deck::print() const {
    for (const auto& card : cards) {
        std::cout << card.toString() << "  ";
    }
    std::cout << std::endl;
}

void Deck::sortCards(const std::string& sortType) {
    if (sortType == "suit") {
        // Sort by suit first; if same suit then by rank.
        std::sort(cards.begin(), cards.end(), [](const Card& a, const Card& b) {
            if (static_cast<int>(a.getSuit()) == static_cast<int>(b.getSuit()))
                return a.getRank() < b.getRank();
            return static_cast<int>(a.getSuit()) < static_cast<int>(b.getSuit());
        });
    } else if (sortType == "number" || sortType == "rank") {
        // Sort by rank first; if same rank then by suit.
        std::sort(cards.begin(), cards.end(), [](const Card& a, const Card& b) {
            if (a.getRank() == b.getRank())
                return static_cast<int>(a.getSuit()) < static_cast<int>(b.getSuit());
            return a.getRank() < b.getRank();
        });
    } else {
        std::cout << "Unknown sort type. Use \"suit\" or \"number\"." << std::endl;
    }
}
