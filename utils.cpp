#include "Utils.h"
#include <conio.h>

Direction Utils::getInput() {
    char input = _getch();
    switch (input) {
    case 'w': return UP;
    case 's': return DOWN;
    case 'a': return LEFT;
    case 'd': return RIGHT;
    default:  return NONE;
    }
}