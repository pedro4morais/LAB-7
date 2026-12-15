// Name: Pedro Henrique Saiki De Morais
// Course: CIS-162 - Computer Science
// Instructor: David Busch
// Assignment: Lab 7 - Battleship
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;
const int SIZE = 10;
// Precondition: The board exists.
// Postcondition: The board is filled with water.
// My first function fills the board with water. I use two for loops, one for the rows and one for the columns.
void setupBoard(char board[][SIZE]) {
    for (int y = 0; y < SIZE; y++)
        for (int x = 0; x < SIZE; x++)
            board[y][x] = '~';
}
// Precondition: The board is initialized.
// Postcondition: The board is displayed.
// My second function displays the board. I use setw to organize my output and for loops to display the rows and columns.
void displayBoard(char board[][SIZE]) {
    cout << setw(3) << "X";
    for (int x = 1; x <= SIZE; x++)
        cout << setw(3) << x;
    cout << endl;
    for (int y = 0; y < SIZE; y++) {
        cout << setw(3) << y + 1;
        for (int x = 0; x < SIZE; x++)
            cout << setw(3) << board[y][x];
        cout << endl;
    }
}
// Precondition: The board is initialized.
// Postcondition: Places the ship and returns true if it fits.
// I use this function to check if the ship can be placed on the board.
bool placeShip(char board[][SIZE], int x, int y, int length, int dir) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
        return false;
    if (dir != 1 && dir != 2)
        return false;
    if (dir == 1 && x + length > SIZE)
        return false;
    if (dir == 2 && y + length > SIZE)
        return false;
    for (int i = 0; i < length; i++) {
        if (dir == 1 && board[y][x + i] != '~')
            return false;
        if (dir == 2 && board[y + i][x] != '~')
            return false;
    }
    for (int i = 0; i < length; i++)
        if (dir == 1)
            board[y][x + i] = '#';
        else
            board[y + i][x] = '#';
    return true;
}
// Precondition: The board is empty.
// Postcondition: Five ships are placed.
// Here I create two arrays to store the names and sizes of my ships.
void setupShips(char board[][SIZE], bool computer) {
    int lengths[5] = { 5, 4, 3, 3, 2 };
    string names[5] = { "Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer" };
    int x = 0, y = 0, dir = 0;
    bool placed;
    for (int i = 0; i < 5; i++) {
        do {
            if (computer) {
                x = rand() % SIZE;
                y = rand() % SIZE;
                dir = rand() % 2 + 1;
            }
            else {
                displayBoard(board);
                cout << names[i] << " (" << lengths[i] << ")" << endl;
                cout << "Enter X, Y and direction (1=right, 2=down): ";
                if (!(cin >> x >> y >> dir))
                    exit(0);
                x--; y--;
            }
            placed = placeShip(board, x, y, lengths[i], dir);
            if (!placed && !computer)
                cout << "Invalid placement. Try again." << endl;
        } while (!placed);
    }
}
// Precondition: Both boards are initialized.
// Postcondition: Returns 1 for a hit or 0 for a miss.
//I use this function to control the attacks for the user and the computer.
int fire(char target[][SIZE], char guess[][SIZE], bool computer) {
    int x = 0, y = 0;
    if (!computer)
        displayBoard(guess);
    do {
        if (computer) {
            x = rand() % SIZE;
            y = rand() % SIZE;
        }
        else {
            cout << "Enter X and Y: ";
            if (!(cin >> x >> y))
                exit(0);
            x--; y--;
        }
    } while (x < 0 || x >= SIZE || y < 0 || y >= SIZE || guess[y][x] != '~');
    if (computer)
        cout << "Computer fires at " << x + 1 << ", " << y + 1 << endl;
    int hit = 0;
    char result = 'M';
    if (target[y][x] == '#') {
        result = 'H';
        hit = 1;
        cout << "HIT!" << endl;
    }
    else
        cout << "MISS!" << endl;
    target[y][x] = result;
    guess[y][x] = result;
    if (computer)
        displayBoard(target);
    else
        displayBoard(guess);
    return hit;
}
// Precondition: A new game starts.
// Postcondition: Returns true if the user wins.
// Here I create four two-dimensional arrays to store the ships and the attacks.
bool playGame() {
    char userShips[SIZE][SIZE], userGuess[SIZE][SIZE];
    char computerShips[SIZE][SIZE], computerGuess[SIZE][SIZE];
    setupBoard(userShips);
    setupBoard(userGuess);
    setupBoard(computerShips);
    setupBoard(computerGuess);
    setupShips(computerShips, true);
    setupShips(userShips, false);
    int userHits = 0, computerHits = 0, choice = 0;
    while (userHits < 17 && computerHits < 17) {
        cout << "1. Fire  2. View ships  3. Surrender: ";
        if (!(cin >> choice))
            return false;
        switch (choice) {
        case 1:
            userHits += fire(computerShips, userGuess, false);
            if (userHits == 17)
                return true;
            computerHits += fire(userShips, computerGuess, true);
            break;
        case 2:
            displayBoard(userShips);
            break;
        case 3:
            return false;
        default:
            cout << "Invalid option." << endl;
        }
    }
    return false;
}
int main() {
    srand(time(0));
    int wins = 0, losses = 0;
    char again;
    do {
        if (playGame()) {
            cout << "You win!" << endl;
            wins++;
        }
        else {
            cout << "You lose!" << endl;
            losses++;
        }
        cout << "Wins: " << wins << " Losses: " << losses << endl;
        cout << "Play again? (Y/N): ";
        if (!(cin >> again))
            return 0;
    } while (again == 'Y' || again == 'y');
    return 0;
}
