#include "bike.h"

#include <stdio.h>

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
