// Roll number: bscs25035
#include "board.h"

int board[ROWS][COLS] = {};

void clearBoard() {
    int row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            board[row][col] = 0;
            col++;
        }

        row++;
    }
}