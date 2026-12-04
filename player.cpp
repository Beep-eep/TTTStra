#include "player.h"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

Player::Player(char symbol) : symbol_(symbol) {}
char Player::symbol() const { return symbol_; }
HumanPlayer::HumanPlayer(char symbol) : Player(symbol) {}
RandomPlayer::RandomPlayer(char symbol) : Player(symbol) {}
StrategicPlayer::StrategicPlayer(char symbol) : Player(symbol) {}

int HumanPlayer::chooseMove(const Board& board) const {
    std::string line;
    while (true) {
        std::cout << "Player " << symbol_ << ", select position (1-9, 0 to quit): ";
        if (!std::getline(std::cin, line)) return 0;
        std::stringstream input(line);
        int position;
        char extra;
        if ((input >> position) && !(input >> extra)) {
            if (position == 0 || board.isAvailable(position)) return position;
        }
        std::cout << "Invalid or occupied position. Try again.\n";
    }
}

int RandomPlayer::chooseMove(const Board& board) const {
    std::vector<int> moves = board.availableMoves();
    if (moves.empty()) return 0;
    int choice = moves[std::rand() % moves.size()];
    std::cout << "Random computer (" << symbol_ << ") chooses " << choice << '\n';
    return choice;
}

int StrategicPlayer::findWinningMove(const Board& board, char symbol) const {
    for (int move : board.availableMoves()) {
        Board trial = board; // Test the move without changing the real board.
        trial.place(move, symbol);
        if (trial.hasWon(symbol)) return move;
    }
    return 0;
}

int StrategicPlayer::chooseMove(const Board& board) const {
    int choice = findWinningMove(board, symbol_);
    if (choice == 0) choice = findWinningMove(board, symbol_ == 'X' ? 'O' : 'X');
    // Prefer center, then corners, then edges.
    const int preference[9] = {5, 1, 3, 7, 9, 2, 4, 6, 8};
    if (choice == 0) {
        for (int move : preference) {
            if (board.isAvailable(move)) { choice = move; break; }
        }
    }
    if (choice != 0) std::cout << "Strategic computer (" << symbol_ << ") chooses " << choice << '\n';
    return choice;
}
