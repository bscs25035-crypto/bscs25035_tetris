
// Roll number: bscs25035

#include "collision.h"
#include "pieces.h"

bool canMove(int piece, int x, int y) {
    int r = 0;

    while (r < 4) {
        int c = 0;

        while (c < 4) {
            if (pieces[piece][r][c] == 1) {
                int nx = x + c;
                int ny = y + r;

                if (nx < 0 || nx >= COLS || ny >= ROWS)
                    return false;

                if (ny >= 0 && board[ny][nx] == 1)
                    return false;
            }
            c++;
        }
        r++;
    }

    return true;
}
