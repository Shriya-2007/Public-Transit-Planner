#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

Graph *graph_create(void) {
    Graph *g = calloc(1, sizeof(Graph));
    if (!g) { perror("graph_create"); exit(1); }
    return g;
}

void graph_free(Graph *g) {
    for (int i = 0; i < g->num_stops; i++) {
        Edge *e = g->adj[i];
        while (e) {
            Edge *tmp = e->next;
            free(e);
            e = tmp;
        }
    }
    free(g);
}

int graph_add_stop(Graph *g, int id, const char *name,
                   double lat, double lon) {
    if (g->num_stops >= MAX_STOPS) {
        fprintf(stderr, "graph_add_stop: MAX_STOPS reached\n");
        return -1;
    }
    int idx = g->num_stops++;
    g->stops[idx].id  = id;
    strncpy(g->stops[idx].name, name, MAX_NAME - 1);
    g->stops[idx].lat = lat;
    g->stops[idx].lon = lon;
    g->adj[idx]       = NULL;
    return idx;
}

void graph_add_edge(Graph *g, int from, int to, int weight,
                    int is_transfer, const char *mode) {
    Edge *e = malloc(sizeof(Edge));
    if (!e) { perror("graph_add_edge"); exit(1); }
    e->to          = to;
    e->weight      = weight;
    e->is_transfer = is_transfer;
    strncpy(e->mode, mode ? mode : "?", 15);
    e->next        = g->adj[from];
    g->adj[from]   = e;
}

int graph_find_stop_by_id(Graph *g, int id) {
    for (int i = 0; i < g->num_stops; i++)
        if (g->stops[i].id == id) return i;
    return -1;
}

void graph_print_stop(Graph *g, int idx) {
    Stop *s = &g->stops[idx];
    printf("Stop[%d] id=%d  name='%s'  (%.5f, %.5f)\n",
           idx, s->id, s->name, s->lat, s->lon);
    for (Edge *e = g->adj[idx]; e; e = e->next)
        printf("  -> [%d] %-30s  %3ds  mode=%-6s transfer=%d\n",
               e->to, g->stops[e->to].name, e->weight,
               e->mode, e->is_transfer);
}
