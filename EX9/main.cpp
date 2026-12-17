#include <iostream>
#include <sstream>
#include <string>
using namespace std;

class TicTacToe {
private:
    char board[9];
    int player;
    int moves;

    void showBoard() const {
        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X)  -  Player 2 (O)\n\n";

        for (int row = 0; row < 3; row++) {
            cout << "     |     |     \n";
            cout << "  " << board[row * 3] << "  |  "
                 << board[row * 3 + 1] << "  |  "
                 << board[row * 3 + 2] << "\n";
            cout << "     |     |     \n";

            if (row < 2) {
                cout << "-----+-----+-----\n";
            }
        }
        cout << "\n";
    }

    bool isValidMove(int position) const {
        return position >= 1 && position <= 9 &&
               board[position - 1] == '0' + position;
    }

    bool checkWin() const {
        int lines[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
            {0, 4, 8}, {2, 4, 6}
        };

        for (int i = 0; i < 8; i++) {
            if (board[lines[i][0]] == board[lines[i][1]] &&
                board[lines[i][1]] == board[lines[i][2]]) {
                return true;
            }
        }

        return false;
    }

public:
    TicTacToe() {
        player = 1;
        moves = 0;

        for (int i = 0; i < 9; i++) {
            board[i] = '1' + i;
        }
    }

    void play() {
        showBoard();

        while (moves < 9) {
            int position;
            string input;
            char extra;

            cout << "Player " << player
                 << ", 請輸入『1~9』的數字: ";

            if (!getline(cin, input)) {
                return;
            }

            istringstream parser(input);

            if (!(parser >> position) || (parser >> extra) ||
                !isValidMove(position)) {
                cout << "請重新輸入下一步\n";
                continue;
            }

            board[position - 1] = (player == 1) ? 'X' : 'O';
            moves++;

            showBoard();

            if (checkWin()) {
                cout << "==>Player " << player << " win\n";
                return;
            }

            if (moves == 9) {
                cout << "==>Game draw\n";
                return;
            }

            player = 3 - player;
        }
    }
};

int main() {
    TicTacToe game;
    game.play();

    return 0;
}
