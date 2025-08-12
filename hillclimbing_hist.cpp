#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_NODES 20
#define INF 9999


typedef struct {
    int node;
    int cost;
} Edge;


typedef struct {
    Edge edges[MAX_NODES];
    int edge_count;
} Node;


Node graph[MAX_NODES];


bool visited[MAX_NODES];


int heuristic[MAX_NODES];


void add_edge(int src, int dest, int cost) {
    graph[src].edges[graph[src].edge_count].node = dest;
    graph[src].edges[graph[src].edge_count].cost = cost;
    graph[src].edge_count++;
}


void hill_climb_with_history(int start, int goal) {
    int current = start;
    visited[current] = true;

    printf("Path: %d", current);

    while (current != goal) {
        int next = -1;
        int min_h = INF;

        
        for (int i = 0; i < graph[current].edge_count; i++) {
            int neighbor = graph[current].edges[i].node;
            if (!visited[neighbor] && heuristic[neighbor] < min_h) {
                min_h = heuristic[neighbor];
                next = neighbor;
            }
        }

        if (next == -1) {
            printf("\nNo further improvement, stuck at node %d.\n", current);
            return;
        }

        visited[next] = true;
        current = next;
        printf(" -> %d", current);
    }

    printf("\nGoal reached!\n");
}

int main() {
    int nodes = 6;

    
    int h_vals[] = {7, 6, 2, 1, 0, 3};
    for (int i = 0; i < nodes; i++) {
        heuristic[i] = h_vals[i];
        visited[i] = false;
        graph[i].edge_count = 0;
    }

    
    add_edge(0, 1, 1);
    add_edge(0, 2, 1);
    add_edge(1, 3, 1);
    add_edge(1, 4, 1);
    add_edge(2, 4, 1);
    add_edge(2, 5, 1);
    add_edge(5, 4, 1);

    int start = 0, goal = 4;

    hill_climb_with_history(start, goal);

    return 0;
}

