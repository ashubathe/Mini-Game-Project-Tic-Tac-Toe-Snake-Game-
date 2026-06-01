#include <iostream>
using namespace std;

char board[3][3]; // 3x3 game board

// Function to initialize the board
void resetBoard() {
    char num = '1';
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            board[i][j] = num++;
        }
    }
}

// Function to display the board
void displayBoard() {
    cout << "\n";
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            cout << " " << board[i][j] << " ";
            if(j < 2) cout << "|";
        }
        cout << "\n";
        if(i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Function to check win condition
bool checkWin(char player) {
    for(int i=0; i<3; i++) {
        if(board[i][0]==player && board[i][1]==player && board[i][2]==player) return true;
        if(board[0][i]==player && board[1][i]==player && board[2][i]==player) return true;
    }
    if(board[0][0]==player && board[1][1]==player && board[2][2]==player) return true;
    if(board[0][2]==player && board[1][1]==player && board[2][0]==player) return true;
    return false;
}

// Function to check if board is full
bool isFull() {
    for(int i=0; i<3; i++)
        for(int j=0; j<3; j++)
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

int main() {
    char player = 'X';
    int choice;
    bool gameOver = false;

    resetBoard();

    while(!gameOver) {
        displayBoard();
        cout << "Player " << player << ", enter your move (1-9): ";
        cin >> choice;

        int row = (choice-1)/3;
        int col = (choice-1)%3;

        if(choice < 1 || choice > 9 || board[row][col]=='X' || board[row][col]=='O') {
            cout << "Invalid move! Try again.\n";
            continue;
        }

        board[row][col] = player;

        if(checkWin(player)) {
            displayBoard();
            cout << "Player " << player << " wins!\n";
            gameOver = true;
        } else if(isFull()) {
            displayBoard();
            cout << "It's a draw!\n";
            gameOver = true;
        } else {
            player = (player=='X') ? 'O' : 'X'; // Switch player
        }
    }

    char replay;
    cout << "Do you want to play again? (y/n): ";
    cin >> replay;
    if(replay=='y' || replay=='Y') {
        main(); // restart game
    }

    return 0;
}
