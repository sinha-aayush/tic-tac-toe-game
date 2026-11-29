#pragma once
#include "Board.h"
#include <optional>

class Game {
public:
    void run();

private:
    Board board_;
    char current_ = 'X';
    char starter_ = 'X';
    int winsX_ = 0;
    int winsO_ = 0;
    int draws_ = 0;

    std::optional<int> readMove() const;   // empty if input closed
    bool askPlayAgain() const;
    bool playRound();                      // false if input closed
    void printScore() const;
    void switchPlayer();
};