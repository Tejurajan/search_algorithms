#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100

typedef struct {
    int vertex;
    int cost;
    int path[MAX];
    int pathLen;
} Node;

int graph[MAX][MAX];
int n; // Number of vertices

// Min-Heap style priority queue
Node pq[MAX];
int pqSize = 0;

void push(Node node) {
    pq[pqSize++] = node;
    int i = pqSize - 1;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (pq[parent].cost <= pq[i].cost) break;
        Node temp = pq[i];
        pq[i] = pq[parent];
        pq[parent] = temp;
        i = parent;
    }
}

Node pop() {
    Node minNode = pq[0];
    pq[0] = pq[--pqSize];
    int i = 0;
    while (1) {
        int left = 2 * i + 1, right = 2 * i + 2, smallest = i;
        if (left < pqSize && pq[left].cost < pq[smallest].cost) smallest = left;
        if (right < pqSize && pq[right].cost < pq[smallest].cost) smallest = right;
        if (smallest == i) break;
        Node temp = pq[i];
        pq[i] = pq[smallest];
        pq[smallest] = temp;
        i = smallest;
    }
    return minNode;
}

int isGoal(int vertex, int goal) {
    return vertex == goal;
}

int inPath(Node node, int v) {
    for (int i = 0; i < node.pathLen; i++)
        if (node.path[i] == v)
            return 1;
    return 0;
}

void branchAndBound(int start, int goal) {
    Node startNode;
    startNode.vertex = start;
    startNode.cost = 0;
    startNode.path[0] = start;
    startNode.pathLen = 1;

    push(startNode);

    while (pqSize > 0) {
        Node current = pop();

        if (isGoal(current.vertex, goal)) {
            printf("Goal reached with cost %d\nPath: ", current.cost);
            for (int i = 0; i < current.pathLen; i++)
                printf("%d ", current.path[i]);
            printf("\n");
            return;
        }

        for (int v = 0; v < n; v++) {
            if (graph[current.vertex][v] != INT_MAX && !inPath(current, v)) {
                Node child;
                child.vertex = v;
                child.cost = current.cost + graph[current.vertex][v];
                for (int i = 0; i < current.pathLen; i++)
                    child.path[i] = current.path[i];
                child.path[current.pathLen] = v;
                child.pathLen = current.pathLen + 1;
                push(child);
            }
        }
    }
    printf("No path found.\n");
}

int main() {
    int start, goal;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (use -1 for no edge):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int w;
            scanf("%d", &w);
            if (w == -1) graph[i][j] = INT_MAX;
            else graph[i][j] = w;
        }
    }

    printf("Enter start node: ");
    scanf("%d", &start);
    printf("Enter goal node: ");
    scanf("%d", &goal);

    branchAndBound(start, goal);

    return 0;
}

