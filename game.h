#ifndef GAME_H
#define GAME_H
#include "board.h"
#include "player.h"

class Game {
public:
    Game();
    void run();
private:
    Board board_;
    int xWins_, oWins_, draws_;
    int readMode() const;
    void play(Player& x, Player& o);
    void showScore() const;
};
#endif
