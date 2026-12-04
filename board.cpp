#include "board.h"
#include <iostream>

Board::Board() { reset(); }

void Board::reset() {
    for (int i = 0; i < 9; ++i) cells_[i] = ' ';
}

void Board::display() const {
    std::cout << '\n';
    for (int i = 0; i < 9; ++i) {
        char shown = cells_[i] == ' ' ? static_cast<char>('1' + i) : cells_[i];
        std::cout << ' ' << shown << ' ';
        if (i % 3 != 2) std::cout << '|';
        else if (i != 8) std::cout << "\n---+---+---\n";
        else std::cout << "\n\n";
    }
}

bool Board::isAvailable(int position) const {
    return position >= 1 && position <= 9 && cells_[position - 1] == ' ';
}

bool Board::place(int position, char symbol) {
    if (!isAvailable(position) || (symbol != 'X' && symbol != 'O')) return false;
    cells_[position - 1] = symbol;
    return true;
}

bool Board::hasWon(char symbol) const {
    if (symbol != 'X' && symbol != 'O') return false;
    const int lines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8}, {0,3,6},
        {1,4,7}, {2,5,8}, {0,4,8}, {2,4,6}
    };
    for (int i = 0; i < 8; ++i) {
        if (cells_[lines[i][0]] == symbol && cells_[lines[i][1]] == symbol &&
            cells_[lines[i][2]] == symbol) return true;
    }
    return false;
}

bool Board::isFull() const {
    for (int i = 0; i < 9; ++i) if (cells_[i] == ' ') return false;
    return true;
}

std::vector<int> Board::availableMoves() const {
    std::vector<int> moves;
    for (int i = 1; i <= 9; ++i) if (isAvailable(i)) moves.push_back(i);
    return moves;
}
