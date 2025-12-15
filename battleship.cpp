
// battleship.cpp

#include "battleship.h"
#include <cstdlib>

// Fill the board with water ('~')
void initBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '~';
        }
    }
}

// Display the board with coordinates
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Print column numbers
    cout << "  ";
    for (int i = 0; i < BOARD_SIZE; i++) {
        cout << i << " ";
    }
    cout << "\n";
    for (int i = 0; i < BOARD_SIZE; i++) {
        cout << i << " ";
        for (int j = 0; j < BOARD_SIZE; j++) {
            cout << board[i][j] << " ";
        }
        cout << "\n";
    }
}

// Check if a ship can be placed at the given position
bool canPlace(char board[BOARD_SIZE][BOARD_SIZE], int x, int y, int size, char direction) {
    if (direction == 'H' || direction == 'h') {
        
        if (y + size > BOARD_SIZE) {
            return false;
        }
        // Check for overlaps
        for (int i = 0; i < size; i++) {
            if (board[x][y + i] == '#') {
                return false;
            }
        }
    }

    else if (direction == 'V' || direction == 'v') {
        if (x + size > BOARD_SIZE) {
            return false;
        }
        // Check for overlaps
        for (int i = 0; i < size; i++) {
            if (board[x + i][y] == '#') {
                return false;
            }
        }
    }
    else {
        return false;
    }
    
    return true;
}

// Place a ship on the board
void placeShip(char board[BOARD_SIZE][BOARD_SIZE], int x, int y, int size, char direction) {
    if (direction == 'H' || direction == 'h') {
        for (int i = 0; i < size; i++) {
            board[x][y + i] = '#';
        }
    }
    else if (direction == 'V' || direction == 'v') {
        for (int i = 0; i < size; i++) {
            board[x + i][y] = '#';
        }
    }
}

// Place all computer ships randomly
void randomPlaceComputerShips(char board[BOARD_SIZE][BOARD_SIZE]) {
    Ship ships[5];
    ships[0].name = "Carrier";
    ships[0].size = 5;
    ships[1].name = "Battleship";
    ships[1].size = 4;
    ships[2].name = "Cruiser";
    ships[2].size = 3;
    ships[3].name = "Submarine";
    ships[3].size = 3;
    ships[4].name = "Destroyer";
    ships[4].size = 2;
    
    // Place each ship
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        
        while (!placed) {
            int x = rand() % BOARD_SIZE;
            int y = rand() % BOARD_SIZE;
            char direction;
            
            if (rand() % 2 == 0) {
                direction = 'H';
            } else {
                direction = 'V';
            }
            if (canPlace(board, x, y, ships[i].size, direction)) {
                placeShip(board, x, y, ships[i].size, direction);
                placed = true;
            }
        }
    }
}


void userPlaceShips(char board[BOARD_SIZE][BOARD_SIZE]) {

    Ship ships[5];
    ships[0].name = "Carrier";
    ships[0].size = 5;
    ships[1].name = "Battleship";
    ships[1].size = 4;
    ships[2].name = "Cruiser";
    ships[2].size = 3;
    ships[3].name = "Submarine";
    ships[3].size = 3;
    ships[4].name = "Destroyer";
    ships[4].size = 2;
    for (int i = 0; i < 5; i++) {
        bool placed = false;
        while (!placed) {
            cout << "\nYour board:\n";
            displayBoard(board);

            cout << "\nPlace your " << ships[i].name;
            cout << " (size " << ships[i].size << ")\n";
            cout << "Enter starting coordinates (x y): ";
            int x, y;
            cin >> x >> y;
            if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
                cout << "Invalid coordinates. Try again.\n";
                continue;
            }
            cout << "Enter direction (H for horizontal, V for vertical): ";
            char direction;
            cin >> direction;
            if (canPlace(board, x, y, ships[i].size, direction)) {
                placeShip(board, x, y, ships[i].size, direction);
                placed = true;
                cout << ships[i].name << " placed!\n";
            } else {
                cout << "Cannot place ship there. Try again.\n";
            }
        }
    }
    
    cout << "\nAll ships placed!\n";
    displayBoard(board);
}

// User fires at computer board
bool userFire(char compBoard[BOARD_SIZE][BOARD_SIZE], char userGuessBoard[BOARD_SIZE][BOARD_SIZE]) {
    int x, y;
    bool validShot = false;
    while (!validShot) {
        cout << "Enter coordinates to fire (x y): ";
        cin >> x >> y;

        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
            cout << "Invalid coordinates. Try again.\n";
            continue;
        }
        if (userGuessBoard[x][y] == 'H' || userGuessBoard[x][y] == 'M') {
            cout << "You already fired there. Try again.\n";
            continue;
        }
        
        validShot = true;
    } 
    if (compBoard[x][y] == '#') {
        cout << "HIT!\n";
        compBoard[x][y] = 'H';
        userGuessBoard[x][y] = 'H';
        return true;
    } else {
        cout << "MISS!\n";
        userGuessBoard[x][y] = 'M';
        return false;
    }
}
bool computerFire(char userShipBoard[BOARD_SIZE][BOARD_SIZE], char compGuessBoard[BOARD_SIZE][BOARD_SIZE]) {
    int x, y;
    bool validShot = false;
    while (!validShot) {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
        if (compGuessBoard[x][y] != 'H' && compGuessBoard[x][y] != 'M') {
            validShot = true;
        }
    }
    
    cout << "Computer fires at (" << x << ", " << y << ")\n";
    if (userShipBoard[x][y] == '#') {
        cout << "HIT!\n";
        userShipBoard[x][y] = 'H';
        compGuessBoard[x][y] = 'H';
        return true;
    } else {
        cout << "MISS!\n";
        compGuessBoard[x][y] = 'M';
        return false;
    }
}
bool allShipsSunk(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == '#') {
                return false;
            }
        }
    }
    return true;
}