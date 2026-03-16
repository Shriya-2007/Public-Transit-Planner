#ifndef GRAPH_H
#define GRAPH_H

#define MAX_STOPS 10000
#define MAX_NAME  64
#define INF       2147483647

typedef struct {
    int    id;
    char   name[MAX_NAME];
    double lat, lon;
} Stop;

typedef struct Edge {
    int          to;
    int          weight;
    int          is_transfer;
    char         mode[16];
    struct Edge *next;
} Edge;

typedef struct {
    Stop  stops[MAX_STOPS];
    Edge *adj[MAX_STOPS];
    int   num_stops;
} Graph;

Graph *graph_create(void);
void   graph_free(Graph *g);
int    graph_add_stop(Graph *g, int id, const char *name, double lat, double lon);
void   graph_add_edge(Graph *g, int from, int to, int weight,
                      int is_transfer, const char *mode);
int    graph_find_stop_by_id(Graph *g, int id);
void   graph_print_stop(Graph *g, int idx);

#endif