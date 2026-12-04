#include <iostream> // For console output
#include <vector>   // For board representation
#include <stack>    // For iterative Minimax stack (no recursion)
using namespace std;

// Check if player p has 3 pieces in a row on a 4x4 grid
bool checkWin(vector<string>& b, char p) {
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (c <= 1 && b[r][c]==p && b[r][c+1]==p && b[r][c+2]==p) return true; // Horizontal
            if (r <= 1 && b[r][c]==p && b[r+1][c]==p && b[r+2][c]==p) return true; // Vertical
            if (r <= 1 && c <= 1 && b[r][c]==p && b[r+1][c+1]==p && b[r+2][c+2]==p) return true; // Diag right
            if (r <= 1 && c >= 2 && b[r][c]==p && b[r+1][c-1]==p && b[r+2][c-2]==p) return true; // Diag left
        }
    }
    return false;
}

// Find lowest empty row in column c (-1 if full)
int dropRow(vector<string>& b, int c) {
    for (int r = 3; r >= 0; r--) if (b[r][c] == '.') return r;
    return -1;
}

// Iterative Minimax using explicit stack (depth-limited to 3 plies, zero recursion)
int iterativeMinimax(vector<string> startBoard, bool startMax) {
    struct Frame {
        vector<string> board; // Board snapshot
        int depth;            // Current search depth
        bool isMax;           // True for MAX ('X'), false for MIN ('O')
        int nextCol;          // Next column to expand (0..3)
        int bestVal;          // Best score collected from children
        bool hasChild;        // Whether any legal move existed
    };

    stack<Frame> st;
    int initBest = startMax ? -100 : 100;
    st.push({startBoard, 0, startMax, 0, initBest, false});

    int returnVal = 0; // Holds value returned by popped child frame
    while (!st.empty()) {
        Frame& cur = st.top();

        // Check terminal state or depth limit on first visit
        if (cur.nextCol == 0) {
            if (checkWin(cur.board, 'X')) { returnVal = 10 - cur.depth; st.pop(); goto propagate; }
            if (checkWin(cur.board, 'O')) { returnVal = cur.depth - 10; st.pop(); goto propagate; }
            if (cur.depth == 3)           { returnVal = 0;              st.pop(); goto propagate; }
        }

        // Try expanding next legal column
        if (cur.nextCol < 4) {
            int col = cur.nextCol;
            cur.nextCol++;
            int row = dropRow(cur.board, col);
            if (row != -1) {
                cur.hasChild = true;
                vector<string> childBoard = cur.board;
                childBoard[row][col] = cur.isMax ? 'X' : 'O';
                int childInit = (!cur.isMax) ? -100 : 100;
                st.push({childBoard, cur.depth + 1, !cur.isMax, 0, childInit, false});
            }
            continue;
        }

        // All 4 columns tried: pop frame and return its bestVal
        returnVal = cur.hasChild ? cur.bestVal : 0;
        st.pop();

        propagate:
        if (!st.empty()) {
            Frame& par = st.top();
            if (par.isMax && returnVal > par.bestVal) par.bestVal = returnVal;
            if (!par.isMax && returnVal < par.bestVal) par.bestVal = returnVal;
        }
    }
    return returnVal; // Final minimax score
}

// Pick best column for AI ('X')
int getBestCol(vector<string>& b) {
    int bestScore = -100, bestCol = 0;
    for (int c = 0; c < 4; c++) {
        int r = dropRow(b, c);
        if (r == -1) continue;
        b[r][c] = 'X';                          // Try AI move
        int score = iterativeMinimax(b, false); // Evaluate with iterative Minimax
        b[r][c] = '.';                          // Undo move
        if (score > bestScore) { bestScore = score; bestCol = c; }
    }
    return bestCol;
}

void printBoard(vector<string>& b) {
    for (int r = 0; r < 4; r++) cout << b[r] << "\n";
    cout << "0123\n\n";
}

int main() {
    vector<string> board = {"....", "....", "....", "...."}; // Empty 4x4 grid
    int oppMoves[4] = {1, 2, 0, 3}; // Sample Player 2 ('O') columns

    for (int turn = 0; turn < 6; turn++) {
        int c = getBestCol(board);       // AI picks best column
        int r = dropRow(board, c);
        board[r][c] = 'X';               // Drop 'X'
        cout << "AI (X) drops in col " << c << ":\n";
        printBoard(board);
        if (checkWin(board, 'X')) { cout << "AI (X) Wins!\n"; return 0; }

        int oc = oppMoves[turn % 4];     // Player 2 column
        int orow = dropRow(board, oc);
        if (orow != -1) {
            board[orow][oc] = 'O';       // Drop 'O'
            cout << "Player (O) drops in col " << oc << ":\n";
            printBoard(board);
            if (checkWin(board, 'O')) { cout << "Player (O) Wins!\n"; return 0; }
        }
    }
    cout << "Game Draw!\n";
    return 0; // End program
}
