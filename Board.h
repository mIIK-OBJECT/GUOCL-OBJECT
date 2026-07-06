#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <string>

enum class Player { NONE = 0, PLAYER1 = 1, PLAYER2 = 2 };

class Board {
private:
    std::vector<std::vector<Player>> grid;
    static const int SIZE = 3;

public:
    Board();
    bool placeMark(int row, int col, Player player);
    Player checkWinner() const;
    bool isFull() const;
    Player getCell(int row, int col) const;
    void reset();
    std::vector<std::vector<Player>> getGrid() const;
};

#endif