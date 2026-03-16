#include <stdio.h>
#include <stdlib.h>
#include "dijkstra.h"
#include "heap.h"

DijkstraResult *dijkstra_run(Graph *g, int src_idx) {
    int n = g->num_stops;

    DijkstraResult *r = malloc(sizeof(DijkstraResult));
    r->dist      = malloc(sizeof(int) * n);
    r->prev      = malloc(sizeof(int) * n);
    r->num_stops = n;

    for (int i = 0; i < n; i++) {
        r->dist[i] = INF;
        r->prev[i] = -1;
    }
    r->dist[src_idx] = 0;

    MinHeap *heap = heap_create(4 * n);
    heap_push(heap, src_idx, 0);

    while (!heap_empty(heap)) {
        HeapNode cur = heap_pop(heap);
        int u = cur.stop_idx;

        if (cur.dist > r->dist[u]) continue;

        for (Edge *e = g->adj[u]; e; e = e->next) {
            int v        = e->to;
            int penalty  = e->is_transfer ? TRANSFER_PENALTY : 0;
            int new_dist = r->dist[u] + e->weight + penalty;

            if (new_dist < r->dist[v]) {
                r->dist[v] = new_dist;
                r->prev[v] = u;
                heap_push(heap, v, new_dist);
            }
        }
    }

    heap_free(heap);
    return r;
}

void dijkstra_free(DijkstraResult *r) {
    free(r->dist);
    free(r->prev);
    free(r);
}

void dijkstra_print_path(Graph *g, DijkstraResult *r, int dst_idx) {
    if (r->dist[dst_idx] == INF) {
        printf("  No path found.\n");
        return;
    }

    int path[MAX_STOPS], len = 0;
    for (int v = dst_idx; v != -1; v = r->prev[v])
        path[len++] = v;

    printf("\n  ============================================\n");
    printf("   >> TRANSIT ROUTE  (%d stops)\n", len);
    printf("  ============================================\n");
    for (int i = len - 1; i >= 0; i--) {
        int idx = path[i];
        if (i == len - 1)
            printf("  [START]  %s\n", g->stops[idx].name);
        else if (i == 0)
            printf("  [ END ]  %s\n", g->stops[idx].name);
        else
            printf("     |     %s\n", g->stops[idx].name);
    }

    int total = r->dist[dst_idx];
    printf("  ============================================\n");
    printf("  Total time : %d min %d sec\n",
           total / 60, total % 60);
    printf("  ============================================\n\n");
}
