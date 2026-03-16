#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include "dijkstra.h"
#include "gtfs_parser.h"

static void list_stops(Graph *g) {
    printf("\n  +--------------------------------------------------+\n");
    printf("  |  %-5s  %-35s        |\n", "ID", "Stop Name");
    printf("  +--------------------------------------------------+\n");
    for (int i = 0; i < g->num_stops; i++)
        printf("  |  %-5d  %-35s        |\n",
               g->stops[i].id, g->stops[i].name);
    printf("  +--------------------------------------------------+\n\n");
}

int main(int argc, char *argv[]) {
    const char *stops_file      = "data/stops.txt";
    const char *stop_times_file = "data/stop_times.txt";

    if (argc == 3) {
        stops_file      = argv[1];
        stop_times_file = argv[2];
    }

    printf("\n");
    printf("  ====================================================\n");
    printf("       DELHI PUBLIC TRANSIT PLANNER  v1.0\n");
    printf("  ====================================================\n\n");

    Graph *g = graph_create();

    if (gtfs_parse_stops(g, stops_file) < 0) {
        fprintf(stderr, "Failed to load stops.\n");
        graph_free(g);
        return 1;
    }
    if (gtfs_parse_stop_times(g, stop_times_file) < 0) {
        fprintf(stderr, "Failed to load stop times.\n");
        graph_free(g);
        return 1;
    }

    gtfs_add_walking_edges(g, 600.0);
    printf("\n  Graph ready: %d stops loaded.\n", g->num_stops);

    while (1) {
        list_stops(g);

        int src_id = 0, dst_id = 0;

        printf("  Enter SOURCE stop ID (0 to quit): ");
        if (scanf("%d", &src_id) != 1 || src_id == 0) break;

        printf("  Enter DESTINATION stop ID (0 to quit): ");
        if (scanf("%d", &dst_id) != 1 || dst_id == 0) break;

        int src_idx = graph_find_stop_by_id(g, src_id);
        int dst_idx = graph_find_stop_by_id(g, dst_id);

        if (src_idx < 0) {
            printf("  [!] Stop ID %d not found. Try again.\n\n", src_id);
            continue;
        }
        if (dst_idx < 0) {
            printf("  [!] Stop ID %d not found. Try again.\n\n", dst_id);
            continue;
        }
        if (src_idx == dst_idx) {
            printf("  [!] Source and destination are the same!\n\n");
            continue;
        }

        printf("\n  [*] Finding best route from %s to %s ...\n",
               g->stops[src_idx].name, g->stops[dst_idx].name);

        DijkstraResult *res = dijkstra_run(g, src_idx);
        dijkstra_print_path(g, res, dst_idx);
        dijkstra_free(res);
    }

    graph_free(g);
    printf("  Goodbye!\n\n");
    return 0;
}

