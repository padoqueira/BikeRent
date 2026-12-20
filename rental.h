#ifndef RENTAL_H
#define RENTAL_H

#include <time.h>

// Representa um registo de aluguer de bicicleta
typedef struct {
    int id;
    int bike_id;
    char bike_type[16];
    time_t start_time;
    time_t end_time;
    char status;          // 'A' (ativo), 'T' (terminado) ou 'C' (cancelado)
    double price;
} Rental;

#endif
