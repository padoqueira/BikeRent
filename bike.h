#ifndef BIKE_H
#define BIKE_H

typedef struct {
    int id;
    char type[16];
    char status;
} Bike;

int load_bikes(const char *path, Bike *bikes, int max_bikes);

#endif