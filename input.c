//
// Created by srpadouwu on 12/3/26.

#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

bool read_int(int *value) {
    char buffer[64] = {0};

    // Check if the input was read successfully
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return false;
    }

    char *end = NULL;
    errno = 0;

    const long number = strtol(buffer, &end, 10);

    return false;
}
