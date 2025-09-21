#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <random>
#include <stdexcept>

// ============================
// Card class definition
// ============================
class Card {
public:
    enum class Suit { Hearts, Diamonds, Spades, Clubs };

    // Constructor: rank 1 = Ace, 11 = Jack, 12 = Queen, 13 = King.
    Card(Suit suit, int rank) : suit(suit), rank(rank) {}

    Suit getSuit() const { return suit; }
    int getRank() const { return rank; }

    // Returns a string representation of the card.
    std::string toString() const {
        std::string suitStr;
        switch(suit) {
            case Suit::Hearts:   suitStr = "|| Heart ";   break;
            case Suit::Diamonds: suitStr = "|| Diamond "; break;
            case Suit::Spades:   suitStr = "|| Spade ";   break;
            case Suit::Clubs:    suitStr = "|| Club ";    break;
        }
        std::string rankStr;
        if (rank == 1)       rankStr = "Ace";
        else if (rank == 11) rankStr = "Jack";
        else if (rank == 12) rankStr = "Queen";
        else if (rank == 13) rankStr = "King";
        else                 rankStr = std::to_string(rank);
        return suitStr + rankStr;
    }

private:
    Suit suit;
    int rank;
};

// ============================
// Deck class definition
// ============================
class Deck {
public:
    // Constructs a standard 52-card deck.
    Deck() {
        for (int s = 0; s < 4; s++) {
            for (int r = 1; r <= 13; r++) {
                cards.push_back(Card(static_cast<Card::Suit>(s), r));
            }
        }
    }

    // Shuffles the deck.
    void shuffle() {
        unsigned seed = static_cast<unsigned>(
            std::chrono::system_clock::now().time_since_epoch().count()
        );
        std::shuffle(cards.begin(), cards.end(), std::default_random_engine(seed));
    }

    // Deals the top card (removes it from the deck).
    Card dealCard() {
        if (cards.empty()) {
            throw std::out_of_range("No more cards to deal");
        }
        Card card = cards.back();
        cards.pop_back();
        return card;
    }

private:
    std::vector<Card> cards;
};

// ============================
// Hand evaluation functions
// ============================

bool hasPair(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (auto &c : hand) counts[c.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 2) return true;
    }
    return false;
}

bool hasTwoPair(const std::vector<Card>& hand) {
    int counts[14] = {0}, pairCount = 0;
    for (auto &c : hand) counts[c.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 2) pairCount++;
    }
    return pairCount >= 2;
}

bool hasThreeOfAKind(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (auto &c : hand) counts[c.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 3) return true;
    }
    return false;
}

bool hasFourOfAKind(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (auto &c : hand) counts[c.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 4) return true;
    }
    return false;
}

