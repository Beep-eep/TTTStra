#ifndef BOARD_H
#define BOARD_H
#include <vector>

class Board {
public:
    Board();
    void reset();
    void display() const;
    bool isAvailable(int position) const;
    bool place(int position, char symbol);
    bool hasWon(char symbol) const;
    bool isFull() const;
    std::vector<int> availableMoves() const;
private:
    char cells_[9];
};
#endif
