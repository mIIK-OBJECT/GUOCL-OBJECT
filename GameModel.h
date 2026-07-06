#ifndef GAMEMODEL_H
#define GAMEMODEL_H

#include "Board.h"
#include <string>

enum class GameState { PLAYING, WINNER, DRAW };

class GameModel {
private:
    Board board;
    Player currentPlayer;
    GameState state;
    Player winner;
    int moveCount;

public:
    GameModel();
    bool makeMove(int row, int col);
    void resetGame();
    Player getCurrentPlayer() const;
    GameState getState() const;
    Player getWinner() const;
    Board getBoard() const;
    int getMoveCount() const;
    std::string getPlayerSymbol(Player player) const;
};

#endif#ifndef GAMEMODEL_H
#define GAMEMODEL_H