bool hasFullHouse(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (auto &c : hand) counts[c.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 3) {
            for (int j = 1; j <= 13; j++) {
                if (j != i && counts[j] >= 2) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool hasFlush(const std::vector<Card>& hand) {
    int suitCounts[4] = {0};
    for (auto &c : hand) {
        suitCounts[static_cast<int>(c.getSuit())]++;
    }
    for (int i = 0; i < 4; i++) {
        if (suitCounts[i] >= 5) return true;
    }
    return false;
}

bool hasStraight(const std::vector<Card>& hand) {
    bool present[14] = {false};
    for (auto &c : hand) {
        present[c.getRank()] = true;
    }
    int consecutive = 0;
    for (int i = 1; i <= 13; i++) {
        if (present[i]) consecutive++;
        else            consecutive = 0;
        if (consecutive >= 5) return true;
    }
    return false;
}

bool hasRoyalFlush(const std::vector<Card>& hand) {
    for (int s = 0; s < 4; s++) {
        bool hasAce=false, has10=false, hasJack=false, hasQueen=false, hasKing=false;
        for (auto &c : hand) {
            if (static_cast<int>(c.getSuit()) == s) {
                int rank = c.getRank();
                if (rank == 1)  hasAce   = true;
                if (rank == 10) has10   = true;
                if (rank == 11) hasJack = true;
                if (rank == 12) hasQueen= true;
                if (rank == 13) hasKing = true;
            }
        }
        if (hasAce && has10 && hasJack && hasQueen && hasKing)
            return true;
    }
    return false;
}

// ============================
// Recommended move function
// ============================
struct Move {
    std::string name;
    int points;
};

std::string getRecommendedMove(const std::vector<Card>& hand) {
    std::vector<Move> moves;
    if (hasRoyalFlush(hand))  moves.push_back({"royal", 200});
    if (hasFourOfAKind(hand)) moves.push_back({"four", 150});
    if (hasFullHouse(hand))   moves.push_back({"full house", 120});
    if (hasStraight(hand))    moves.push_back({"straight", 100});
    if (hasFlush(hand))       moves.push_back({"flush", 100});
    if (hasThreeOfAKind(hand))moves.push_back({"three", 60});
    if (hasTwoPair(hand))     moves.push_back({"two pair", 40});
    if (hasPair(hand))        moves.push_back({"pair", 20});
    // "High card" is always possible.
    moves.push_back({"high", 10});

    auto best = std::max_element(moves.begin(), moves.end(),
                                 [](const Move &a, const Move &b){
                                     return a.points < b.points;
                                 });
    return best->name;
}

// ============================
// SFML-based main
// ============================
int main() {
    // Create an 800x600 window.
    sf::RenderWindow window(sf::VideoMode(800, 600), "Balatro Poker - Clickable Cards");

    // Load a font (ensure "arial.ttf" is available in your working directory).
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font (arial.ttf)" << std::endl;
        return -1;
    }

    // Create and shuffle the deck, then deal 8 cards.
    Deck deck;
    deck.shuffle();
    std::vector<Card> hand;
    for (int i = 0; i < 8; i++) {
        hand.push_back(deck.dealCard());
    }

    // Prepare recommended move text.
    std::string recommended = getRecommendedMove(hand);
    sf::Text recText;
    recText.setFont(font);
    recText.setString("Recommended move: " + recommended);
    recText.setCharacterSize(24);
    recText.setFillColor(sf::Color::Yellow);
    recText.setPosition(50.f, 50.f);

    // We'll store shapes, text, and a "selected" boolean for each card.
    struct CardVisual {
        sf::RectangleShape shape;
        sf::Text text;
        bool selected;
    };
    std::vector<CardVisual> cardVisuals;

    // Setup card visuals
    const float cardWidth = 100.f;
    const float cardHeight = 150.f;
    const float spacing = 20.f;

    for (size_t i = 0; i < hand.size(); i++) {
        CardVisual cv;
        cv.selected = false;

        // Rectangle shape
        cv.shape.setSize({cardWidth, cardHeight});
        cv.shape.setFillColor(sf::Color::White);
        cv.shape.setOutlineColor(sf::Color::Black);
        cv.shape.setOutlineThickness(2.f);

        float xPos = spacing + i * (cardWidth + spacing);
        float yPos = 300.f; // near middle
        cv.shape.setPosition(xPos, yPos);

        // Card text
        cv.text.setFont(font);
        cv.text.setString(hand[i].toString());
        cv.text.setCharacterSize(20);
        cv.text.setFillColor(sf::Color::Black);
        cv.text.setPosition(xPos + 10.f, yPos + 10.f);

        cardVisuals.push_back(cv);
    }

    // Main event/render loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            // Close window event
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            // Handle mouse clicks
            else if (event.type == sf::Event::MouseButtonPressed &&
                     event.mouseButton.button == sf::Mouse::Left) {
                // Get the mouse position in world coordinates
                sf::Vector2f mousePos = window.mapPixelToCoords(
                    { event.mouseButton.x, event.mouseButton.y }
                );
                // Check each card to see if we clicked inside its bounding box
                for (auto &cv : cardVisuals) {
                    if (cv.shape.getGlobalBounds().contains(mousePos)) {
                        // Toggle selection
                        cv.selected = !cv.selected;
                        // Update outline color based on selection
                        if (cv.selected) {
                            cv.shape.setOutlineColor(sf::Color::Red);
                        } else {
                            cv.shape.setOutlineColor(sf::Color::Black);
                        }
                    }
                }
            }
        }

        // Clear the screen (dark green).
        window.clear(sf::Color(0, 100, 0));

        // Draw recommended move text
        window.draw(recText);

        // Draw each card
        for (auto &cv : cardVisuals) {
            window.draw(cv.shape);
            window.draw(cv.text);
        }

        // Display the current frame
        window.display();
    }

    return 0;
}
