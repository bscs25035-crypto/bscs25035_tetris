
// Roll number: bscs25035

#include "picture.h"
#include "helper.h"
#include "pieces.h"
#include "board.h"
#include "collision.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
using namespace std;

Picture img;

void drawChar(char ch, int x, int y, int size) {
    const char* p = nullptr;

    switch (ch) {
        case 'A': p = "01110" "10001" "10001" "11111" "10001" "10001" "10001"; break;
        case 'C': p = "01111" "10000" "10000" "10000" "10000" "10000" "01111"; break;
        case 'E': p = "11111" "10000" "10000" "11110" "10000" "10000" "11111"; break;
        case 'G': p = "01111" "10000" "10000" "10111" "10001" "10001" "01111"; break;
        case 'H': p = "10001" "10001" "10001" "11111" "10001" "10001" "10001"; break;
        case 'I': p = "11111" "00100" "00100" "00100" "00100" "00100" "11111"; break;
        case 'M': p = "10001" "11011" "10101" "10101" "10001" "10001" "10001"; break;
        case 'O': p = "01110" "10001" "10001" "10001" "10001" "10001" "01110"; break;
        case 'Q': p = "01110" "10001" "10001" "10001" "10101" "10010" "01101"; break;
        case 'R': p = "11110" "10001" "10001" "11110" "10100" "10010" "10001"; break;
        case 'S': p = "01111" "10000" "10000" "01110" "00001" "00001" "11110"; break;
        case 'T': p = "11111" "00100" "00100" "00100" "00100" "00100" "00100"; break;
        case 'U': p = "10001" "10001" "10001" "10001" "10001" "10001" "01110"; break;
        case 'V': p = "10001" "10001" "10001" "10001" "10001" "01010" "00100"; break;

        case '0': p = "01110" "10001" "10011" "10101" "11001" "10001" "01110"; break;
        case '1': p = "00100" "01100" "00100" "00100" "00100" "00100" "01110"; break;
        case '2': p = "01110" "10001" "00001" "00010" "00100" "01000" "11111"; break;
        case '3': p = "11110" "00001" "00001" "01110" "00001" "00001" "11110"; break;
        case '4': p = "00010" "00110" "01010" "10010" "11111" "00010" "00010"; break;
        case '5': p = "11111" "10000" "10000" "11110" "00001" "00001" "11110"; break;
        case '6': p = "01110" "10000" "10000" "11110" "10001" "10001" "01110"; break;
        case '7': p = "11111" "00001" "00010" "00100" "01000" "01000" "01000"; break;
        case '8': p = "01110" "10001" "10001" "01110" "10001" "10001" "01110"; break;
        case '9': p = "01110" "10001" "10001" "01111" "00001" "00001" "01110"; break;

        case ':': p = "00000" "00100" "00100" "00000" "00100" "00100" "00000"; break;
        case ' ': p = "00000" "00000" "00000" "00000" "00000" "00000" "00000"; break;
        default: return;
    }

    int r = 0;

    while (r < 7) {
        int c = 0;

        while (c < 5) {
            if (p[r * 5 + c] == '1') {
                int py = 0;

                while (py < size) {
                    int px = 0;

                    while (px < size) {
                        int xx = x + c * size + px;
                        int yy = y + r * size + py;

                        if (xx >= 0 && xx < img.W &&
                            yy >= 0 && yy < img.H) {
                            img.pic[yy][xx][0] = 255;
                            img.pic[yy][xx][1] = 255;
                            img.pic[yy][xx][2] = 255;
                        }

                        px++;
                    }

                    py++;
                }
            }

            c++;
        }

        r++;
    }
}

void drawText(const char text[], int x, int y, int size) {
    int i = 0;

    while (text[i] != '\0') {
        drawChar(text[i], x, y, size);
        x += 6 * size;
        i++;
    }
}

void drawCenteredText(const char text[], int y, int size) {
    int length = 0;

    while (text[length] != '\0')
        length++;

    int x = (img.W - length * 6 * size) / 2;

    drawText(text, x, y, size);
}

