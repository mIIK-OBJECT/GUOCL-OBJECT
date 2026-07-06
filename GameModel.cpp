#include "GameModel.h"

GameModel::GameModel() {
    resetGame();
}

void GameModel::resetGame() {
    board.reset();
    currentPlayer = Player::PLAYER1;
    state = GameState::PLAYING;
    winner = Player::NONE;
    moveCount = 0;
}

bool GameModel::makeMove(int row, int col) {
    if (state != GameState::PLAYING) {
        return false;
    }

    if (!board.placeMark(row, col, currentPlayer)) {
        return false;
    }

    moveCount++;

    // 检查胜负
    Player win = board.checkWinner();
    if (win != Player::NONE) {
        state = GameState::WINNER;
        winner = win;
        return true;
    }

    // 检查平局
    if (board.isFull()) {
        state = GameState::DRAW;
        return true;
    }

    // 切换玩家
    currentPlayer = (currentPlayer == Player::PLAYER1) ? Player::PLAYER2 : Player::PLAYER1;
    return true;
}

Player GameModel::getCurrentPlayer() const {
    return currentPlayer;
}

GameState GameModel::getState() const {
    return state;
}

Player GameModel::getWinner() const {
    return winner;
}

Board GameModel::getBoard() const {
    return board;
}

int GameModel::getMoveCount() const {
    return moveCount;
}

std::string GameModel::getPlayerSymbol(Player player) const {
    if (player == Player::PLAYER1) return "X";
    if (player == Player::PLAYER2) return "O";
    return " ";
}