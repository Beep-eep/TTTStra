#include "game.h"
#include <iostream>
#include <sstream>
#include <string>

Game::Game() : xWins_(0), oWins_(0), draws_(0) {}

int Game::readMode() const {
    std::string line;
    while (true) {
        std::cout << "\n====== TIC-TAC-TOE ======\n"
                  << "1. Human vs. Human\n"
                  << "2. Human vs. Random Computer\n"
                  << "3. Human vs. Strategic Computer\n"
                  << "4. Exit\nSelect mode: ";
        if (!std::getline(std::cin, line)) return 4;
        std::stringstream input(line);
        int mode;
        char extra;
        if ((input >> mode) && !(input >> extra) && mode >= 1 && mode <= 4) return mode;
        std::cout << "Invalid selection. Try again.\n";
    }
}

void Game::play(Player& x, Player& o) {
    board_.reset();
    Player* current = &x;
    board_.display();
    while (true) {
        // Runtime polymorphism: the actual player type determines chooseMove().
        int move = current->chooseMove(board_);
        if (move == 0) {
            std::cout << "Round cancelled.\n";
            return;
        }
        if (!board_.place(move, current->symbol())) {
            std::cout << "Invalid move. Try again.\n";
            continue;
        }
        board_.display();
        if (board_.hasWon(current->symbol())) {
            std::cout << "Player " << current->symbol() << " wins!\n";
            if (current->symbol() == 'X') ++xWins_;
            else ++oWins_;
            return;
        }
        if (board_.isFull()) {
            std::cout << "It's a draw!\n";
            ++draws_;
            return;
        }
        current = (current == &x) ? &o : &x;
    }
}

void Game::showScore() const {
    std::cout << "Session score: X wins: " << xWins_ << " | O wins: " << oWins_
              << " | Draws: " << draws_ << '\n';
}

void Game::run() {
    HumanPlayer x('X'), human('O');
    RandomPlayer random('O');
    StrategicPlayer strategic('O');
    while (true) {
        int mode = readMode();
        if (mode == 4) break;
        if (mode == 1) play(x, human);
        else if (mode == 2) play(x, random);
        else play(x, strategic);
        showScore();
    }
    std::cout << "Goodbye!\n";
}
