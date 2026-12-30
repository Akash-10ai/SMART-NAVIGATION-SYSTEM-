#ifndef GRAPH_H
#define GRAPH_H

#include <limits.h>
#include "location.h"

#define MAX_LOCATIONS 100
#define INF INT_MAX
#define MAX_DISTANCE 100000  /* km per road; keeps path sums within int */

/* Adjacency list node - a road from one location to a neighboring one.
   Dynamic Memory Allocation requirement: allocated/freed at runtime. */
typedef struct AdjNode {
    int destId;
    int weight;              /* distance in km */
    struct AdjNode *next;
} AdjNode;

/* Trees/Graph/Hashing requirement: adjacency-list graph */
typedef struct {
    Location  locations[MAX_LOCATIONS];
    AdjNode  *adjList[MAX_LOCATIONS];  /* indexed by array position, not id */
    int       count;
} Graph;

void graph_init(Graph *g);
int  graph_isValidName(const char *name);
int  graph_addLocation(Graph *g, const char *name);
int  graph_findIndexById(Graph *g, int id);
int  graph_findIndexByName(Graph *g, const char *name);
int  graph_updateLocation(Graph *g, int id, const char *newName);
int  graph_deleteLocation(Graph *g, int id);
int  graph_addRoad(Graph *g, int srcId, int destId, int weight);
int  graph_removeRoad(Graph *g, int srcId, int destId);
void graph_displayAll(Graph *g);
void graph_freeAdjList(Graph *g);
int  graph_totalRoads(Graph *g);

#endif
