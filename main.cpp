// main.cpp
// Battleship game driver

#include <iostream>
#include <ctime>
#include <cstdlib>
#include "battleship.h"

using namespace std;

int main() {
    srand(time(0));
    
    int wins = 0;
    int losses = 0;
    
    char playAgain = 'y';
    
    while (playAgain == 'y' || playAgain == 'Y') {
    
        char userShipBoard[10][10];
        char userGuessBoard[10][10];
        char compShipBoard[10][10];
        char compGuessBoard[10][10];
        initBoard(userShipBoard);
        initBoard(userGuessBoard);
        initBoard(compShipBoard);
        initBoard(compGuessBoard);  
        cout << "\n=== BATTLESHIP ===\n\n";
        // Place ships
        cout << "Computer placing ships...\n\n";
        randomPlaceComputerShips(compShipBoard);
        
        cout << "Your turn to place ships:\n";
        userPlaceShips(userShipBoard);
        
        cout << "\nBattle begins!\n";
        bool gameOver = false;
        while (!gameOver) {
            
            cout << "\n1. Fire\n2. View your ships\n3. Surrender\n";
            cout << "Choice: ";
            
            int choice;
            cin >> choice;
            if (choice == 1) {
                // User shoots
                cout << "\nYour shots:\n";
                displayBoard(userGuessBoard);
                userFire(compShipBoard, userGuessBoard);
                
                if (allShipsSunk(compShipBoard)) {
                    cout << "\n*** YOU WIN! ***\n";
                    wins++;
                    gameOver = true;
                    continue;
                }
                
                // Computer shoots back
                cout << "\nComputer's turn...\n";
                computerFire(userShipBoard, compGuessBoard);
                if (allShipsSunk(userShipBoard)) {
                    cout << "\n*** YOU LOSE! ***\n";
                    losses++;
                    gameOver = true;
                }
                
            } else if (choice == 2) {
                cout << "\n";
                displayBoard(userShipBoard);
                
            } else if (choice == 3) {
                cout << "\nYou surrendered.\n";
                gameOver = true;
            }
        }
        
        // Show results
        cout << "\nYour board:\n";
        displayBoard(userShipBoard);
        cout << "\nComputer's board:\n";
        displayBoard(compShipBoard);
        
        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;
    }
    
    cout << "\nThanks for playing! \nWins: " << wins << " Losses: " << losses << "\n";
    return 0;
}