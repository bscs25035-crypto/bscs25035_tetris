
// Roll number: bscs25035

#include "picture.h"
#include "helper.h"
#include "pieces.h"
#include "board.h"
#include "collision.h"

Picture img;

void drawBoard(int piece, int x, int y) {
    int shown[ROWS][COLS] = {};

    int row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            shown[row][col] = board[row][col];
            col++;
        }
        row++;
    }

    int r = 0;

    while (r < 4) {
        int c = 0;

        while (c < 4) {
            if (pieces[piece][r][c] == 1) {
                int nx = x + c;
                int ny = y + r;

                if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS)
                    shown[ny][nx] = 1;
            }
            c++;
        }
        r++;
    }

    row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            int red = 0;
            int green = 80;
            int blue = 255;

            if (shown[row][col] == 1) {
                red = 255;
                green = 255;
                blue = 0;
            }

            int py = 0;

            while (py < 30) {
                int px = 0;

                while (px < 30) {
                    int rr = red;
                    int gg = green;
                    int bb = blue;

                    if (px == 0 || px == 29 ||
                        py == 0 || py == 29) {
                        rr = 0;
                        gg = 0;
                        bb = 0;
                    }

                    img.pic[row * 30 + py][col * 30 + px][0] = rr;
                    img.pic[row * 30 + py][col * 30 + px][1] = gg;
                    img.pic[row * 30 + py + 0][col * 30 + px][2] = bb;

                    px++;
                }
                py++;
            }

            col++;
        }
        row++;
    }
}

int main() {
    img.W = 300;
    img.H = 600;

    int piece = 2;
    int x = 3;
    int y = 0;

    double lastTime = 0;

    drawBoard(piece, x, y);

    while (display(img, 60)) {

        if (is_key_pressed(263) && canMove(piece, x - 1, y))
            x--;

        if (is_key_pressed(262) && canMove(piece, x + 1, y))
            x++;

        double speed = 0.5;

        if (is_key_down(264))
            speed = 0.05;

        if (get_time() - lastTime >= speed) {
            if (canMove(piece, x, y + 1))
                y++;

            lastTime = get_time();
        }

        if (is_key_pressed('Q'))
            close_display();

        drawBoard(piece, x, y);
    }

    close_display();

    return 0;
}
