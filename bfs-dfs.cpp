#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 100

// Adjacency matrix representation
int graph[MAX][MAX];
int visited[MAX];
int nodes;

// Queue for BFS behavior
int queue[MAX], front = -1, rear = -1;

// Stack for DFS behavior
int stack[MAX], top = -1;

void enqueue(int v) {
    if (rear == MAX - 1) return;
    if (front == -1) front = 0;
    queue[++rear] = v;
}

int dequeue() {
    if (front == -1) return -1;
    int v = queue[front++];
    if (front > rear) front = rear = -1;
    return v;
}

void push(int v) {
    if (top == MAX - 1) return;
    stack[++top] = v;
}

int pop() {
    if (top == -1) return -1;
    return stack[top--];
}

// Hybrid Search: BFS with DFS tendencies
void hybridSearch(int start, int goal) {
    enqueue(start); // Start with BFS
    visited[start] = 1;

    while (front != -1 || top != -1) {
        int current;

        // Alternate between BFS and DFS step
        if (front != -1) {
            current = dequeue(); // BFS step
        } else {
            current = pop(); // DFS step
        }

        printf("Visited: %d\n", current);

        if (current == goal) {
            printf("Goal %d found! Exiting.\n", goal);
            return; // Preemptive exit
        }

        // Add neighbors (unvisited only)
        for (int i = 0; i < nodes; i++) {
            if (graph[current][i] && !visited[i]) {
                visited[i] = 1;

                // Alternate pushing to stack or queue
                if (current % 2 == 0) {
                    enqueue(i); // BFS-like for even nodes
                } else {
                    push(i); // DFS-like for odd nodes
                }
            }
        }
    }
    printf("Goal not found.\n");
}

int main() {
    printf("Enter number of nodes: ");
    scanf("%d", &nodes);

    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < nodes; i++) {
        for (int j = 0; j < nodes; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    int start, goal;
    printf("Enter start node: ");
    scanf("%d", &start);
    printf("Enter goal node: ");
    scanf("%d", &goal);

    for (int i = 0; i < nodes; i++) visited[i] = 0;

    hybridSearch(start, goal);

    return 0;
}