void numberToText(int number, char result[]) {
    char digits[20];
    int count = 0;

    if (number == 0)
        digits[count++] = '0';

    while (number > 0 && count < 19) {
        digits[count++] = '0' + number % 10;
        number /= 10;
    }

    int i = 0;

    while (i < count) {
        result[i] = digits[count - i - 1];
        i++;
    }

    result[count] = '\0';
}

void updateHighScore(int score, int& highScore) {
    if (score > highScore) {
        highScore = score;

        ofstream outFile("highscore.txt");

        if (outFile.is_open()) {
            outFile << highScore;
            outFile.close();
        }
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
            if (shape[r][c] == 1)
                board[y + r][x + c] = 1;

            c++;
        }

        r++;
    }
}

void drawBoard(int shape[4][4], int x, int y) {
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
            if (shape[r][c] == 1) {
                int nx = x + c;
                int ny = y + r;

                if (nx >= 0 && nx < COLS &&
                    ny >= 0 && ny < ROWS)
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

void drawPanel(int score, int highScore) {
    int y = 0;

    while (y < img.H) {
        int x = 300;

        while (x < img.W) {
            img.pic[y][x][0] = 15;
            img.pic[y][x][1] = 20;
            img.pic[y][x][2] = 35;
            x++;
        }

        y++;
    }

    y = 0;

    while (y < img.H) {
        img.pic[y][300][0] = 0;
        img.pic[y][300][1] = 0;
        img.pic[y][300][2] = 0;
        y++;
    }

    char scoreText[20];
    char highText[20];

    numberToText(score, scoreText);
    numberToText(highScore, highText);

    drawText("TETRIS", 330, 50, 2);

    drawText("SCORE", 320, 150, 2);
    drawText(scoreText, 320, 180, 2);

    drawText("HIGH", 320, 280, 2);
    drawText("SCORE", 320, 310, 2);
    drawText(highText, 320, 340, 2);

    drawText("Q QUIT", 320, 520, 1);
}

void drawGameOver(int score, int highScore) {
    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            img.pic[y][x][0] = 0;
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }

        y++;
    }

    char scoreText[20];
    char highText[20];

    numberToText(score, scoreText);
    numberToText(highScore, highText);

    drawCenteredText("GAME OVER", 100, 3);

    drawCenteredText("SCORE", 220, 2);
    drawCenteredText(scoreText, 255, 2);

    drawCenteredText("HIGH SCORE", 320, 2);
    drawCenteredText(highText, 355, 2);

    drawCenteredText("R RESTART", 435, 2);
    drawCenteredText("Q QUIT", 490, 2);
}

void resetGame(int& piece, int& x, int& y,
               int& rotation, int& score, bool& gameOver) {
    clearBoard();

    piece = rand() % 7;
    x = 3;
    y = 0;
    rotation = 0;
    score = 0;
    gameOver = false;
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

    int score = 0;
    int highScore = 0;

    ifstream inFile("highscore.txt");

    if (inFile.is_open()) {
        if (!(inFile >> highScore))
            highScore = 0;

        inFile.close();
    }
    else {
        ofstream outFile("highscore.txt");

        if (outFile.is_open()) {
            outFile << 0;
            outFile.close();
        }
    }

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

            bool softDrop = is_key_down(264);

            double speed = 0.5;

            if (softDrop)
                speed = 0.05;

            double currentTime = get_time();

            if (currentTime - lastTime >= speed) {

                if (canPlace(shape, x, y + 1)) {
                    y++;

                    if (softDrop) {
                        score += 10;
                        updateHighScore(score, highScore);
                    }
                }
                else {
                    lockPiece(shape, x, y);

                    int lines = clearFullRows();

                    score += lines * 1000;

                    updateHighScore(score, highScore);

                    piece = rand() % 7;
                    x = 3;
                    y = 0;
                    rotation = 0;

                    makeShape(piece, rotation, shape);

                    if (!canPlace(shape, x, y))
                        gameOver = true;
                }

                lastTime = currentTime;
            }
        }

        if (gameOver && is_key_pressed('R')) {
            resetGame(piece, x, y, rotation, score, gameOver);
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
