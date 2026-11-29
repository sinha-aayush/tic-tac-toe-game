#include "Game.h"
#include <cctype>
#include <iostream>
#include <string>

std::optional<int> Game::readMove() const {
    std::string line;
    while (true) {
        std::cout << "Player " << current_ << ", enter a position (1-9): ";
        if (!std::getline(std::cin, line)) return std::nullopt;

        try {
            std::size_t used = 0;
            int move = std::stoi(line, &used);
            // allow trailing spaces, but nothing else ("5abc" is rejected)
            while (used < line.size() &&
                   std::isspace(static_cast<unsigned char>(line[used]))) {
                ++used;
            }
            if (used == line.size()) return move;
        } catch (const std::exception&) {
            // not a number, or too big: fall through to the message
        }
        std::cout << "Please type a single number.\n";
    }
}

bool Game::askPlayAgain() const {
    std::string line;
    while (true) {
        std::cout << "Play again? (y/n): ";
        if (!std::getline(std::cin, line)) return false;
        if (line == "y" || line == "Y") return true;
        if (line == "n" || line == "N") return false;
        std::cout << "Please type y or n.\n";
    }
}

void Game::switchPlayer() {
    current_ = (current_ == 'X') ? 'O' : 'X';
}

void Game::printScore() const {
    std::cout << "\nScore -> X: " << winsX_
              << "  O: " << winsO_
              << "  Draws: " << draws_ << "\n\n";
}

bool Game::playRound() {
    board_.reset();

    while (true) {
        board_.display();

        auto move = readMove();
        if (!move) return false;   // input closed, quit

        if (!board_.place(*move, current_)) {
            std::cout << "Invalid move, that spot is taken or out of range. Try again.\n";
            continue;
        }

        if (board_.hasWon(current_)) {
            board_.display();
            std::cout << "Player " << current_ << " wins!\n";
            (current_ == 'X' ? winsX_ : winsO_)++;
            return true;
        }

        if (board_.isFull()) {
            board_.display();
            std::cout << "It's a draw!\n";
            ++draws_;
            return true;
        }

        switchPlayer();
    }
}

void Game::run() {
    std::cout << "=== Tic-Tac-Toe ===\n";
    std::cout << "Positions:\n 1 | 2 | 3\n---+---+---\n 4 | 5 | 6\n---+---+---\n 7 | 8 | 9\n";

    while (true) {
        current_ = starter_;
        if (!playRound()) break;

        printScore();
        if (!askPlayAgain()) break;

        starter_ = (starter_ == 'X') ? 'O' : 'X';   // alternate who starts
    }

    std::cout << "Thanks for playing!\n";
}