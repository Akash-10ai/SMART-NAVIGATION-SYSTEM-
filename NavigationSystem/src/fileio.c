#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/fileio.h"

/* Persists locations + roads to a pipe-delimited text file so data
   survives between runs (File Handling requirement). */
int fileio_save(Graph *g) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) { printf("Error: could not open file for saving.\n"); return 0; }

    fprintf(fp, "LOCATIONS %d\n", g->count);
    for (int i = 0; i < g->count; i++) {
        fprintf(fp, "%d|%s|%d\n", g->locations[i].id, g->locations[i].name, g->locations[i].active);
    }

    /* store each undirected road once (src id < dest id) */
    int roadCount = 0;
    for (int i = 0; i < g->count; i++) {
        AdjNode *cur = g->adjList[i];
        while (cur) {
            if (g->locations[i].id < cur->destId) roadCount++;
            cur = cur->next;
        }
    }
    fprintf(fp, "ROADS %d\n", roadCount);
    for (int i = 0; i < g->count; i++) {
        AdjNode *cur = g->adjList[i];
        while (cur) {
            if (g->locations[i].id < cur->destId) {
                fprintf(fp, "%d|%d|%d\n", g->locations[i].id, cur->destId, cur->weight);
            }
            cur = cur->next;
        }
    }

    int failed = ferror(fp);
    if (fclose(fp) != 0) failed = 1;
    return !failed;
}

int fileio_load(Graph *g) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) return 0;  /* first run - nothing saved yet, not an error */

    graph_init(g);

    char line[200];
    int locCount = 0;
    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return 0; }
    sscanf(line, "LOCATIONS %d", &locCount);

    for (int i = 0; i < locCount && i < MAX_LOCATIONS; i++) {
        if (!fgets(line, sizeof(line), fp)) break;
        char *token = strtok(line, "|");
        if (!token) continue;
        int id = atoi(token);

        token = strtok(NULL, "|");
        char name[MAX_NAME_LEN] = "";
        if (token) {
            strncpy(name, token, MAX_NAME_LEN - 1);
            name[MAX_NAME_LEN - 1] = '\0';
        }

        token = strtok(NULL, "|");
        int active = token ? atoi(token) : 1;

        g->locations[i].id = id;
        strcpy(g->locations[i].name, name);
        g->locations[i].active = active;
        g->adjList[i] = NULL;
        g->count++;
    }

    int roadCount = 0;
    if (fgets(line, sizeof(line), fp)) sscanf(line, "ROADS %d", &roadCount);
    for (int i = 0; i < roadCount; i++) {
        if (!fgets(line, sizeof(line), fp)) break;
        int src, dest, weight;
        if (sscanf(line, "%d|%d|%d", &src, &dest, &weight) == 3) {
            graph_addRoad(g, src, dest, weight);
        }
    }

    fclose(fp);
    return 1;
}
