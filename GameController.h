#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "GameModel.h"
#include "GameView.h"

class GameController {
private:
    GameModel model;
    GameView view;
    bool isRunning;
    bool isAIMode;

    void handlePlayerMove();
    void handleAIMove();
    bool isValidInput(int row, int col);
    void processGameLoop();

public:
    GameController();
    void startGame();
    bool selectGameMode();
    void resetGame();
};

#endif
