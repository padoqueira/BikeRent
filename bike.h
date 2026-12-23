#ifndef BIKE_H
#define BIKE_H

typedef struct {
    int id;
    char type[16];
    char status;  // D disponivel, A alugada, M manutencao
    char reason;  // A avaria, R revisao, O outro, zero se desconhecido
} Bike;

int type_index(const char *type);
const char *type_name(int index);
int load_bikes(const char *path, Bike *bikes, int max_bikes);

#endif