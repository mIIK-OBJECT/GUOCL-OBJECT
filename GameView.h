#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include "GameModel.h"
#include <iostream>
#include <string>

class GameView {
public:
    void displayBoard(const GameModel& model);
    void displayCurrentPlayer(const GameModel& model);
    void displayResult(const GameModel& model);
    void displayWelcome();
    void displayMessage(const std::string& message);
    void clearScreen();
    void displayGameState(const GameModel& model);
};

#endif
