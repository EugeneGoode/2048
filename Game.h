#pragma once
#include <vector>
#include "Direction.h"

struct Game {
    std::vector<std::vector<int>> board;
    int score;
    int size;

    void addTiles();
    bool isGameOver();
    void PrintBoard();
    bool equalBoards(const std::vector<std::vector<int>>& first, const std::vector<std::vector<int>>& second);
    std::vector<int> shifter(std::vector<int> starter, bool JustChecking);
    void sendToShifter(Direction dir, bool JustChecking = false);
};