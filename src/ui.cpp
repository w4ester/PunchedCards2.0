#include "ui.h"
#include "deck.h"
#include <sstream>
#include <cstring>

// Color pairs
#define CP_NORMAL    1
#define CP_HIGHLIGHT 2
#define CP_CARD_FRONT 3
#define CP_CARD_BACK 4
#define CP_STATUS    5
#define CP_CORRECT   6
#define CP_WRONG     7
#define CP_TITLE     8

UI::UI() : mainWin(NULL), cardWin(NULL), statusWin(NULL),
           screenH(0), screenW(0) {}

UI::~UI() {
    shutdown();
}

void UI::init() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0); // hide cursor

    getmaxyx(stdscr, screenH, screenW);
    initColors();

    // Main window fills most of the screen
    mainWin = newwin(screenH - 3, screenW, 0, 0);
    keypad(mainWin, TRUE);

    // Status bar at bottom
    statusWin = newwin(3, screenW, screenH - 3, 0);

    refresh();
}

void UI::shutdown() {
    if (mainWin) { delwin(mainWin); mainWin = NULL; }
    if (cardWin) { delwin(cardWin); cardWin = NULL; }
    if (statusWin) { delwin(statusWin); statusWin = NULL; }
    endwin();
}

void UI::initColors() {
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(CP_NORMAL,    COLOR_WHITE,  -1);
        init_pair(CP_HIGHLIGHT, COLOR_BLACK,  COLOR_CYAN);
        init_pair(CP_CARD_FRONT, COLOR_YELLOW, -1);
        init_pair(CP_CARD_BACK, COLOR_GREEN,  -1);
        init_pair(CP_STATUS,    COLOR_BLACK,  COLOR_WHITE);
        init_pair(CP_CORRECT,   COLOR_GREEN,  -1);
        init_pair(CP_WRONG,     COLOR_RED,    -1);
        init_pair(CP_TITLE,     COLOR_CYAN,   -1);
    }
}

void UI::drawBorder(WINDOW* win, const std::string& title) {
    box(win, 0, 0);
    if (!title.empty()) {
        int maxW = getmaxx(win);
        int titleStart = (maxW - title.length() - 4) / 2;
        if (titleStart < 1) titleStart = 1;
        wattron(win, COLOR_PAIR(CP_TITLE) | A_BOLD);
        mvwprintw(win, 0, titleStart, "[ %s ]", title.c_str());
        wattroff(win, COLOR_PAIR(CP_TITLE) | A_BOLD);
    }
}

void UI::showStatus(const std::string& msg) {
    werase(statusWin);
    wattron(statusWin, COLOR_PAIR(CP_STATUS));
    for (int i = 0; i < screenW; ++i) {
        mvwaddch(statusWin, 1, i, ' ');
    }
    mvwprintw(statusWin, 1, 2, "%s", msg.c_str());
    wattroff(statusWin, COLOR_PAIR(CP_STATUS));
    wrefresh(statusWin);
}

int UI::menuSelect(const std::vector<std::string>& items, const std::string& title) {
    int selected = 0;
    int ch;

    while (true) {
        werase(mainWin);
        drawBorder(mainWin, title);

        for (size_t i = 0; i < items.size(); ++i) {
            if ((int)i == selected) {
                wattron(mainWin, COLOR_PAIR(CP_HIGHLIGHT));
                mvwprintw(mainWin, i + 2, 3, " > %s ", items[i].c_str());
                wattroff(mainWin, COLOR_PAIR(CP_HIGHLIGHT));
            } else {
                mvwprintw(mainWin, i + 2, 3, "   %s", items[i].c_str());
            }
        }

        wrefresh(mainWin);
        ch = wgetch(mainWin);

        switch (ch) {
            case KEY_UP:
                if (selected > 0) selected--;
                break;
            case KEY_DOWN:
                if (selected < (int)items.size() - 1) selected++;
                break;
            case '\n':
            case KEY_ENTER:
                return selected;
            case 'q':
            case 27: // ESC
                return -1;
        }
    }
}

int UI::showMainMenu(const std::vector<std::string>& deckNames) {
    std::vector<std::string> items;
    items.push_back("Browse Decks (" + std::to_string(deckNames.size()) + " loaded)");
    items.push_back("Quiz Mode");
    items.push_back("Create New Card");
    items.push_back("Create New Deck");
    items.push_back("Quit");

    showStatus("PunchedCards 2.0 - Arrow keys to navigate, Enter to select, Q to quit");
    return menuSelect(items, "PunchedCards 2.0");
}

int UI::showDeckPicker(const std::vector<std::string>& deckNames) {
    if (deckNames.empty()) {
        showStatus("No decks loaded! Create one first or add .deck files to decks/");
        wgetch(mainWin);
        return -1;
    }
    showStatus("Pick a deck - ESC to go back");
    return menuSelect(deckNames, "Select Deck");
}

