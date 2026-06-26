#include <iostream>
#include <array>
#include <string>

using namespace std;

void clearScreen() {
    cout << string(50, '\n');
}

void printBoard(const array<char,9>& board) {
    clearScreen();
    cout << "Tic-Tac-Toe\n\n";
    for (int r = 0; r < 3; ++r) {
        cout << " ";
        for (int c = 0; c < 3; ++c) {
            int i = r*3 + c;
            char ch = board[i];
            cout << (ch == ' ' ? char('1' + i) : ch);
            if (c < 2) cout << " | ";
        }
        cout << "\n";
        if (r < 2) cout << "-----------\n";
    }
    cout << "\n";
}

bool isWin(const array<char,9>& b, char player) {
    const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // rows
        {0,3,6},{1,4,7},{2,5,8}, // cols
        {0,4,8},{2,4,6}          // diagonals
    };
    for (auto &w : wins) {
        if (b[w[0]] == player && b[w[1]] == player && b[w[2]] == player) return true;
    }
    return false;
}

bool isDraw(const array<char,9>& b) {
    for (char c : b) if (c == ' ') return false;
    return true;
}

int getPlayerMove(const array<char,9>& board, char player) {
    while (true) {
        cout << "Player " << player << " - enter cell number (1-9): ";
        string input;
        if (!getline(cin, input)) return -1;
        if (input.empty()) continue;
        int pos = input[0] - '1';
        if (pos < 0 || pos > 8) {
            cout << "Invalid number. Try again.\n";
            continue;
        }
        if (board[pos] != ' ') {
            cout << "Cell already taken. Choose another.\n";
            continue;
        }
        return pos;
    }
}

bool askReplay() {
    cout << "Play again? (y/n): ";
    string s;
    if (!getline(cin, s)) return false;
    return (!s.empty() && (s[0]=='y' || s[0]=='Y'));
}

int main() {
    cout << "Console Tic-Tac-Toe\nPress Enter to start...";
    string dummy;
    getline(cin, dummy);

    do {
        array<char,9> board;
        board.fill(' ');
        char current = 'X';
        bool finished = false;

        while (!finished) {
            printBoard(board);
            int move = getPlayerMove(board, current);
            if (move < 0) { cout << "Input error. Exiting.\n"; return 0; }
            board[move] = current;

            if (isWin(board, current)) {
                printBoard(board);
                cout << "Player " << current << " wins!\n";
                finished = true;
            } else if (isDraw(board)) {
                printBoard(board);
                cout << "It's a draw!\n";
                finished = true;
            } else {
                current = (current == 'X') ? 'O' : 'X';
            }
        }
    } while (askReplay());

    cout << "Thanks for playing!\n";
    return 0;
}