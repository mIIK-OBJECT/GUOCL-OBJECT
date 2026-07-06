#include "GameView.h"

void GameView::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void GameView::displayWelcome() {
    std::cout << "======================================" << std::endl;
    std::cout << "      欢迎来到井字棋游戏！" << std::endl;
    std::cout << "======================================" << std::endl;
    std::cout << "玩家1: X (先手)" << std::endl;
    std::cout << "玩家2: O (后手)" << std::endl;
    std::cout << "输入格式: 行号 列号 (0-2)" << std::endl;
    std::cout << "======================================" << std::endl;
    std::cout << std::endl;
}

void GameView::displayBoard(const GameModel& model) {
    Board board = model.getBoard();
    auto grid = board.getGrid();

    std::cout << "   0   1   2" << std::endl;
    std::cout << "  -----------" << std::endl;
    for (int i = 0; i < 3; i++) {
        std::cout << i << " ";
        for (int j = 0; j < 3; j++) {
            std::cout << "| ";
            if (grid[i][j] == Player::PLAYER1) {
                std::cout << "X";
            }
            else if (grid[i][j] == Player::PLAYER2) {
                std::cout << "O";
            }
            else {
                std::cout << " ";
            }
            std::cout << " ";
        }
        std::cout << "|" << std::endl;
        if (i < 2) {
            std::cout << "  -----------" << std::endl;
        }
    }
    std::cout << "  -----------" << std::endl;
    std::cout << std::endl;
}

void GameView::displayCurrentPlayer(const GameModel& model) {
    if (model.getState() == GameState::PLAYING) {
        Player current = model.getCurrentPlayer();
        std::string symbol = model.getPlayerSymbol(current);
        std::cout << "当前玩家: " << symbol << " (";
        if (current == Player::PLAYER1) {
            std::cout << "玩家1";
        }
        else {
            std::cout << "玩家2";
        }
        std::cout << ")" << std::endl;
    }
}

void GameView::displayResult(const GameModel& model) {
    std::cout << std::endl;
    std::cout << "======================================" << std::endl;

    if (model.getState() == GameState::WINNER) {
        Player winner = model.getWinner();
        std::string symbol = model.getPlayerSymbol(winner);
        std::cout << "   ?? 游戏结束！玩家 " << symbol << " 获胜！ ??" << std::endl;
    }
    else if (model.getState() == GameState::DRAW) {
        std::cout << "   ?? 游戏结束！平局！" << std::endl;
    }

    std::cout << "======================================" << std::endl;
    std::cout << std::endl;
}

void GameView::displayMessage(const std::string& message) {
    std::cout << message << std::endl;
}

void GameView::displayGameState(const GameModel& model) {
    displayBoard(model);
    displayCurrentPlayer(model);
}