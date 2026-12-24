
// Roll number: bscs25035

#include "picture.h"
#include "helper.h"
#include "pieces.h"
#include "board.h"
#include "collision.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
using namespace std;

Picture img;

void makeShape(int piece, int rotation, int shape[4][4]) {
    int r = 0;

    while (r < 4) {
        int c = 0;

        while (c < 4) {
            shape[r][c] = pieces[piece][r][c];
            c++;
        }

        r++;
    }

    int turn = 0;

    while (turn < rotation) {
        int temp[4][4] = {};

        r = 0;

        while (r < 4) {
            int c = 0;

            while (c < 4) {
                temp[c][3 - r] = shape[r][c];
                c++;
            }

            r++;
        }

        r = 0;

        while (r < 4) {
            int c = 0;

            while (c < 4) {
                shape[r][c] = temp[r][c];
                c++;
            }

            r++;
        }

        turn++;
    }
}

int clearFullRows() {
    int cleared = 0;
    int row = ROWS - 1;

    while (row >= 0) {
        int col = 0;
        bool full = true;

        while (col < COLS) {
            if (board[row][col] == 0)
                full = false;

            col++;
        }

        if (full) {
            int r = row;

            while (r > 0) {
                col = 0;

                while (col < COLS) {
                    board[r][col] = board[r - 1][col];
                    col++;
                }

                r--;
            }

            col = 0;

            while (col < COLS) {
                board[0][col] = 0;
                col++;
            }

            cleared++;
        }
        else {
            row--;
        }
    }

    return cleared;
}

void lockPiece(int shape[4][4], int x, int y) {
    int r = 0;

    while (r < 4) {
        int c = 0;

        while (c < 4) {
            if (shape[r][c] == 1) {
                board[y + r][x + c] = 1;
            }

            c++;
        }

        r++;
    }
}

void drawBoard(int shape[4][4], int x, int y, bool active) {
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

    if (active) {
        int r = 0;

        while (r < 4) {
            int c = 0;

            while (c < 4) {
                if (shape[r][c] == 1) {
                    int nx = x + c;
                    int ny = y + r;

                    if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS)
                        shown[ny][nx] = 1;
                }

                c++;
            }

            r++;
        }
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
                    img.pic[row * 30 + py][col * 30 + px][2] = bb;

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

    srand(time(0));

    clearBoard();

    int piece = rand() % 7;
    int x = 3;
    int y = 0;
    int rotation = 0;

    int shape[4][4];

    makeShape(piece, rotation, shape);

    double lastTime = 0;

    bool gameOver = false;

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            close_display();
            break;
        }

        if (!gameOver) {

            if (is_key_pressed(263) && canPlace(shape, x - 1, y))
                x--;

            if (is_key_pressed(262) && canPlace(shape, x + 1, y))
                x++;

            if (is_key_pressed(265)) {
                int newShape[4][4];

                makeShape(piece, (rotation + 1) % 4, newShape);

                if (canPlace(newShape, x, y)) {
                    rotation = (rotation + 1) % 4;
                    makeShape(piece, rotation, shape);
                }
            }

            double speed = 0.5;

            if (is_key_down(264))
                speed = 0.05;

            if (get_time() - lastTime >= speed) {

                if (canPlace(shape, x, y + 1)) {
                    y++;
                }
                else {
                    lockPiece(shape, x, y);

                    clearFullRows();

                    piece = rand() % 7;
                    x = 3;
                    y = 0;
                    rotation = 0;

                    makeShape(piece, rotation, shape);

                    if (!canPlace(shape, x, y)) {
                        gameOver = true;
                        cout << "Game Over! Press Q to quit.\n";
                    }
                }

                lastTime = get_time();
            }
        }

        drawBoard(shape, x, y, !gameOver);
    }

    close_display();

    return 0;
}
