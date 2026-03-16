#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gtfs_parser.h"
#include "geo.h"

static void trim(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' ||
                       s[len-1] == ' '))
        s[--len] = '\0';
}

int gtfs_parse_stops(Graph *g, const char *filepath) {
    FILE *f = fopen(filepath, "r");
    if (!f) { perror(filepath); return -1; }

    char line[512];
    fgets(line, sizeof(line), f);   // skip header

    int count = 0;
    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (line[0] == '\0') continue;

        int    id  = 0;
        char   name[MAX_NAME] = {0};
        double lat = 0, lon   = 0;

        if (sscanf(line, "%d,%63[^,],%lf,%lf",
                   &id, name, &lat, &lon) == 4) {
            graph_add_stop(g, id, name, lat, lon);
            count++;
        }
    }
    fclose(f);
    printf("[GTFS] Loaded %d stops from '%s'\n", count, filepath);
    return count;
}

int gtfs_parse_stop_times(Graph *g, const char *filepath) {
    FILE *f = fopen(filepath, "r");
    if (!f) { perror(filepath); return -1; }

    char line[512];
    fgets(line, sizeof(line), f);   // skip header

    int prev_trip   = -1;
    int prev_stop   = -1;
    int prev_depart = -1;
    int edges       = 0;

    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (line[0] == '\0') continue;

        int trip_id, stop_id, arr, dep, seq;
        if (sscanf(line, "%d,%d,%d,%d,%d",
                   &trip_id, &stop_id, &arr, &dep, &seq) != 5) continue;

        int stop_idx = graph_find_stop_by_id(g, stop_id);
        if (stop_idx < 0) continue;

        if (trip_id == prev_trip && prev_stop >= 0 && prev_depart >= 0) {
            int travel_time = arr - prev_depart;
            if (travel_time > 0) {
                graph_add_edge(g, prev_stop, stop_idx,
                               travel_time, 0, "transit");
                edges++;
            }
        }

        if (trip_id != prev_trip)
            prev_trip = trip_id;

        prev_stop   = stop_idx;
        prev_depart = dep;
    }

    fclose(f);
    printf("[GTFS] Loaded %d transit edges from '%s'\n", edges, filepath);
    return edges;
}

void gtfs_add_walking_edges(Graph *g, double walk_radius_m) {
    int added = 0;
    for (int i = 0; i < g->num_stops; i++) {
        for (int j = i + 1; j < g->num_stops; j++) {
            double dist = haversine(g->stops[i].lat, g->stops[i].lon,
                                    g->stops[j].lat, g->stops[j].lon);
            if (dist <= walk_radius_m) {
                int wt = walking_time_seconds(
                             g->stops[i].lat, g->stops[i].lon,
                             g->stops[j].lat, g->stops[j].lon);
                // Bidirectional walking edges
                graph_add_edge(g, i, j, wt, 1, "walk");
                graph_add_edge(g, j, i, wt, 1, "walk");
                added += 2;
            }
        }
    }
    printf("[GTFS] Added %d walking edges (radius=%.0fm)\n",
           added, walk_radius_m);
}
