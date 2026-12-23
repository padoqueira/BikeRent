#include "bike.h"
#include "config.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

const char *type_name(int index) {
    const char *names[] = {"BTT", "ESTRADA", "ELETRICA", "INFANTIL"};
    return index >= 0 && index < MAX_TARIFFS ? names[index] : NULL;
}

int type_index(const char *type) {
    for (int i = 0; type && i < MAX_TARIFFS; ++i)
        if (!strcmp(type, type_name(i))) return i;
    return -1;
}

int load_bikes(const char *path, Bike *bikes, int max_bikes) {
    if (!path || !bikes || max_bikes <= 0) return -1;
    FILE *file = fopen(path, "r");
    if (!file) return -1;

    int count = 0, excess = 0, invalid = 0;
    char line[256] = "";
    while (fgets(line, sizeof line, file)) {
        Bike bike = {0};
        char number[32] = "", extra = 0;
        if (!strchr(line, '\n') && !feof(file)) {
            int c = 0;
            while ((c = fgetc(file)) != EOF && c != '\n') {}
            invalid++;
            continue;
        }
        if (sscanf(line, "%31s %15s %c %c", number, bike.type, &bike.status, &extra) != 3) {
            invalid++;
            continue;
        }
        char *end = NULL;
        errno = 0;
        long id = strtol(number, &end, 10);
        bike.status = toupper((unsigned char)bike.status);
        if (errno || *end || id <= 0 || id > INT_MAX || type_index(bike.type) < 0 ||
            !strchr("DAM", bike.status)) {
            invalid++;
            continue;
        }
        bike.id = (int)id;
        int i = 0;
        while (i < count && bikes[i].id != bike.id) i++;
        if (i < count) invalid++;
        else if (count == max_bikes) excess++;
        else bikes[count++] = bike;
    }
    if (invalid) fprintf(stderr, "%d linhas invalidas ou repetidas ignoradas.\n", invalid);
    if (excess) fprintf(stderr, "Capacidade %d atingida. %d bicicletas excluidas da instalacao.\n", max_bikes, excess);
    if (ferror(file)) count = -1;
    fclose(file);
    return count;
}
