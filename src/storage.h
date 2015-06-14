#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include "deck.h"

/*
 * Simple file format for .deck files:
 *
 * First line: deck name
 * Then pairs of lines:
 *   FRONT: <question text>
 *   BACK: <answer text>
 *   CORRECT: <count>
 *   WRONG: <count>
 *   ---
 *
 * Nothing fancy. Plain text so you can edit by hand if needed.
 */
class Storage {
public:
    static Deck loadDeck(const std::string& filepath);
    static void saveDeck(const Deck& deck, const std::string& directory);
};

#endif
