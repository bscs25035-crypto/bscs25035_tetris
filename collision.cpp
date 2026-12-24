
// Roll number: bscs25035

#include "collision.h"
#include "board.h"

bool canPlace(int shape[4][4], int x, int y) {
    int r = 0;

    while (r < 4) {
        int c = 0;

        while (c < 4) {
            if (shape[r][c] == 1) {
                int nx = x + c;
                int ny = y + r;

                if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS)
                    return false;

                if (board[ny][nx] == 1)
                    return false;
            }

            c++;
        }

        r++;
    }

    return true;
}
