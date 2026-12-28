#include <stdio.h>
#include "../include/dijkstra.h"
#include "../include/queue.h"

/* Recursive helper: prints the shortest path from source to `idx`
   by walking backwards through `prev[]` and printing on the way out
   of the recursion (Recursion requirement). */
static void printPathRecursive(int prev[], int idx, Graph *g) {
    if (prev[idx] != -1) {
        printPathRecursive(prev, prev[idx], g);
        printf(" -> ");
    }
    printf("%s", g->locations[idx].name);
}

/* Dijkstra's shortest path - O(V^2) array-based implementation.
   Fine for the graph sizes this console app targets (documented in
   docs/complexity_analysis.md). */
void dijkstra_shortestPath(Graph *g, int srcId, int destId) {
    int s = graph_findIndexById(g, srcId);
    int d = graph_findIndexById(g, destId);
    if (s == -1 || d == -1) {
        printf("Invalid location ID(s).\n");
        return;
    }

    int dist[MAX_LOCATIONS];
    int visited[MAX_LOCATIONS];
    int prev[MAX_LOCATIONS];

    for (int i = 0; i < g->count; i++) {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;
    }
    dist[s] = 0;

    for (int count = 0; count < g->count; count++) {
        int u = -1, minDist = INF;
        for (int i = 0; i < g->count; i++) {
            if (!visited[i] && g->locations[i].active && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }
        if (u == -1) break;  /* remaining nodes are unreachable */
        visited[u] = 1;

        AdjNode *cur = g->adjList[u];
        while (cur) {
            int v = graph_findIndexById(g, cur->destId);
            if (v != -1 && g->locations[v].active && !visited[v]) {
                int newDist = dist[u] + cur->weight;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    prev[v] = u;
                }
            }
            cur = cur->next;
        }
    }

    if (dist[d] == INF) {
        printf("\nNo path exists between %s and %s.\n",
               g->locations[s].name, g->locations[d].name);
        return;
    }

    printf("\nShortest distance: %d km\n", dist[d]);
    printf("Route: ");
    printPathRecursive(prev, d, g);
    printf("\n");
}

/* BFS reachability using the Queue module */
void graph_bfsReachable(Graph *g, int srcId) {
    int s = graph_findIndexById(g, srcId);
    if (s == -1) { printf("Invalid location ID.\n"); return; }

    int visited[MAX_LOCATIONS] = {0};
    Queue q;
    queue_init(&q);
    queue_enqueue(&q, s);
    visited[s] = 1;

    printf("\nLocations reachable from %s:\n", g->locations[s].name);
    while (!queue_isEmpty(&q)) {
        int u = queue_dequeue(&q);
        printf(" - %s\n", g->locations[u].name);
        AdjNode *cur = g->adjList[u];
        while (cur) {
            int v = graph_findIndexById(g, cur->destId);
            if (v != -1 && g->locations[v].active && !visited[v]) {
                visited[v] = 1;
                queue_enqueue(&q, v);
            }
            cur = cur->next;
        }
    }
}

/* Recursive DFS traversal */
void graph_dfsReachable(Graph *g, int idx, int visited[]) {
    visited[idx] = 1;
    printf(" - %s\n", g->locations[idx].name);
    AdjNode *cur = g->adjList[idx];
    while (cur) {
        int v = graph_findIndexById(g, cur->destId);
        if (v != -1 && g->locations[v].active && !visited[v]) {
            graph_dfsReachable(g, v, visited);
        }
        cur = cur->next;
    }
}
