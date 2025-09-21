#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <random>
#include <stdexcept>

// ============================
// Button class definition
// ============================
class Button {
public:
    Button(const sf::Vector2f& position, const sf::Vector2f& size,
           const sf::Color& color, const std::string& buttonText)
        : shape(size)
    {
        shape.setPosition(position);
        shape.setFillColor(color);

        if (!font.loadFromFile("arial.ttf")) {
            std::cerr << "Error loading font!" << std::endl;
        }
        text.setFont(font);
        text.setString(buttonText);
        text.setCharacterSize(20);
        text.setFillColor(sf::Color::Black);

        // Center the text within the button.
        sf::FloatRect textRect = text.getLocalBounds();
        text.setOrigin(textRect.left + textRect.width / 2.0f,
                       textRect.top + textRect.height / 2.0f);
        text.setPosition(position.x + size.x / 2.0f, position.y + size.y / 2.0f);
    }

    void draw(sf::RenderWindow& window) {
        window.draw(shape);
        window.draw(text);
    }

    bool isClicked(const sf::Vector2i& mousePos) const {
        return shape.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    }

private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Font font;
};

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
            case Suit::Hearts:   suitStr = "Heart\n";   break;
            case Suit::Diamonds: suitStr = "Diamond\n"; break;
            case Suit::Spades:   suitStr = "Spade\n";   break;
            case Suit::Clubs:    suitStr = "Club\n";    break;
        }
        std::string rankStr;
        if (rank == 1)
            rankStr = "Ace";
        else if (rank == 11)
            rankStr = "Jack";
        else if (rank == 12)
            rankStr = "Queen";
        else if (rank == 13)
            rankStr = "King";
        else
            rankStr = std::to_string(rank);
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

// Returns true if the hand contains at least one pair.
bool hasPair(const std::vector<Card>& hand) {
    int counts[14] = {0}; // indices 1-13 (Ace = 1)
    for (const auto &card : hand)
        counts[card.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 2)
            return true;
    }
    return false;
}

// Returns true if the hand contains two different pairs.
bool hasTwoPair(const std::vector<Card>& hand) {
    int counts[14] = {0}, pairCount = 0;
    for (const auto &card : hand)
        counts[card.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 2)
            pairCount++;
    }
    return pairCount >= 2;
}

// Returns true if the hand contains three of a kind.
bool hasThreeOfAKind(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (const auto &card : hand)
        counts[card.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 3)
            return true;
    }
    return false;
}

// Returns true if the hand contains four of a kind.
bool hasFourOfAKind(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (const auto &card : hand)
        counts[card.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 4)
            return true;
    }
    return false;
}

// Returns true if the hand contains a full house.
bool hasFullHouse(const std::vector<Card>& hand) {
    int counts[14] = {0};
    for (const auto &card : hand)
        counts[card.getRank()]++;
    for (int i = 1; i <= 13; i++) {
        if (counts[i] >= 3) {
            for (int j = 1; j <= 13; j++) {
                if (j != i && counts[j] >= 2)
                    return true;
            }
        }
    }
    return false;
}

// Returns true if the hand contains a flush.
bool hasFlush(const std::vector<Card>& hand) {
    int suitCounts[4] = {0};
    for (const auto &card : hand)
        suitCounts[static_cast<int>(card.getSuit())]++;
    for (int i = 0; i < 4; i++) {
        if (suitCounts[i] >= 5)
            return true;
    }
    return false;
}

// Returns true if the hand contains a straight.
bool hasStraight(const std::vector<Card>& hand) {
    bool present[14] = {false};
    for (const auto &card : hand)
        present[card.getRank()] = true;
    int consecutive = 0;
    for (int rank = 1; rank <= 13; rank++) {
        if (present[rank])
            consecutive++;
        else
            consecutive = 0;
        if (consecutive >= 5)
            return true;
    }
    return false;
}

// Returns true if the hand contains a royal flush.
bool hasRoyalFlush(const std::vector<Card>& hand) {
    for (int s = 0; s < 4; s++) {
        bool hasAce = false, has10 = false, hasJack = false, hasQueen = false, hasKing = false;
        for (const auto &card : hand) {
            if (static_cast<int>(card.getSuit()) == s) {
                int rank = card.getRank();
                if (rank == 1)  hasAce = true;
                if (rank == 10) has10 = true;
                if (rank == 11) hasJack = true;
                if (rank == 12) hasQueen = true;
                if (rank == 13) hasKing = true;
            }
        }
        if (hasAce && has10 && hasJack && hasQueen && hasKing)
            return true;
    }
    return false;
}

