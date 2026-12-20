//
// Created by srpadouwu on 12/3/26.

#include "input.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void clear_input_buffer(void) {
    int character = 0;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

bool read_int(int *value) {
    char buffer[64] = {0};

    if (value == NULL || fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return false;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        clear_input_buffer();
        return false;
    }

    char *end = NULL;
    errno = 0;

    const long number = strtol(buffer, &end, 10);

    // verificar erros de conversao: end == buffer indica numero invalido,
    // errno == ERANGE indica overflow/underflow do long
    if (end == buffer || errno == ERANGE) {
        return false;
    }

    // ignorar espacos finais
    while (isspace((unsigned char)*end)) {
        end++;
    }

    // rejeitar caracteres invalidos restantes
    if (*end != '\0') {
        return false;
    }

    if (number < INT_MIN || number > INT_MAX) {
        return false;
    }

    *value = (int)number;
    return true;
}

bool read_char(char *value) {
    char buffer[64] = {0};

    if (value == NULL || fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return false;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        clear_input_buffer();
        return false;
    }

    size_t i = 0;
    while (isspace((unsigned char)buffer[i])) {
        i++;
    }

    if (buffer[i] == '\0') {
        return false;
    }

    const char ch = buffer[i++];

    while (isspace((unsigned char)buffer[i])) {
        i++;
    }

    if (buffer[i] != '\0') {
        return false;
    }

    *value = ch;
    return true;
}

void wait_for_enter(void) {
    clear_input_buffer();
}
