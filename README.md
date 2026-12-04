# Project TTTStra — Strategic comptuer tttboard with some customized special setup for tictactoe board

#Run in Codio
    g++ -std=c++11 -Wall -Wextra -pedantic main.cpp board.cpp player.cpp game.cpp -o tictactoe
    ./tictactoe

Select a game mode and enter an available board position from 1 to 9. Enter 0 during a human turn to cancel a round; select 4 in the menu to exit. X always starts. Scores count X/O wins across all modes until the program closes.

## Design
- Board: encapsulates the nine cells, checks valid moves, checks wins/draws and displays the board.
- Player: abstract base class, defines the pure virtual chooseMove interface and a virtual destructor.
- HumanPlayer: obtains validated keyboard input.
- RandomPlayer: randomly selects an empty cell.
- StrategicPlayer: wins immediately if possible, otherwise blocks an immediate win, then prefers the center/corners/edges. This heuristic is not unbeatable.
- Game: manages turns, modes, replay and scores; calls chooseMove through a Player pointer to demonstrate dynamic dispatch.

Game objects are stack allocated; the Player pointer is non-owning. No manual allocation or external libraries are needed. The project uses C++11, basic arrays, vectors, streams, inheritance and polymorphism.

