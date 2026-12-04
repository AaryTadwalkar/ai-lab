#include <iostream> // For console output
#include <string>   // For 9-char board string
#include <stack>    // For iterative Minimax stack (no recursion)
using namespace std;

// Evaluate 3x3 board (stored as 9-char string): +10 if X wins, -10 if O wins, 0 otherwise
int evaluate(string b) {
    int lines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8}, // Rows
        {0,3,6}, {1,4,7}, {2,5,8}, // Columns
        {0,4,8}, {2,4,6}           // Diagonals
    };
    for (int i = 0; i < 8; i++) {
        int a = lines[i][0], c = lines[i][1], d = lines[i][2];
        if (b[a] != '.' && b[a] == b[c] && b[c] == b[d]) {
            if (b[a] == 'X') return 10;
            return -10;
        }
    }
    return 0; // No winner yet
}

// Iterative Minimax using explicit stack (zero recursion)
int iterativeMinimax(string startBoard, bool startMax) {
    struct Frame {
        string board;   // Current 9-cell board
        bool isMax;     // True for X, false for O
        int nextCell;   // Next cell index to try (0..8)
        int bestVal;    // Best score from children
        bool hasChild;  // Whether any empty cell existed
    };

    stack<Frame> st;
    int initBest = startMax ? -100 : 100;
    st.push({startBoard, startMax, 0, initBest, false});

    int returnVal = 0;
    while (!st.empty()) {
        Frame& cur = st.top();

        // Check win/loss on first visit to frame
        if (cur.nextCell == 0) {
            int sc = evaluate(cur.board);
            if (sc != 0) { returnVal = sc; st.pop(); goto propagate; }
        }

        // Expand next empty cell
        if (cur.nextCell < 9) {
            int idx = cur.nextCell;
            cur.nextCell++;
            if (cur.board[idx] == '.') {
                cur.hasChild = true;
                string child = cur.board;
                child[idx] = cur.isMax ? 'X' : 'O';
                int childInit = (!cur.isMax) ? -100 : 100;
                st.push({child, !cur.isMax, 0, childInit, false});
            }
            continue;
        }

        // Done expanding all 9 cells
        returnVal = cur.hasChild ? cur.bestVal : 0;
        st.pop();

        propagate:
        if (!st.empty()) {
            Frame& par = st.top();
            if (par.isMax && returnVal > par.bestVal) par.bestVal = returnVal;
            if (!par.isMax && returnVal < par.bestVal) par.bestVal = returnVal;
        }
    }
    return returnVal;
}

// Choose and play optimal AI ('X') move
void playAIMove(string& board) {
    int bestVal = -100, bestIdx = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] == '.') {
            board[i] = 'X';                          // Try AI move
            int val = iterativeMinimax(board, false);// Evaluate via iterative Minimax
            board[i] = '.';                          // Undo move
            if (val > bestVal) { bestVal = val; bestIdx = i; }
        }
    }
    if (bestIdx != -1) board[bestIdx] = 'X'; // Commit optimal move
}

void printBoard(string b) {
    for (int i = 0; i < 9; i++) {
        cout << b[i] << " ";
        if (i % 3 == 2) cout << "\n";
    }
    cout << "\n";
}

int main() {
    string board = "........."; // 3x3 board ('.' = empty)
    cout << "Tic-Tac-Toe: Human (O) vs Iterative Minimax AI (X)\n";
    board[0] = 'O'; // Sample Human move at top-left
    cout << "Human plays cell 0:\n";
    printBoard(board);

    playAIMove(board); // AI responds with optimal center move (cell 4)
    cout << "AI responds:\n";
    printBoard(board);
    return 0; // End program
}
