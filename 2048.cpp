#include <iostream>
#include <vector>
#include <conio.h>
#include <cstdlib>
#include<ctime>
using namespace std;

struct Game {
    static vector<vector<int>> board;
    static int score;
	static int size;
};

int Game::score = 0;
int Game::size = 4;
vector<vector<int>>Game::board(Game::size, vector<int>(Game::size, 0));



enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    NONE
};

bool equalBoards(const vector<vector<int>>& first, const vector<vector<int>>& second) {
	return first == second;
}



void addTiles(vector<vector<int>>& board) {
    vector<pair<int, int>> emptyTiles;

    for (int i = 0; i < Game::size; i++) {
        for (int j = 0; j < Game::size; j++) {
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

void PrintBoard() {
    cout << endl;
    string border(Game::size*6, '_');
    cout << border << endl;
    for (auto& row : Game::board) {
        for (auto val : row) {
            cout << "|";
            if (val == 0) {
                cout << "  .  ";
            } else {
                cout << "  " << val << "  ";
			}
            
        }
		cout << "|" << endl;
        cout << border << endl;
    }
	cout << "Score: " << Game::score << endl;
	
}

Direction getInput() {
	char input = _getch();
    switch (input) {
    case 'w':
        return UP;
    case 's':
        return DOWN;
    case 'a':
		return LEFT;
    case 'd':
		return RIGHT;
    default:
        return NONE;
    }
}


vector<int> shifter(vector<int> starter, bool JustChecking) {

    vector<int> ender = {};


    for (int i = 0; i < Game::size; i++) {
        if (starter.at(i) == 0) {
            continue;
        }
        else {
            ender.push_back(starter.at(i));
        }
    }
    ender.resize(Game::size, 0);


    for (int i = 0; i < Game::size-1; i++) {
        if (ender.at(i + 1) == 0) {
            break;
        }
        else if (ender.at(i) == ender.at(i + 1)) {
            if (!JustChecking) {
                Game::score += ender.at(i) * 2;
			}
            ender.at(i) = ender.at(i) * 2;
            ender.erase(ender.begin() + i + 1);
            ender.push_back(0);
        }
        else {
            continue;
        }
    }
    return ender;
}


vector<vector<int>> sendToShifter(vector<vector<int>> board, Direction dir, bool JustChecking = false) {
    auto previousBoard = board;
    switch (dir) {
    case LEFT:
        for (int i = 0; i < Game::size; i++) {
            board[i] = shifter(board[i], JustChecking);
        }
        break;
    case RIGHT:
        for (int i = 0; i < Game::size; i++) {
            vector<int> temp;
            for (int j = 0; j < Game::size; j++) {
                temp.push_back(board[i][j]);
            }
            reverse(temp.begin(), temp.end());
            temp = shifter(temp, JustChecking);
            reverse(temp.begin(), temp.end());
            board[i] = temp;
        }
        break;
    case UP:
        for (int i = 0; i < Game::size; i++) {
            vector<int> temp;
            for (int j = 0; j < Game::size; j++) temp.push_back(board[j][i]);
            temp = shifter(temp, JustChecking);
            for (int j = 0; j < Game::size; j++) board[j][i] = temp[j];
        }
        break;
    case DOWN:
        for (int i = 0; i < Game::size; i++) {
            vector<int> temp;
            for (int j = 0; j < Game::size; j++) temp.push_back(board[j][i]);
            reverse(temp.begin(), temp.end());
            temp = shifter(temp, JustChecking);
            reverse(temp.begin(), temp.end());
            for (int j = 0; j < Game::size; j++) board[j][i] = temp[j];
        }
        break;
        }
    if (JustChecking == false && !equalBoards(previousBoard, board)) {
        addTiles(board);
    }
    return board;
 }


bool isGameOver() {
	vector<vector<int>> currentBoard = Game::board;
    for (const auto& row : currentBoard) {
        for (int val : row) {
            if (val == 2048) {
                cout << "You win!" << endl;
                return true;
            }
        }
    }
	bool noMoves = true;
    for (Direction dir : {UP, DOWN, LEFT, RIGHT}) {
        if (!equalBoards(currentBoard, sendToShifter(currentBoard, dir, true))) {
			noMoves = false;
            break;
        }
    }
    if (noMoves) {
        cout << "Game Over!" << endl;
        return true;
    }
    else {
        return false;
    }

}


int main() {
    srand(time(0));
	addTiles(Game::board);
    addTiles(Game::board);

    while (true) {
		system("cls");
        PrintBoard();

        if (isGameOver()) {
            break;
		}

		Direction input = getInput();

        if (input == NONE) {
            continue;
		}
		Game::board = sendToShifter(Game::board, input);

    }
    cout << endl;
    system("pause");
}