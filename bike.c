#include "bike.h"

#include <stdio.h>
#include <stdlib.h>

int load_bikes(const char *path, Bike *bikes, int max_bikes) {
    if (path == NULL || bikes == NULL || max_bikes <= 0) {
        return -1;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    int count = 0;
    Bike bike = {0};

    while (count < max_bikes &&
           fscanf(file, "%d %15s %c", &bike.id, bike.type, &bike.status) == 3) {
        bikes[count] = bike;
        count++;
    }

    fclose(file);
    return count;
}

bool fleet_init(Fleet *fleet, int capacity) {
    if (fleet == NULL || capacity <= 0) {
        return false;
    }

    Bike *bikes = calloc((size_t)capacity, sizeof(Bike));
    if (bikes == NULL) {
        fleet->bikes = NULL;
        fleet->total = 0;
        fleet->capacity = 0;
        return false;
    }

    fleet->bikes = bikes;
    fleet->total = 0;
    fleet->capacity = capacity;
    return true;
}

int fleet_load(Fleet *fleet, const char *path) {
    if (fleet == NULL || fleet->bikes == NULL || fleet->capacity <= 0) {
        return -1;
    }

    const int count = load_bikes(path, fleet->bikes, fleet->capacity);
    if (count < 0) {
        fleet->total = 0;
        return -1;
    }

    fleet->total = count;
    return count;
}

void fleet_free(Fleet *fleet) {
    if (fleet == NULL) {
        return;
    }

    free(fleet->bikes);
    fleet->bikes = NULL;
    fleet->total = 0;
    fleet->capacity = 0;
}
