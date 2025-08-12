#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 10


typedef struct {
    int vertex;
    int costSoFar;     
    int estimatedCost; 
} Node;

int graph[MAX][MAX];   
int heuristic[MAX];    
int visited[MAX];      
int n;                


Node pq[100];
int pqSize = 0;


void push(Node node) {
    pq[pqSize++] = node;
    for (int i = pqSize - 1; i > 0; i--) {
        if (pq[i].estimatedCost < pq[i - 1].estimatedCost) {
            Node temp = pq[i];
            pq[i] = pq[i - 1];
            pq[i - 1] = temp;
        }
    }
}

Node pop() {
    return pq[--pqSize];
}

int isPQEmpty() {
    return pqSize == 0;
}

void branchAndBoundHeuristic(int start, int goal) {
    for (int i = 0; i < n; i++) visited[i] = 0;

    Node startNode = {start, 0, heuristic[start]};
    push(startNode);

    while (!isPQEmpty()) {
        Node current = pop();

        if (visited[current.vertex]) continue;
        visited[current.vertex] = 1;

        printf("Visiting Node %d with g=%d, h=%d, f=%d\n",
               current.vertex, current.costSoFar, heuristic[current.vertex],
               current.estimatedCost);

        if (current.vertex == goal) {
            printf("Reached goal %d with total cost %d\n", goal, current.costSoFar);
            return;
        }

        for (int i = 0; i < n; i++) {
            if (graph[current.vertex][i] != 0 && !visited[i]) {
                int newCost = current.costSoFar + graph[current.vertex][i];
                Node nextNode = {i, newCost, newCost + heuristic[i]};
                push(nextNode);
            }
        }
    }
    printf("Goal not reachable.\n");
}

int main() {
    n = 5; 

    
    int tempGraph[5][5] = {
        {0, 2, 0, 1, 0},
        {2, 0, 3, 2, 0},
        {0, 3, 0, 0, 4},
        {1, 2, 0, 0, 3},
        {0, 0, 4, 3, 0}
    };

    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            graph[i][j] = tempGraph[i][j];

    
    heuristic[0] = 7;
    heuristic[1] = 6;
    heuristic[2] = 2;
    heuristic[3] = 1;
    heuristic[4] = 0;

    int start = 0, goal = 4;
    branchAndBoundHeuristic(start, goal);

    return 0;
}

