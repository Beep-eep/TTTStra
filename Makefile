CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -g

.PHONY: all clean
all: tictactoe

tictactoe: main.cpp board.cpp player.cpp game.cpp board.h player.h game.h
	$(CXX) $(CXXFLAGS) main.cpp board.cpp player.cpp game.cpp -o tictactoe

clean:
	rm -f tictactoe
