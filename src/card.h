#ifndef CARD_H
#define CARD_H

#include <string>

struct Card {
    std::string front;  // question / term
    std::string back;   // answer / definition
    int timesCorrect;
    int timesWrong;

    Card() : timesCorrect(0), timesWrong(0) {}
    Card(const std::string& f, const std::string& b)
        : front(f), back(b), timesCorrect(0), timesWrong(0) {}

    float getAccuracy() const {
        int total = timesCorrect + timesWrong;
        if (total == 0) return 0.0f;
        return (float)timesCorrect / total * 100.0f;
    }
};

#endif
