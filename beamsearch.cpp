#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LEN 20
#define BEAM_WIDTH 2 

typedef struct {
    char name[MAX_NAME_LEN];
    int heuristic; 
} Node;

typedef struct {
    Node node;
    int level;
} QueueItem;

QueueItem queue[MAX_NODES];
int front = 0, rear = 0;

void enqueue(Node node, int level) {
    queue[rear].node = node;
    queue[rear].level = level;
    rear++;
}

QueueItem dequeue() {
    return queue[front++];
}

int isEmpty() {
    return front == rear;
}


void sortLevel(int start, int end) {
    for (int i = start; i < end - 1; i++) {
        for (int j = i + 1; j < end; j++) {
            if (queue[i].node.heuristic > queue[j].node.heuristic) {
                QueueItem temp = queue[i];
                queue[i] = queue[j];
                queue[j] = temp;
            }
        }
    }
}

int main() {
    
    Node graph[6] = {
        {"A", 4},
        {"B", 2},
        {"C", 6},
        {"D", 1},
        {"E", 3},
        {"F", 0} 
    };

   
    int adj[6][6] = {
        {0, 1, 1, 0, 0, 0}, // A connects to B, C
        {0, 0, 0, 1, 1, 0}, // B connects to D, E
        {0, 0, 0, 0, 0, 1}, // C connects to F
        {0, 0, 0, 0, 0, 1}, // D connects to F
        {0, 0, 0, 0, 0, 1}, // E connects to F
        {0, 0, 0, 0, 0, 0}  // F has no connections
    };

    
    enqueue(graph[0], 0);

    while (!isEmpty()) {
        int currentLevel = queue[front].level;
        int start = front;
        int count = 0;

       
        while (!isEmpty() && queue[front].level == currentLevel) {
            QueueItem current = dequeue();
            printf("Visiting: %s (h=%d)\n", current.node.name, current.node.heuristic);

           
            if (current.node.heuristic == 0) {
                printf("Goal found: %s\n", current.node.name);
                return 0;
            }

           
            for (int i = 0; i < 6; i++) {
                if (strcmp(graph[i].name, current.node.name) != 0 && adj[current.node.name[0] - 'A'][i] == 1) {
                    enqueue(graph[i], current.level + 1);
                    count++;
                }
            }
        }

        
        sortLevel(start, rear);

      
        if (rear - start > BEAM_WIDTH) {
            rear = start + BEAM_WIDTH;
        }
    }

    printf("Goal not found.\n");
    return 0;
}

