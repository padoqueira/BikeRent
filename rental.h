#ifndef RENTAL_H
#define RENTAL_H

#include <stdio.h>
#include <time.h>
#include "bike.h"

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

// Representa o tarifario de um tipo de bicicleta
typedef struct {
    char type[16];
    double hourly_rate;
    double daily_rate;
} Tariff;

int load_tariffs(const char *path, Tariff *tariffs, int max_tariffs);
int create_rental(Bike *bikes, int total_bikes,
                  Rental *rentals, int *total_rentals, int max_rentals,
                  const char *type, Rental *out_rental);
int return_rental(Bike *bikes, int total_bikes,
                  Rental *rentals, int total_rentals,
                  const Tariff *tariffs, int total_tariffs,
                  int rental_id, Rental *out_rental);
const Rental *find_rental_by_id(const Rental *rentals, int total_rentals, int rental_id);
int cancel_rental(Bike *bikes, int total_bikes,
                  Rental *rentals, int total_rentals,
                  int rental_id, Rental *out_rental);
void format_rental_time(time_t timestamp, char *buffer, size_t size);
int write_rentals_list(FILE *stream, const Rental *rentals, int total_rentals,
                       char status_filter);
FILE *open_export(const char *filename, char *out_path, size_t out_path_size);
int export_rentals_txt(const Rental *rentals, int total_rentals,
                       char status_filter, const char *filename,
                       char *out_path, size_t out_path_size);

#endif
