#ifndef BIKE_H
#define BIKE_H

#include <stdbool.h>

typedef struct {
    int id;
    char type[16];
    char status;
} Bike;

typedef struct {
    Bike *bikes;
    int total;
    int capacity;
} Fleet;

int load_bikes(const char *path, Bike *bikes, int max_bikes);
bool fleet_init(Fleet *fleet, int capacity);
int fleet_load(Fleet *fleet, const char *path);
void fleet_free(Fleet *fleet);

#endif