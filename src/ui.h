#ifndef UI_H
#define UI_H

#include <ncurses.h>
#include <string>
#include <vector>
#include "card.h"

// Forward declare to avoid circular includes
class Deck;

class UI {
public:
    UI();
    ~UI();

    void init();
    void shutdown();

    // Main menu - returns selection index
    int showMainMenu(const std::vector<std::string>& deckNames);

    // Deck picker - returns deck index or -1 for cancel
    int showDeckPicker(const std::vector<std::string>& deckNames);

    // Browse cards in a deck - arrow keys to flip through
    void browseDeck(Deck& deck);

    // Quiz mode - show front, user flips, marks correct/wrong
    void runQuiz(Deck& deck);

    // Create a new card interactively
    Card createCardPrompt();

    // Generic string input
    std::string getStringInput(const std::string& prompt);

private:
    WINDOW* mainWin;
    WINDOW* cardWin;
    WINDOW* statusWin;

    int screenH, screenW;

    void initColors();
    void drawBorder(WINDOW* win, const std::string& title);
    void drawCard(const Card& card, bool showBack);
    void showStatus(const std::string& msg);
    int menuSelect(const std::vector<std::string>& items, const std::string& title);
};

#endif
