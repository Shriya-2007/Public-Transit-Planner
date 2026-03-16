#ifndef GTFS_PARSER_H
#define GTFS_PARSER_H

#include "graph.h"

int  gtfs_parse_stops(Graph *g, const char *filepath);
int  gtfs_parse_stop_times(Graph *g, const char *filepath);
void gtfs_add_walking_edges(Graph *g, double walk_radius_m);

#endif