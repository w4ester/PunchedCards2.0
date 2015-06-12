#ifndef DECK_H
#define DECK_H

#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "card.h"

class Deck {
public:
    Deck() {}
    Deck(const std::string& name) : deckName(name) {}

    void addCard(const Card& card) {
        cards.push_back(card);
    }

    void removeCard(size_t index) {
        if (index < cards.size()) {
            cards.erase(cards.begin() + index);
        }
    }

    Card& getCard(size_t index) { return cards[index]; }
    const Card& getCard(size_t index) const { return cards[index]; }

    size_t size() const { return cards.size(); }
    bool empty() const { return cards.empty(); }

    const std::string& getName() const { return deckName; }
    void setName(const std::string& name) { deckName = name; }

    std::vector<Card>& getCards() { return cards; }
    const std::vector<Card>& getCards() const { return cards; }

    // Shuffle for quiz mode
    void shuffle() {
        srand(time(NULL));
        for (size_t i = cards.size() - 1; i > 0; --i) {
            size_t j = rand() % (i + 1);
            std::swap(cards[i], cards[j]);
        }
    }

private:
    std::string deckName;
    std::vector<Card> cards;
};

// Manages multiple decks
class DeckManager {
public:
    void loadAllDecks(const std::string& directory);
    void addDeck(const Deck& deck) { decks.push_back(deck); }

    Deck& getDeck(size_t index) { return decks[index]; }
    size_t getDeckCount() const { return decks.size(); }

    std::vector<std::string> getDeckNames() const {
        std::vector<std::string> names;
        for (const auto& d : decks) {
            names.push_back(d.getName());
        }
        return names;
    }

private:
    std::vector<Deck> decks;
};

#endif
