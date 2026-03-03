#include <stdio.h>
#include <stdlib.h>

#define N 8

int board[N];
int solutionCount = 0;

// Check if safe to place queen
int isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        // Same column
        if (board[i] == col)
            return 0;

        // Same diagonal
        if (abs(board[i] - col) == row - i)
            return 0;
    }
    return 1;
}

// DFS Backtracking
void solve(int row) {

    if (row == N) {
        solutionCount++;
        printf("\nSolution %d:\n", solutionCount);

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (board[i] == j)
                    printf(" Q ");
                else
                    printf(" . ");
            }
            printf("\n");
        }
        return;
    }

    for (int col = 0; col < N; col++) {
        if (isSafe(row, col)) {
            board[row] = col;
            solve(row + 1);
        }
    }
}

int main() {
    solve(0);
    printf("\nTotal Solutions: %d\n", solutionCount);
    return 0;
}
