#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ROWS = 10;
const int COLS = 10;

int main() {
    srand(time(0));

    int playerX = 0;
    int playerY = 0;
    int goalX = 9;
    int goalY = 9;
    int lives = 3;
    int score = 0;

    char board[ROWS][COLS];

    // Create board and add random obstacles
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }

    int obstacles = 15;
    while (obstacles > 0) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if ((x != 0 || y != 0) && (x != goalX || y != goalY) && board[x][y] != '#') {
            board[x][y] = '#';
            obstacles--;
        }
    }

    cout << "=== PixelForge Week 2 ===" << endl;
    cout << "Move: W = Up, S = Down, A = Left, D = Right" << endl;
    cout << "Player = @ , Obstacle = # , Goal = G" << endl;
    cout << "Reach G. Do not hit #." << endl << endl;

    while (lives > 0) {
        // Print board
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (i == playerX && j == playerY) {
                    cout << "@ ";
                } else if (i == goalX && j == goalY) {
                    cout << "G ";
                } else {
                    cout << board[i][j] << " ";
                }
            }
            cout << endl;
        }

        cout << endl;
        cout << "Lives: " << lives << " | Score: " << score << endl;
        cout << "Enter move (W/A/S/D): ";

        char move;
        cin >> move;

        int newX = playerX;
        int newY = playerY;

        if (move == 'W' || move == 'w') newX--;
        else if (move == 'S' || move == 's') newX++;
        else if (move == 'A' || move == 'a') newY--;
        else if (move == 'D' || move == 'd') newY++;
        else {
            cout << "Wrong key. Use W A S D only." << endl << endl;
            continue;
        }

        // Wall collision
        if (newX < 0 || newX >= ROWS || newY < 0 || newY >= COLS) {
            cout << "You hit the wall." << endl << endl;
            continue;
        }

        // Obstacle collision
        if (board[newX][newY] == '#') {
            lives--;
            cout << "You hit an obstacle. Lives left: " << lives << endl << endl;

            if (lives == 0) {
                cout << "GAME OVER" << endl;
                cout << "Final Score: " << score << endl;
                break;
            }
            continue;
        }

        playerX = newX;
        playerY = newY;
        score += 10;

        // Win check
        if (playerX == goalX && playerY == goalY) {
            cout << endl << "YOU WIN" << endl;
            cout << "Final Score: " << score << endl;
            cout << "Lives Left: " << lives << endl;
            break;
        }

        cout << endl;
    }

    return 0;
}
