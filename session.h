#ifndef SESSION_H
#define SESSION_H
#include "config.h"
#include "rental.h"
#include <stdbool.h>

// Estrutura alocada no heap. Os IDs dos alugueres seguem a ordem de insercao.
typedef struct {
    int nb, nr;
    Bike bikes[CAPACIDADE_MAX];
    Rental rentals[MAX_RENTALS];
    Tariff tariffs[MAX_TARIFFS];
} Session;

bool load_session(Session *s);
bool save_session(const Session *s);
void report_menu(const Session *s, int option);
void maintenance(Session *s);
const char *reason_name(const Bike *b);
FILE *ask_export(void);
void finish_export(FILE *f);
time_t ask_start(void);
#endif
