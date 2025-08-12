#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 5  


int getLowestFNode(int openSet[], int g[], int h[], int size) {
    int minIndex = -1, minF = INT_MAX;
    for (int i = 0; i < size; i++) {
        int node = openSet[i];
        int f = g[node] + h[node];
        if (f < minF) {
            minF = f;
            minIndex = i;
        }
    }
    return minIndex;
}

bool isInSet(int set[], int size, int node) {
    for (int i = 0; i < size; i++) {
        if (set[i] == node) return true;
    }
    return false;
}

void removeFromSet(int set[], int *size, int index) {
    for (int i = index; i < (*size) - 1; i++) {
        set[i] = set[i + 1];
    }
    (*size)--;
}

void printPath(int parent[], int goal) {
    if (parent[goal] != -1) {
        printPath(parent, parent[goal]);
    }
    printf("%d ", goal);
}

int main() {
    
    int graph[N][N] = {
        {0, 10, 3, 0, 0},
        {0, 0, 1, 2, 0},
        {0, 4, 0, 8, 2},
        {0, 0, 0, 0, 7},
        {0, 0, 0, 9, 0}
    };

   
    int h[N] = {7, 6, 2, 1, 0};

    
    int g[N], parent[N];
    bool closedSet[N] = {false};
    int openSet[N], openSize = 0;

    
    for (int i = 0; i < N; i++) {
        g[i] = INT_MAX;
        parent[i] = -1;
    }

    int start = 0, goal = 4;
    g[start] = 0;
    openSet[openSize++] = start;

    printf("A* Search Execution:\n");

    while (openSize > 0) {
        int idx = getLowestFNode(openSet, g, h, openSize);
        int current = openSet[idx];

       
        removeFromSet(openSet, &openSize, idx);
        closedSet[current] = true;

        printf("Visiting Node: %d (g=%d, h=%d, f=%d)\n", current, g[current], h[current], g[current] + h[current]);

        if (current == goal) {
            printf("\nGoal Reached! Path: ");
            printPath(parent, goal);
            printf("\nTotal Cost: %d\n", g[goal]);
            return 0;
        }

      
        for (int neighbor = 0; neighbor < N; neighbor++) {
            if (graph[current][neighbor] > 0 && !closedSet[neighbor]) {
                int tentative_g = g[current] + graph[current][neighbor];

                if (tentative_g < g[neighbor]) {
                    g[neighbor] = tentative_g;
                    parent[neighbor] = current;

                    if (!isInSet(openSet, openSize, neighbor)) {
                        openSet[openSize++] = neighbor;
                    }
                }
            }
        }
    }

    printf("No Path Found!\n");
    return 0;
}

