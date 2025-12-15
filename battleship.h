#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#include <iostream>
#include <string>
using namespace std;

const int BOARD_SIZE = 10;

// Struct for a ship 
struct Ship {
    string name;
    int size;
};


// Pre: board is a 10x10 char array
// Post: all cells in board are set to '~'
void initBoard(char board[BOARD_SIZE][BOARD_SIZE]);

// Pre: board has valid characters ('~', '#', 'H', 'M')
// Post: board is printed with x/y coordinate labels
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]);

// Pre: x and y are starting coordinates chosen by user or computer
// Post: returns true if the ship fits and does not overlap another ship
bool canPlace(char board[BOARD_SIZE][BOARD_SIZE], int x, int y, int size, char direction);

// Pre: canPlace has already returned true
// Post: ship of given size is placed on the board using '#'
void placeShip(char board[BOARD_SIZE][BOARD_SIZE], int x, int y, int size, char direction);

// Pre: board has been initialized
// Post: all five computer ships are placed randomly without overlap
void randomPlaceComputerShips(char board[BOARD_SIZE][BOARD_SIZE]);

// Pre: board has been initialized
// Post: user has placed all five ships legally
void userPlaceShips(char board[BOARD_SIZE][BOARD_SIZE]);

// Pre: boards are initialized and game is in progress
// Post: updates boards with HIT or MISS based on user input
bool userFire(char compBoard[BOARD_SIZE][BOARD_SIZE], char userGuessBoard[BOARD_SIZE][BOARD_SIZE]);

// Pre: boards are initialized and game is in progress
// Post: computer fires at a random unused location
bool computerFire(char userShipBoard[BOARD_SIZE][BOARD_SIZE], char compGuessBoard[BOARD_SIZE][BOARD_SIZE]);

// Pre: board contains ship and hit data
// Post: returns true if no ships '#' remain
bool allShipsSunk(char board[BOARD_SIZE][BOARD_SIZE]);

#endif