void UI::drawCard(const Card& card, bool showBack) {
    int cardH = screenH - 8;
    int cardW = screenW - 10;
    int startY = 3;
    int startX = 5;

    if (cardWin) delwin(cardWin);
    cardWin = newwin(cardH, cardW, startY, startX);
    keypad(cardWin, TRUE);

    werase(cardWin);

    if (showBack) {
        drawBorder(cardWin, "ANSWER");
        wattron(cardWin, COLOR_PAIR(CP_CARD_BACK) | A_BOLD);
        // Word wrap the back text
        int row = 3;
        int col = 4;
        int maxCol = cardW - 6;
        for (size_t i = 0; i < card.back.length(); ++i) {
            if (col >= maxCol || card.back[i] == '\n') {
                row++;
                col = 4;
                if (card.back[i] == '\n') continue;
            }
            mvwaddch(cardWin, row, col++, card.back[i]);
        }
        wattroff(cardWin, COLOR_PAIR(CP_CARD_BACK) | A_BOLD);
    } else {
        drawBorder(cardWin, "QUESTION");
        wattron(cardWin, COLOR_PAIR(CP_CARD_FRONT) | A_BOLD);
        int row = 3;
        int col = 4;
        int maxCol = cardW - 6;
        for (size_t i = 0; i < card.front.length(); ++i) {
            if (col >= maxCol || card.front[i] == '\n') {
                row++;
                col = 4;
                if (card.front[i] == '\n') continue;
            }
            mvwaddch(cardWin, row, col++, card.front[i]);
        }
        wattroff(cardWin, COLOR_PAIR(CP_CARD_FRONT) | A_BOLD);
    }

    // Show stats at bottom of card
    if (card.timesCorrect > 0 || card.timesWrong > 0) {
        std::ostringstream stats;
        stats << "Correct: " << card.timesCorrect
              << " | Wrong: " << card.timesWrong
              << " | Accuracy: " << (int)card.getAccuracy() << "%";
        mvwprintw(cardWin, cardH - 2, 4, "%s", stats.str().c_str());
    }

    wrefresh(cardWin);
}

void UI::browseDeck(Deck& deck) {
    if (deck.empty()) {
        showStatus("This deck is empty! Add some cards first.");
        wgetch(mainWin);
        return;
    }

    size_t current = 0;
    bool showBack = false;

    while (true) {
        std::ostringstream status;
        status << "Card " << (current + 1) << "/" << deck.size()
               << " - Left/Right to navigate, Space to flip, Q to go back";
        showStatus(status.str());

        drawCard(deck.getCard(current), showBack);

        int ch = wgetch(cardWin);
        switch (ch) {
            case KEY_LEFT:
                if (current > 0) {
                    current--;
                    showBack = false;
                }
                break;
            case KEY_RIGHT:
                if (current < deck.size() - 1) {
                    current++;
                    showBack = false;
                }
                break;
            case ' ': // spacebar to flip
                showBack = !showBack;
                break;
            case 'q':
            case 27:
                if (cardWin) { delwin(cardWin); cardWin = NULL; }
                return;
        }
    }
}

void UI::runQuiz(Deck& deck) {
    if (deck.empty()) {
        showStatus("Can't quiz on an empty deck!");
        wgetch(mainWin);
        return;
    }

    deck.shuffle();
    int correct = 0;
    int total = deck.size();

    for (size_t i = 0; i < deck.size(); ++i) {
        Card& card = deck.getCard(i);

        std::ostringstream status;
        status << "Question " << (i + 1) << "/" << total
               << " - Space to reveal answer";
        showStatus(status.str());

        // Show front
        drawCard(card, false);
        wgetch(cardWin);

        // Show back
        showStatus("Did you get it right? Y = correct, N = wrong, Q = quit quiz");
        drawCard(card, true);

        int ch = wgetch(cardWin);
        if (ch == 'y' || ch == 'Y') {
            card.timesCorrect++;
            correct++;
            wattron(statusWin, COLOR_PAIR(CP_CORRECT));
            showStatus("Correct!");
            wattroff(statusWin, COLOR_PAIR(CP_CORRECT));
        } else if (ch == 'q' || ch == 'Q' || ch == 27) {
            break;
        } else {
            card.timesWrong++;
            wattron(statusWin, COLOR_PAIR(CP_WRONG));
            showStatus("Wrong - keep studying!");
            wattroff(statusWin, COLOR_PAIR(CP_WRONG));
        }

        // Brief pause to see result
        napms(500);
    }

    // Show final score
    std::ostringstream result;
    result << "Quiz complete! Score: " << correct << "/" << total
           << " (" << (total > 0 ? (correct * 100 / total) : 0)
           << "%) - Press any key";
    showStatus(result.str());
    wgetch(mainWin);

    // Save updated stats
    Storage::saveDeck(deck, "decks");

    if (cardWin) { delwin(cardWin); cardWin = NULL; }
}

Card UI::createCardPrompt() {
    Card card;
    card.front = getStringInput("Card front (question/term): ");
    if (!card.front.empty()) {
        card.back = getStringInput("Card back (answer/definition): ");
    }
    return card;
}

std::string UI::getStringInput(const std::string& prompt) {
    werase(mainWin);
    drawBorder(mainWin, "Input");

    echo();
    curs_set(1);

    char buf[256];
    memset(buf, 0, sizeof(buf));

    mvwprintw(mainWin, 3, 4, "%s", prompt.c_str());
    wrefresh(mainWin);
    mvwgetnstr(mainWin, 4, 4, buf, 250);

    noecho();
    curs_set(0);

    return std::string(buf);
}
