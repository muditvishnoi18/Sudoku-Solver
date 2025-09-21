#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

bool isValid(vector<vector<int>> &board, int N, int row, int col, int num) {
    // Row check
    for (int x = 0; x < N; x++)
        if (board[row][x] == num)
            return false;

    // Column check
    for (int x = 0; x < N; x++)
        if (board[x][col] == num)
            return false;

    // Subgrid check
    int boxSize = (int) sqrt(N);
    int startRow = row - row % boxSize;
    int startCol = col - col % boxSize;
    for (int i = 0; i < boxSize; i++)
        for (int j = 0; j < boxSize; j++)
            if (board[i + startRow][j + startCol] == num)
                return false;

    return true;
}

void printBoard(const vector<vector<int>> &board, int N) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++)
            cout << board[row][col] << " ";
        cout << "\n";
    }
    cout << "\n";
}

// Recursive backtracking that prints all valid solutions
void solveSudokuAll(vector<vector<int>> &board, int N, int &solutionCount) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (board[row][col] == 0) { // empty cell
                for (int num = 1; num <= N; num++) {
                    if (isValid(board, N, row, col, num)) {
                        board[row][col] = num;
                        solveSudokuAll(board, N, solutionCount);
                        board[row][col] = 0; // backtrack
                    }
                }
                return; // backtrack if no number fits
            }
        }
    }

    // No empty cell found => valid solution
    solutionCount++;
    cout << "Solution #" << solutionCount << ":\n";
    printBoard(board, N);
}

int main() {
    int N;
    cout << "Enter Sudoku size (e.g., 9 for 9x9): ";
    cin >> N;

    if (sqrt(N) != (int) sqrt(N)) {
        cerr << "Error: size must be a perfect square (4, 9, 16...).\n";
        return 1;
    }

    vector<vector<int>> board(N, vector<int>(N));
    cout << "Enter Sudoku grid row by row (0 for empty):\n";
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> board[i][j];

    cout << "\nOriginal Sudoku:\n";
    printBoard(board, N);

    int solutionCount = 0;
    solveSudokuAll(board, N, solutionCount);

    if (solutionCount == 0)
        cout << "No solution exists.\n";
    else
        cout << "Total solutions found: " << solutionCount << "\n";

    return 0;
}
