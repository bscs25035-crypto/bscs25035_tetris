// Roll number: bscs25035

#include "picture.h"
#include "helper.h"
#include "pieces.h"
#include "board.h"
#include "collision.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

Picture img;

void setPixel(int x, int y, int red, int green, int blue) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = red;
        img.pic[y][x][1] = green;
        img.pic[y][x][2] = blue;
    }
}

void drawBox(int x, int y, int width, int height, int red, int green, int blue) {
    int row = 0;
    while (row < height) {
        int col = 0;
        while (col < width) {
            setPixel(x + col, y + row, red, green, blue);
            col++;
        }
        row++;
    }
}

void drawChar(char ch, int x, int y, int size) {
    const char* p;

    switch (ch) {
        case 'A':
            p = "01110100011000111111100011000110001";
            break;
        case 'C':
            p = "01111100001000010000100001000001111";
            break;
        case 'E':
            p = "11111100001000011110100001000011111";
            break;
        case 'G':
            p = "01111100001000010111100011000101111";
            break;
        case 'H':
            p = "10001100011000111111100011000110001";
            break;
        case 'I':
            p = "11111001000010000100001000010011111";
            break;
        case 'M':
            p = "10001110111010110101100011000110001";
            break;
        case 'O':
            p = "01110100011000110001100011000101110";
            break;
        case 'Q':
            p = "01110100011000110001101011001001101";
            break;
        case 'R':
            p = "11110100011000111110101001001010001";
            break;
        case 'S':
            p = "01111100001000001110000010000111110";
            break;
        case 'T':
            p = "11111001000010000100001000010000100";
            break;
        case 'U':
            p = "10001100011000110001100011000101110";
            break;
        case 'V':
            p = "10001100011000110001100010101000100";
            break;
        case '0':
            p = "01110100011001110101110011000101110";
            break;
        case '1':
            p = "00100011000010000100001000010001110";
            break;
        case '2':
            p = "01110100010000100010001000100011111";
            break;
        case '3':
            p = "11110000010000101110000010000111110";
            break;
        case '4':
            p = "00010001100101010010111110001000010";
            break;
        case '5':
            p = "11111100001000011110000010000111110";
            break;
        case '6':
            p = "01110100001000011110100011000101110";
            break;
        case '7':
            p = "11111000010001000100010000100001000";
            break;
        case '8':
            p = "01110100011000101110100011000101110";
            break;
        case '9':
            p = "01110100011000101111000010000101110";
            break;
        default:
            return;
    }

    int r = 0;
    while (r < 7) {
        int c = 0;
        while (c < 5) {
            if (p[r * 5 + c] == '1') {
                drawBox(x + c * size, y + r * size, size, size, 255, 255, 255);
            }
            c++;
        }
        r++;
    }
}

void drawText(const char text[], int x, int y, int size) {
    int i = 0;
    while (text[i] != '\0') {
        drawChar(text[i], x + i * 6 * size, y, size);
        i++;
    }
}

void drawCenteredText(const char text[], int y, int size) {
    int x = (img.W - (int)strlen(text) * 6 * size) / 2;
    drawText(text, x, y, size);
}

