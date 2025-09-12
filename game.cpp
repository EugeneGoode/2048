#include "Game.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>

bool Game::equalBoards(const std::vector<std::vector<int>>& first, const std::vector<std::vector<int>>& second) {
    return first == second;
}

void Game::addTiles() {
    std::vector<std::pair<int, int>> emptyTiles;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (board[i][j] == 0) {
                emptyTiles.push_back({ i, j });
            }
        }
    }

    if (emptyTiles.empty()) {
        return;
    }

    auto spot = emptyTiles[rand() % emptyTiles.size()];
    board[spot.first][spot.second] = rand() % 10 == 0 ? 4 : 2;
}

void Game::PrintBoard() {
    std::cout << std::endl;
    std::string border(size * 6, '_');
    std::cout << border << std::endl;
    for (auto& row : board) {
        for (auto val : row) {
            std::cout << "|";
            if (val == 0) {
                std::cout << "  .  ";
            }
            else {
                std::cout << "  " << val << "  ";
            }
        }
        std::cout << "|" << std::endl;
        std::cout << border << std::endl;
    }
    std::cout << "Score: " << score << std::endl;
}

bool Game::isGameOver() {
    std::vector<std::vector<int>> currentBoard = board;

    for (const auto& row : currentBoard) {
        for (int val : row) {
            if (val == 2048) {
                std::cout << "You win!" << std::endl;
                return true;
            }
        }
    }

    bool noMoves = true;
    for (Direction dir : {UP, DOWN, LEFT, RIGHT}) {
        auto copyBoard = *this;
        copyBoard.sendToShifter(dir, true);
        if (!equalBoards(currentBoard, copyBoard.board)) {
            noMoves = false;
            break;
        }
    }

    if (noMoves) {
        std::cout << "Game Over!" << std::endl;
        return true;
    }
    return false;
}

void Game::sendToShifter(Direction dir, bool JustChecking) {
    auto previousBoard = board;

    switch (dir) {
    case LEFT:
        for (int i = 0; i < size; i++) {
            board[i] = shifter(board[i], JustChecking);
        }
        break;
    case RIGHT:
        for (int i = 0; i < size; i++) {
            std::vector<int> temp;
            for (int j = 0; j < size; j++) temp.push_back(board[i][j]);
            std::reverse(temp.begin(), temp.end());
            temp = shifter(temp, JustChecking);
            std::reverse(temp.begin(), temp.end());
            board[i] = temp;
        }
        break;
    case UP:
        for (int i = 0; i < size; i++) {
            std::vector<int> temp;
            for (int j = 0; j < size; j++) temp.push_back(board[j][i]);
            temp = shifter(temp, JustChecking);
            for (int j = 0; j < size; j++) board[j][i] = temp[j];
        }
        break;
    case DOWN:
        for (int i = 0; i < size; i++) {
            std::vector<int> temp;
            for (int j = 0; j < size; j++) temp.push_back(board[j][i]);
            std::reverse(temp.begin(), temp.end());
            temp = shifter(temp, JustChecking);
            std::reverse(temp.begin(), temp.end());
            for (int j = 0; j < size; j++) board[j][i] = temp[j];
        }
        break;
    default:
        break;
    }

    if (!JustChecking && !equalBoards(previousBoard, board)) {
        addTiles();
    }
}

std::vector<int> Game::shifter(std::vector<int> starter, bool JustChecking) {
    std::vector<int> ender;

    for (int val : starter) {
        if (val != 0) ender.push_back(val);
    }
    ender.resize(size, 0);

    for (int i = 0; i < size - 1; i++) {
        if (ender[i] != 0 && ender[i] == ender[i + 1]) {
            if (!JustChecking) {
                score += ender[i] * 2;
            }
            ender[i] *= 2;
            ender.erase(ender.begin() + i + 1);
            ender.push_back(0);
        }
    }
    return ender;
}