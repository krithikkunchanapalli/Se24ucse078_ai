#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 8
#define MAX 100000

typedef struct {
    int board[N];
    int row;
} State;

State queue[MAX];
int front = 0, rear = 0;
int solutionCount = 0;
int nodesExplored = 0;

void enqueue(State s) {
    queue[rear++] = s;
}

State dequeue() {
    return queue[front++];
}

int isEmpty() {
    return front == rear;
}

int isSafe(int board[], int row, int col) {
    for (int i = 0; i < row; i++) {
        if (board[i] == col)
            return 0;

        if (abs(board[i] - col) == row - i)
            return 0;
    }
    return 1;
}

void printBoard(int board[]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i] == j)
                printf(" Q ");
            else
                printf(" . ");
        }
        printf("\n");
    }
}

void BFS() {
    State start;
    start.row = 0;
    memset(start.board, -1, sizeof(start.board));
    enqueue(start);

    while (!isEmpty()) {
        State curr = dequeue();
        nodesExplored++;

        if (curr.row == N) {
            solutionCount++;
            printf("\nSolution %d:\n", solutionCount);
            printBoard(curr.board);
            continue;
        }

        for (int col = 0; col < N; col++) {
            if (isSafe(curr.board, curr.row, col)) {
                State next = curr;
                next.board[curr.row] = col;
                next.row = curr.row + 1;
                enqueue(next);
            }
        }
    }
}

int main() {
    BFS();
    printf("\nTotal Solutions: %d\n", solutionCount);
    printf("Nodes Explored (BFS): %d\n", nodesExplored);
    return 0;
}
