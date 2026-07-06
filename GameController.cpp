#include "GameController.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

GameController::GameController() : isRunning(false), isAIMode(false) {
    srand(static_cast<unsigned>(time(nullptr)));
}

bool GameController::selectGameMode() {
    std::cout << "请选择游戏模式：" << std::endl;
    std::cout << "1. 双人对战" << std::endl;
    std::cout << "2. 人机对战 (AI简单模式)" << std::endl;
    std::cout << "请输入选择 (1-2): ";

    int choice;
    std::cin >> choice;

    if (choice == 2) {
        isAIMode = true;
        std::cout << "已选择人机对战模式，您将执 X (先手)" << std::endl;
        std::cout << "AI 将执 O (后手)" << std::endl;
        return true;
    }
    else {
        isAIMode = false;
        std::cout << "已选择双人对战模式" << std::endl;
        return true;
    }
}

bool GameController::isValidInput(int row, int col) {
    return (row >= 0 && row < 3 && col >= 0 && col < 3);
}

void GameController::handlePlayerMove() {
    int row, col;
    bool validMove = false;

    while (!validMove) {
        std::cout << "请输入落子位置 (行 列): ";
        std::cin >> row >> col;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            view.displayMessage("输入无效！请输入两个整数。");
            continue;
        }

        if (!isValidInput(row, col)) {
            view.displayMessage("输入超出范围！请输入 0-2 之间的数字。");
            continue;
        }

        if (model.makeMove(row, col)) {
            validMove = true;
        }
        else {
            view.displayMessage("该位置已被占用！请重新选择。");
            view.displayBoard(model);
            view.displayCurrentPlayer(model);
        }
    }
}

void GameController::handleAIMove() {
    Board board = model.getBoard();
    auto grid = board.getGrid();

    // 简单的AI：选择第一个可用的空位
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i][j] == Player::NONE) {
                std::cout << "AI 正在思考..." << std::endl;
                // 模拟AI思考时间
                for (int k = 0; k < 100000000; k++) {
                    // 简单延迟
                }
                if (model.makeMove(i, j)) {
                    std::cout << "AI 在位置 (" << i << ", " << j << ") 落子" << std::endl;
                    return;
                }
            }
        }
    }
}

void GameController::processGameLoop() {
    view.clearScreen();
    view.displayWelcome();

    if (isAIMode) {
        std::cout << "人机对战模式 - 您执 X，AI执 O" << std::endl;
        std::cout << std::endl;
    }

    while (model.getState() == GameState::PLAYING) {
        view.displayGameState(model);

        if (isAIMode && model.getCurrentPlayer() == Player::PLAYER2) {
            handleAIMove();
        }
        else {
            handlePlayerMove();
        }
    }

    // 游戏结束
    view.clearScreen();
    view.displayBoard(model);
    view.displayResult(model);
}

void GameController::startGame() {
    view.clearScreen();
    view.displayWelcome();

    if (!selectGameMode()) {
        return;
    }

    isRunning = true;
    model.resetGame();

    std::cout << std::endl;
    std::cout << "游戏开始！" << std::endl;
    std::cout << "按 Enter 键继续...";
    std::cin.ignore();
    std::cin.get();

    processGameLoop();

    // 询问是否重新开始
    char choice;
    std::cout << "是否重新开始？(y/n): ";
    std::cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        resetGame();
        startGame();
    }
    else {
        std::cout << "感谢游戏！再见！" << std::endl;
    }
}

void GameController::resetGame() {
    model.resetGame();
    view.clearScreen();
}