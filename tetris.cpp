
// Roll number: bscs25035

#include "picture.h"
#include "helper.h"
#include "pieces.h"
#include "board.h"

Picture img;

void drawBoard(int piece) {
    int row = 0;

    while (row < ROWS) {
        int col = 0;

        while (col < COLS) {
            int red = 0;
            int green = 80;
            int blue = 255;

            if (row < 4 && col >= 3 && col < 7 &&
                pieces[piece][row][col - 3] == 1) {
                red = 255;
                green = 255;
                blue = 0;
            }

            int py = 0;

            while (py < 30) {
                int px = 0;

                while (px < 30) {
                    int r = red;
                    int g = green;
                    int b = blue;

                    if (px == 0 || px == 29 ||
                        py == 0 || py == 29) {
                        r = 0;
                        g = 0;
                        b = 0;
                    }

                    img.pic[row * 30 + py][col * 30 + px][0] = r;
                    img.pic[row * 30 + py][col * 30 + px][1] = g;
                    img.pic[row * 30 + py][col * 30 + px][2] = b;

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

    drawBoard(piece);

    while (display(img, 60)) {
        drawBoard(piece);
    }

    close_display();

    return 0;
}