// ============================
// Evaluate selected hand function
// ============================
// Returns a pair {points, description} for the selected cards.
std::pair<int, std::string> evaluateSelectedHand(const std::vector<Card>& selected) {
    if (selected.empty()) return {0, "No cards selected"};
    if (hasRoyalFlush(selected)) return {250, "Royal Flush"};
    if (hasFourOfAKind(selected)) return {150, "Four of a Kind"};
    if (hasFullHouse(selected)) return {120, "Full House"};
    if (hasFlush(selected)) return {100, "Flush"};
    if (hasStraight(selected)) return {100, "Straight"};
    if (hasThreeOfAKind(selected)) return {60, "Three of a Kind"};
    if (hasTwoPair(selected)) return {40, "Two Pair"};
    if (hasPair(selected)) return {20, "Pair"};
    return {10, "High"};
}

// ============================
// Visual representation for a card
// ============================
struct CardVisual {
    sf::RectangleShape shape;
    sf::Text text;
    bool selected;
};

//
// Main function
//
int main() {
    sf::RenderWindow window(sf::VideoMode(1280, 720), "Poker Game");

    // Load font.
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        std::cerr << "Error loading font (arial.ttf)" << std::endl;
        return -1;
    }

    // Game variables.
    int totalScore = 0;
    int handsPlayed = 0;
    int discardsUsed = 0;
    const int maxHands = 4;
    const int maxDiscards = 3;
    bool gameOver = false;
    std::string gameMessage = "";

    // Text displays.
    sf::Text scoreText, handsText, discardText, gameText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(50.f, 120.f);

    handsText.setFont(font);
    handsText.setCharacterSize(20);
    handsText.setFillColor(sf::Color::White);
    handsText.setPosition(50.f, 150.f);

    discardText.setFont(font);
    discardText.setCharacterSize(20);
    discardText.setFillColor(sf::Color::White);
    discardText.setPosition(50.f, 180.f);

    gameText.setFont(font);
    gameText.setCharacterSize(36);
    gameText.setFillColor(sf::Color::Yellow);
    gameText.setPosition(400.f, 300.f);

    // Initial texts.
    scoreText.setString("Score: " + std::to_string(totalScore));
    handsText.setString("Hands played: " + std::to_string(handsPlayed) + " / " + std::to_string(maxHands));
    discardText.setString("Discards used: " + std::to_string(discardsUsed) + " / " + std::to_string(maxDiscards));

    // Initialize deck and deal initial hand.
    Deck deck;
    deck.shuffle();
    std::vector<Card> hand;
    for (int i = 0; i < 8; i++) {
        hand.push_back(deck.dealCard());
    }

    // Build card visuals.
    std::vector<CardVisual> cardVisuals;
    const float cardWidth = 90.f;
    const float cardHeight = 140.f;
    const float spacing = 20.f;

    auto buildCardVisuals = [&]() {
        cardVisuals.clear();
        for (size_t i = 0; i < hand.size(); i++) {
            CardVisual cv;
            cv.selected = false;
            cv.shape.setSize({cardWidth, cardHeight});
            cv.shape.setFillColor(sf::Color::White);
            cv.shape.setOutlineColor(sf::Color::Black);
            cv.shape.setOutlineThickness(2.f);
            float xPos = spacing + i * (cardWidth + spacing);
            float yPos = 250.f;
            cv.shape.setPosition(xPos, yPos);

            cv.text.setFont(font);
            cv.text.setString(hand[i].toString());
            cv.text.setCharacterSize(20);
            cv.text.setFillColor(sf::Color::Black);
            cv.text.setPosition(xPos + 5.f, yPos + 5.f);

            cardVisuals.push_back(cv);
        }
    };
    buildCardVisuals();

    // Create buttons: Submit, Sort by Suit, Sort by Number, Discard Cards.
    Button submitButton(sf::Vector2f(50.f, 500.f), sf::Vector2f(150.f, 50.f), sf::Color::Green, "Submit");
    Button sortSuitButton(sf::Vector2f(220.f, 500.f), sf::Vector2f(150.f, 50.f), sf::Color::Magenta, "Sort by Suit");
    Button sortNumberButton(sf::Vector2f(390.f, 500.f), sf::Vector2f(150.f, 50.f), sf::Color::Yellow, "Sort by Number");
    Button discardButton(sf::Vector2f(560.f, 500.f), sf::Vector2f(150.f, 50.f), sf::Color::Blue, "Discard Cards");

    // Main event and render loop.
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            else if (event.type == sf::Event::MouseButtonPressed &&
                     event.mouseButton.button == sf::Mouse::Left && !gameOver) {
                sf::Vector2i mousePosInt(event.mouseButton.x, event.mouseButton.y);
                sf::Vector2f mousePos = window.mapPixelToCoords(mousePosInt);

                if (submitButton.isClicked(mousePosInt)) {
                    // Evaluate the selected cards.
                    std::vector<Card> selectedCards;
                    for (size_t i = 0; i < cardVisuals.size(); i++) {
                        if (cardVisuals[i].selected)
                            selectedCards.push_back(hand[i]);
                    }
                    auto eval = evaluateSelectedHand(selectedCards);
                    int points = eval.first;
                    std::string combination = eval.second;

                    // Add points to total score.
                    totalScore += points;
                    scoreText.setString("Score: " + std::to_string(totalScore));

                    // (Optional) You might display the submitted combination briefly.
                    // Increase hands played.
                    handsPlayed++;
                    handsText.setString("Hands played: " + std::to_string(handsPlayed) + " / " + std::to_string(maxHands));

                    // Reset discards for new hand.
                    discardsUsed = 0;
                    discardText.setString("Discards used: " + std::to_string(discardsUsed) + " / " + std::to_string(maxDiscards));

                    // Clear the current hand.
                    hand.clear();
                    cardVisuals.clear();

                    // Check win condition.
                    if (totalScore >= 300) {
                        gameOver = true;
                        gameMessage = "You Win!";
                    } else if (handsPlayed >= maxHands) {
                        gameOver = true;
                        gameMessage = "Game Over!";
                    } else {
                        // Deal new hand.
                        deck = Deck();
                        deck.shuffle();
                        for (int i = 0; i < 8; i++) {
                            hand.push_back(deck.dealCard());
                        }
                        buildCardVisuals();
                    }
                }
                else if (discardButton.isClicked(mousePosInt)) {
                    if (discardsUsed < maxDiscards) {
                        // Replace each selected card.
                        for (size_t i = 0; i < cardVisuals.size(); i++) {
                            if (cardVisuals[i].selected) {
                                hand[i] = deck.dealCard();
                                cardVisuals[i].text.setString(hand[i].toString());
                                cardVisuals[i].selected = false;
                                cardVisuals[i].shape.setFillColor(sf::Color::White);
                            }
                        }
                        discardsUsed++;
                        discardText.setString("Discards used: " + std::to_string(discardsUsed) + " / " + std::to_string(maxDiscards));
                    }
                }
                else if (sortSuitButton.isClicked(mousePosInt)) {
                    std::sort(hand.begin(), hand.end(), [](const Card& a, const Card& b) {
                        if (static_cast<int>(a.getSuit()) == static_cast<int>(b.getSuit()))
                            return a.getRank() < b.getRank();
                        return static_cast<int>(a.getSuit()) < static_cast<int>(b.getSuit());
                    });
                    buildCardVisuals();
                }
                else if (sortNumberButton.isClicked(mousePosInt)) {
                    std::sort(hand.begin(), hand.end(), [](const Card& a, const Card& b) {
                        if (a.getRank() == b.getRank())
                            return static_cast<int>(a.getSuit()) < static_cast<int>(b.getSuit());
                        return a.getRank() < b.getRank();
                    });
                    buildCardVisuals();
                }
                else {
                    // Toggle card selection.
                    for (auto& cv : cardVisuals) {
                        if (cv.shape.getGlobalBounds().contains(mousePos)) {
                            cv.selected = !cv.selected;
                            if (cv.selected)
                                cv.shape.setFillColor(sf::Color::Yellow);
                            else
                                cv.shape.setFillColor(sf::Color::White);
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(0, 100, 0)); // Dark-green background.
        if (!gameOver) {
            window.draw(scoreText);
            window.draw(handsText);
            window.draw(discardText);
            for (auto& cv : cardVisuals) {
                window.draw(cv.shape);
                window.draw(cv.text);
            }
            submitButton.draw(window);
            sortSuitButton.draw(window);
            sortNumberButton.draw(window);
            discardButton.draw(window);
        } else {
            gameText.setString(gameMessage + "  Final Score: " + std::to_string(totalScore));
            window.draw(gameText);
        }
        window.display();
    }
    return 0;
}
