#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>

using namespace std;

// game size
const int width = 30;
const int height = 20;

bool gameOver;
int x, y, fruitX, fruitY, score;

// snake body
int tailX[200], tailY[200];
int nTail;

// direction
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

// simple helper for cursor movement
void gotoxy(int x, int y) {
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(hConsole, c);
}

// hide blinking cursor
void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.bVisible = false;
    info.dwSize = 1;
    SetConsoleCursorInfo(hConsole, &info);
}

// setup game
void setup() {
    gameOver = false;
    dir = STOP;

    x = width / 2;
    y = height / 2;

    fruitX = rand() % width;
    fruitY = rand() % height;

    score = 0;
    nTail = 0;

    hideCursor();
}

void draw() {
    gotoxy(0, 0);

    // top border
    SetConsoleTextAttribute(hConsole, 10);
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            if (j == 0) {
                SetConsoleTextAttribute(hConsole, 10);
                cout << "#";
            }

            if (i == y && j == x) {
                SetConsoleTextAttribute(hConsole, 14);
                cout << "O";
            }
            else if (i == fruitY && j == fruitX) {
                SetConsoleTextAttribute(hConsole, 12);
                cout << "F";
            }
            else {
                bool printed = false;

                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        SetConsoleTextAttribute(hConsole, 11);
                        cout << "o";
                        printed = true;
                        break;
                    }
                }

                if (!printed) cout << " ";
            }

            if (j == width - 1) {
                SetConsoleTextAttribute(hConsole, 10);
                cout << "#";
            }
        }
        cout << endl;
    }

    // bottom border
    SetConsoleTextAttribute(hConsole, 10);
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    SetConsoleTextAttribute(hConsole, 15);
    cout << "Score: " << score;
}

void input() {
    if (_kbhit()) {
        int ch = _getch();

        if (ch == 0 || ch == 224) {
            int arrow = _getch();

            if (arrow == 72) dir = UP;
            else if (arrow == 80) dir = DOWN;
            else if (arrow == 75) dir = LEFT;
            else if (arrow == 77) dir = RIGHT;
        }

        if (ch == 'x') gameOver = true;
    }
}

//  logic
void logic() {
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];

        tailX[i] = prevX;
        tailY[i] = prevY;

        prevX = prev2X;
        prevY = prev2Y;
    }

    if (dir == LEFT) x--;
    else if (dir == RIGHT) x++;
    else if (dir == UP) y--;
    else if (dir == DOWN) y++;

    // wall collision
    if (x < 0 || x >= width || y < 0 || y >= height)
        gameOver = true;

    // self collision
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;
    }

    // eat fruit
    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }
}

int main() {
    setup();

    gotoxy(0, 0);

    while (!gameOver) {
        draw();
        input();
        logic();

        // simple difficulty system
        int speed;
        if (score >= 100) speed = 80;
        else if (score >= 50) speed = 100;
        else speed = 120;

        Sleep(speed);
    }

    gotoxy(0, height + 3);
    SetConsoleTextAttribute(hConsole, 15);

    cout << "\nGame Over! Final Score: " << score << endl;

    return 0;
}