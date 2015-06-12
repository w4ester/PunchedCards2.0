#include "deck.h"
#include "storage.h"
#include <dirent.h>
#include <cstring>

void DeckManager::loadAllDecks(const std::string& directory) {
    DIR* dir = opendir(directory.c_str());
    if (!dir) return;

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        std::string filename(entry->d_name);
        // Look for .deck files
        if (filename.length() > 5 &&
            filename.substr(filename.length() - 5) == ".deck") {
            std::string filepath = directory + "/" + filename;
            Deck deck = Storage::loadDeck(filepath);
            if (!deck.empty() || !deck.getName().empty()) {
                decks.push_back(deck);
            }
        }
    }
    closedir(dir);
}
