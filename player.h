#ifndef PLAYER_H
#define PLAYER_H
#include "board.h"

// All player types share an interface, but choose moves differently.
class Player {
public:
    explicit Player(char symbol);
    virtual ~Player() = default;
    char symbol() const;
    virtual int chooseMove(const Board& board) const = 0;
protected:
    char symbol_;
};

class HumanPlayer : public Player {
public:
    explicit HumanPlayer(char symbol);
    int chooseMove(const Board& board) const override;
};

class RandomPlayer : public Player {
public:
    explicit RandomPlayer(char symbol);
    int chooseMove(const Board& board) const override;
};

class StrategicPlayer : public Player {
public:
    explicit StrategicPlayer(char symbol);
    int chooseMove(const Board& board) const override;
private:
    int findWinningMove(const Board& board, char symbol) const;
};
#endif
