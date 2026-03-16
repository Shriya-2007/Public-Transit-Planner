#define _USE_MATH_DEFINES
#include <math.h>
#include "geo.h"

#define EARTH_RADIUS_M  6371000.0
#define DEG2RAD(d)      ((d) * M_PI / 180.0)
#define WALK_SPEED_MS   1.4          // 5 km/h in m/s

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dlat = DEG2RAD(lat2 - lat1);
    double dlon = DEG2RAD(lon2 - lon1);
    double a    = sin(dlat/2) * sin(dlat/2)
                + cos(DEG2RAD(lat1)) * cos(DEG2RAD(lat2))
                * sin(dlon/2) * sin(dlon/2);
    double c    = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS_M * c;
}

int walking_time_seconds(double lat1, double lon1,
                         double lat2, double lon2) {
    double dist = haversine(lat1, lon1, lat2, lon2);
    return (int)(dist / WALK_SPEED_MS);
}
