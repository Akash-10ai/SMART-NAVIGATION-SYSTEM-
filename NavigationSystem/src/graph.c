#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/graph.h"

void graph_init(Graph *g) {
    g->count = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        g->adjList[i] = NULL;
    }
}

int graph_addLocation(Graph *g, const char *name) {
    if (g->count >= MAX_LOCATIONS) return -1;
    int idx = g->count;
    g->locations[idx].id = idx + 1;   /* simple sequential id */
    strncpy(g->locations[idx].name, name, MAX_NAME_LEN - 1);
    g->locations[idx].name[MAX_NAME_LEN - 1] = '\0';
    g->locations[idx].active = 1;
    g->adjList[idx] = NULL;
    g->count++;
    return g->locations[idx].id;
}

int graph_findIndexById(Graph *g, int id) {
    for (int i = 0; i < g->count; i++)
        if (g->locations[i].id == id && g->locations[i].active) return i;
    return -1;
}

/* Linear search by name */
int graph_findIndexByName(Graph *g, const char *name) {
    for (int i = 0; i < g->count; i++)
        if (g->locations[i].active && strcmp(g->locations[i].name, name) == 0)
            return i;
    return -1;
}

int graph_updateLocation(Graph *g, int id, const char *newName) {
    int idx = graph_findIndexById(g, id);
    if (idx == -1) return 0;
    strncpy(g->locations[idx].name, newName, MAX_NAME_LEN - 1);
    g->locations[idx].name[MAX_NAME_LEN - 1] = '\0';
    return 1;
}

/* Soft delete: keeps array positions stable (adjList is index-aligned)
   and frees that node's own adjacency list. */
int graph_deleteLocation(Graph *g, int id) {
    int idx = graph_findIndexById(g, id);
    if (idx == -1) return 0;
    g->locations[idx].active = 0;

    AdjNode *cur = g->adjList[idx];
    while (cur) {
        AdjNode *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    g->adjList[idx] = NULL;
    return 1;
}

int graph_addRoad(Graph *g, int srcId, int destId, int weight) {
    int s = graph_findIndexById(g, srcId);
    int d = graph_findIndexById(g, destId);
    if (s == -1 || d == -1 || s == d) return 0;

    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    if (!node) return 0;
    node->destId = destId;
    node->weight = weight;
    node->next = g->adjList[s];
    g->adjList[s] = node;

    /* roads are two-way */
    AdjNode *node2 = (AdjNode *)malloc(sizeof(AdjNode));
    if (!node2) return 0;
    node2->destId = srcId;
    node2->weight = weight;
    node2->next = g->adjList[d];
    g->adjList[d] = node2;

    return 1;
}

int graph_removeRoad(Graph *g, int srcId, int destId) {
    int s = graph_findIndexById(g, srcId);
    if (s != -1) {
        AdjNode *cur = g->adjList[s], *prev = NULL;
        while (cur) {
            if (cur->destId == destId) {
                if (prev) prev->next = cur->next; else g->adjList[s] = cur->next;
                free(cur);
                break;
            }
            prev = cur; cur = cur->next;
        }
    }
    int d = graph_findIndexById(g, destId);
    if (d != -1) {
        AdjNode *cur = g->adjList[d], *prev = NULL;
        while (cur) {
            if (cur->destId == srcId) {
                if (prev) prev->next = cur->next; else g->adjList[d] = cur->next;
                free(cur);
                break;
            }
            prev = cur; cur = cur->next;
        }
    }
    return 1;
}

void graph_displayAll(Graph *g) {
    printf("\n%-6s %-25s %s\n", "ID", "Location Name", "Connected Roads (dest:km)");
    printf("--------------------------------------------------------------\n");
    int shown = 0;
    for (int i = 0; i < g->count; i++) {
        if (!g->locations[i].active) continue;
        shown = 1;
        printf("%-6d %-25s", g->locations[i].id, g->locations[i].name);
        AdjNode *cur = g->adjList[i];
        if (!cur) { printf("(no roads)\n"); continue; }
        while (cur) {
            printf(" -> %d:%dkm", cur->destId, cur->weight);
            cur = cur->next;
        }
        printf("\n");
    }
    if (!shown) printf("(no locations yet)\n");
}

int graph_totalRoads(Graph *g) {
    int total = 0;
    for (int i = 0; i < g->count; i++) {
        AdjNode *cur = g->adjList[i];
        while (cur) { total++; cur = cur->next; }
    }
    return total / 2;  /* undirected roads are stored on both endpoints */
}

void graph_freeAdjList(Graph *g) {
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        AdjNode *cur = g->adjList[i];
        while (cur) {
            AdjNode *tmp = cur;
            cur = cur->next;
            free(tmp);
        }
        g->adjList[i] = NULL;
    }
}
