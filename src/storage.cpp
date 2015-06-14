#include "storage.h"
#include <fstream>
#include <iostream>

Deck Storage::loadDeck(const std::string& filepath) {
    std::ifstream file(filepath);
    Deck deck;

    if (!file.is_open()) {
        std::cerr << "Could not open: " << filepath << std::endl;
        return deck;
    }

    // First line is deck name
    std::string name;
    std::getline(file, name);
    deck.setName(name);

    std::string line;
    while (std::getline(file, line)) {
        if (line.substr(0, 7) == "FRONT: ") {
            Card card;
            card.front = line.substr(7);

            if (std::getline(file, line) && line.substr(0, 6) == "BACK: ") {
                card.back = line.substr(6);
            }
            if (std::getline(file, line) && line.substr(0, 9) == "CORRECT: ") {
                card.timesCorrect = std::stoi(line.substr(9));
            }
            if (std::getline(file, line) && line.substr(0, 7) == "WRONG: ") {
                card.timesWrong = std::stoi(line.substr(7));
            }
            // Skip the --- separator
            std::getline(file, line);

            deck.addCard(card);
        }
    }

    file.close();
    return deck;
}

void Storage::saveDeck(const Deck& deck, const std::string& directory) {
    // Filename from deck name, lowercase, replace spaces with underscores
    std::string filename = deck.getName();
    for (auto& c : filename) {
        if (c == ' ') c = '_';
        else c = tolower(c);
    }
    filename = directory + "/" + filename + ".deck";

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not write: " << filename << std::endl;
        return;
    }

    file << deck.getName() << "\n";

    for (size_t i = 0; i < deck.size(); ++i) {
        const Card& card = deck.getCard(i);
        file << "FRONT: " << card.front << "\n";
        file << "BACK: " << card.back << "\n";
        file << "CORRECT: " << card.timesCorrect << "\n";
        file << "WRONG: " << card.timesWrong << "\n";
        file << "---\n";
    }

    file.close();
}
