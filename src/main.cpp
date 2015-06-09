#include <iostream>
#include <string>
#include "ui.h"
#include "deck.h"
#include "storage.h"

int main(int argc, char* argv[]) {
    // Load all decks from the decks/ directory
    DeckManager manager;
    manager.loadAllDecks("decks");

    // Fire up ncurses
    UI ui;
    ui.init();

    bool running = true;
    while (running) {
        int choice = ui.showMainMenu(manager.getDeckNames());

        switch (choice) {
            case 0: // Browse decks
                {
                    int deckIdx = ui.showDeckPicker(manager.getDeckNames());
                    if (deckIdx >= 0 && deckIdx < (int)manager.getDeckCount()) {
                        ui.browseDeck(manager.getDeck(deckIdx));
                    }
                }
                break;

            case 1: // Quiz mode
                {
                    int deckIdx = ui.showDeckPicker(manager.getDeckNames());
                    if (deckIdx >= 0 && deckIdx < (int)manager.getDeckCount()) {
                        ui.runQuiz(manager.getDeck(deckIdx));
                    }
                }
                break;

            case 2: // Create new card
                {
                    int deckIdx = ui.showDeckPicker(manager.getDeckNames());
                    if (deckIdx >= 0 && deckIdx < (int)manager.getDeckCount()) {
                        Deck& deck = manager.getDeck(deckIdx);
                        Card newCard = ui.createCardPrompt();
                        if (!newCard.front.empty()) {
                            deck.addCard(newCard);
                            Storage::saveDeck(deck, "decks");
                        }
                    }
                }
                break;

            case 3: // Create new deck
                {
                    std::string name = ui.getStringInput("New deck name: ");
                    if (!name.empty()) {
                        Deck newDeck(name);
                        manager.addDeck(newDeck);
                        Storage::saveDeck(newDeck, "decks");
                    }
                }
                break;

            case 4: // Quit
                running = false;
                break;
        }
    }

    ui.shutdown();
    return 0;
}