void updateHighScore(int score, int& highScore) {
    if (score > highScore) {
        highScore = score;

        ofstream file("highscore.txt");
        file << highScore;
        file.close();
    }
}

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
        int temp[4][4];

        int r = 0;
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
        bool full = true;

        int col = 0;
        while (col < COLS) {
            if (board[row][col] == 0) {
                full = false;
            }
            col++;
        }

        if (full) {
            int r = row;
            while (r > 0) {
                int col = 0;
                while (col < COLS) {
                    board[r][col] = board[r - 1][col];
                    col++;
                }
                r--;
            }

            int col = 0;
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

void drawCell(int col, int row, int red, int green, int blue) {
    drawBox(col * 30, row * 30, 30, 30, 0, 0, 0);
    drawBox(col * 30 + 1, row * 30 + 1, 28, 28, red, green, blue);
}

void drawBoard(int shape[4][4], int x, int y) {
    int row = 0;
    while (row < ROWS) {
        int col = 0;
        while (col < COLS) {
            if (board[row][col] == 1) {
                drawCell(col, row, 255, 255, 0);
            }
            else {
                drawCell(col, row, 0, 80, 255);
            }
            col++;
        }
        row++;
    }

    int r = 0;
    while (r < 4) {
        int c = 0;
        while (c < 4) {
            if (shape[r][c] == 1) {
                drawCell(x + c, y + r, 255, 255, 0);
            }
            c++;
        }
        r++;
    }
}

void drawPanel(int score, int highScore) {
    drawBox(300, 0, 150, 600, 15, 20, 35);
    drawBox(300, 0, 1, 600, 0, 0, 0);

    drawText("TETRIS", 330, 50, 2);

    drawText("SCORE", 320, 150, 2);
    drawText(to_string(score).c_str(), 320, 180, 2);

    drawText("HIGH", 320, 280, 2);
    drawText("SCORE", 320, 310, 2);
    drawText(to_string(highScore).c_str(), 320, 340, 2);

    drawText("Q QUIT", 320, 520, 1);
}

void drawGameOver(int score, int highScore) {
    drawBox(0, 0, img.W, img.H, 0, 0, 0);

    drawCenteredText("GAME OVER", 100, 3);

    drawCenteredText("SCORE", 220, 2);
    drawCenteredText(to_string(score).c_str(), 255, 2);

    drawCenteredText("HIGH SCORE", 320, 2);
    drawCenteredText(to_string(highScore).c_str(), 355, 2);

    drawCenteredText("R RESTART", 435, 2);
    drawCenteredText("Q QUIT", 490, 2);
}

int main() {
    img.W = 450;
    img.H = 600;

    srand(time(0));
    clearBoard();

    int piece = rand() % 7;
    int x = 3;
    int y = 0;
    int rotation = 0;
    int shape[4][4];
    makeShape(piece, rotation, shape);

    int score = 0;
    int highScore = 0;
    bool gameOver = false;
    double lastTime = 0;

    ifstream file("highscore.txt");
    file >> highScore;
    file.close();

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            break;
        }

        if (!gameOver) {
            if (is_key_pressed(263) && canPlace(shape, x - 1, y)) {
                x--;
            }

            if (is_key_pressed(262) && canPlace(shape, x + 1, y)) {
                x++;
            }

            if (is_key_pressed(265)) {
                int newShape[4][4];
                makeShape(piece, (rotation + 1) % 4, newShape);

                if (canPlace(newShape, x, y)) {
                    rotation = (rotation + 1) % 4;
                    makeShape(piece, rotation, shape);
                }
            }

            bool softDrop = is_key_down(264);
            double speed = 0.5;

            if (softDrop) {
                speed = 0.05;
            }

            if (get_time() - lastTime >= speed) {

                if (canPlace(shape, x, y + 1)) {
                    y++;

                    if (softDrop) {
                        score += 10;
                    }
                }
                else {
                    lockPiece(shape, x, y);
                    score += clearFullRows() * 1000;

                    piece = rand() % 7;
                    x = 3;
                    y = 0;
                    rotation = 0;
                    makeShape(piece, rotation, shape);

                    if (!canPlace(shape, x, y)) {
                        gameOver = true;
                    }
                }

                updateHighScore(score, highScore);
                lastTime = get_time();
            }
        }
        else if (is_key_pressed('R')) {
            clearBoard();
            piece = rand() % 7;
            x = 3;
            y = 0;
            rotation = 0;
            score = 0;
            gameOver = false;
            makeShape(piece, rotation, shape);
            lastTime = get_time();
        }

        if (gameOver) {
            drawGameOver(score, highScore);
        }
        else {
            drawBoard(shape, x, y);
            drawPanel(score, highScore);
        }
    }

    close_display();

    cout << "\nGAME CLOSED\n";
    cout << "Final Score: " << score << endl;
    cout << "Highest Score: " << highScore << endl;

    return 0;
}