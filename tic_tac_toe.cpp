#include <iostream>
using namespace std;

char board[3][3];

void resetBoard() {
    char ch = '1';
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

void displayBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " ";
        for(int j = 0; j < 3; j++) {
            cout << board[i][j];
            if(j < 2) cout << " | ";
        }
        cout << "\n";
        if(i < 2) cout << "---|---|---\n";
    }
    cout << "\n";
}

bool checkWin(char player) {
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;

        if(board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }

    if(board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;

    if(board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

bool isDraw() {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

void makeMove(int choice, char player) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if(board[row][col] != 'X' && board[row][col] != 'O')
        board[row][col] = player;
    else {
        cout << "Invalid move! Try again.\n";
        int newChoice;
        cin >> newChoice;
        makeMove(newChoice, player);
    }
}

int main() {
    char replay;

    do {
        resetBoard();
        int choice;
        char currentPlayer = 'X';

        while(true) {
            displayBoard();

            cout << "Player " << currentPlayer << ", enter position (1-9): ";
            cin >> choice;

            if(choice < 1 || choice > 9) {
                cout << "Invalid choice! Try again.\n";
                continue;
            }

            makeMove(choice, currentPlayer);

            if(checkWin(currentPlayer)) {
                displayBoard();
                cout << "Player " << currentPlayer << " wins!\n";
                break;
            }

            if(isDraw()) {
                displayBoard();
                cout << "Game is a draw!\n";
                break;
            }

            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }

        cout << "Play again? (y/n): ";
        cin >> replay;

    } while(replay == 'y' || replay == 'Y');

    cout << "Thanks for playing!\n";

    return 0;
}
