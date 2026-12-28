#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

/* Graph algorithms - the Navigation System's core requirement */
void dijkstra_shortestPath(Graph *g, int srcId, int destId);
void graph_bfsReachable(Graph *g, int srcId);
void graph_dfsReachable(Graph *g, int idx, int visited[]);   /* recursive DFS */

#endif
