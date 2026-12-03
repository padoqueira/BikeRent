//
// Created by srpadouwu on 12/3/26.

#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>

bool read_int(int *value) {
    char buffer[64] = {0};

    // verificar o tamanho do buffer
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return false;
    }

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int character = 0;
        while ((character = getchar()) != '\n' && character != EOF) {
        }
        return false;
    }

    char *end = NULL;
    errno = 0;

    const long number = strtol(buffer, &end, 10);

    // verificar erros de converção end == byffer verifica se o numero e valido
    //errno == erange verifica o tamanaho ele trava quando o bgl chega a um long
    if (end == buffer || errno == ERANGE) {
        return false;
    }

    //verifica se tem espaços ignorados
    while (isspace(*end)) {
        end++;
    }

    //rejeitar caracteres invalidos
    if (*end == '\0') {
        return false;
    }

    if (number < INT_MIN || number > INT_MAX) {
        return false;
    }

    *value = (int)number;
    return true;
}
