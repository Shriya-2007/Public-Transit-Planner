#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

#define TRANSFER_PENALTY 300

typedef struct {
    int *dist;
    int *prev;
    int  num_stops;
} DijkstraResult;

DijkstraResult *dijkstra_run(Graph *g, int src_idx);
void            dijkstra_free(DijkstraResult *r);
void            dijkstra_print_path(Graph *g, DijkstraResult *r, int dst_idx);

#endif