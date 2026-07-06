#include "Board.h"

Board::Board() {
    reset();
}

void Board::reset() {
    grid = std::vector<std::vector<Player>>(SIZE, std::vector<Player>(SIZE, Player::NONE));
}

bool Board::placeMark(int row, int col, Player player) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }
    if (grid[row][col] != Player::NONE) {
        return false;
    }
    grid[row][col] = player;
    return true;
}

Player Board::checkWinner() const {
    // 检查行
    for (int i = 0; i < SIZE; i++) {
        if (grid[i][0] != Player::NONE &&
            grid[i][0] == grid[i][1] &&
            grid[i][1] == grid[i][2]) {
            return grid[i][0];
        }
    }

    // 检查列
    for (int i = 0; i < SIZE; i++) {
        if (grid[0][i] != Player::NONE &&
            grid[0][i] == grid[1][i] &&
            grid[1][i] == grid[2][i]) {
            return grid[0][i];
        }
    }

    // 检查对角线
    if (grid[0][0] != Player::NONE &&
        grid[0][0] == grid[1][1] &&
        grid[1][1] == grid[2][2]) {
        return grid[0][0];
    }

    if (grid[0][2] != Player::NONE &&
        grid[0][2] == grid[1][1] &&
        grid[1][1] == grid[2][0]) {
        return grid[0][2];
    }

    return Player::NONE;
}

bool Board::isFull() const {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == Player::NONE) {
                return false;
            }
        }
    }
    return true;
}

Player Board::getCell(int row, int col) const {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return Player::NONE;
    }
    return grid[row][col];
}

std::vector<std::vector<Player>> Board::getGrid() const {
    return grid;
}