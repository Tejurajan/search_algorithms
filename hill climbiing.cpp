#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 10


int select_best_neighbor(int current, int visited[], int graph[MAX_NODES][MAX_NODES], int heuristics[], int node_count) {
    int best_node = -1;
    int lowest_h = 9999;

    for (int i = 0; i < node_count; i++) {
        if (graph[current][i] != 0 && !visited[i]) {
            if (heuristics[i] < lowest_h) {
                lowest_h = heuristics[i];
                best_node = i;
            }
        }
    }
    return best_node;
}


void hill_climb(int start, int goal, int graph[MAX_NODES][MAX_NODES], int heuristics[], int node_count) {
    int visited[MAX_NODES] = {0};
    int current = start;

    printf("Starting at node %d\n", current);

    while (current != -1) {
        visited[current] = 1;
        printf("Visiting node %d (Heuristic: %d)\n", current, heuristics[current]);

        if (current == goal) {
            printf("Goal node %d reached!\n", current);
            return;
        }

        int next = select_best_neighbor(current, visited, graph, heuristics, node_count);

        if (next == -1 || heuristics[next] >= heuristics[current]) {
            printf("No better neighbor found. Stopping.\n");
            return;
        }

        current = next;
    }
}

int main() {
    int graph[MAX_NODES][MAX_NODES] = {
        {0, 1, 1, 0, 0},
        {1, 0, 1, 1, 0},
        {1, 1, 0, 0, 1},
        {0, 1, 0, 0, 1},
        {0, 0, 1, 1, 0}
    };

    int heuristics[MAX_NODES] = {7, 6, 2, 1, 0}; 

    int start_node = 0;
    int goal_node = 4;
    int total_nodes = 5;

    hill_climb(start_node, goal_node, graph, heuristics, total_nodes);

    return 0;
}

