#include <stdio.h>
#include <stdlib.h>

#include "bike.h"
#include "config.h"
#include "menus.h"

int main(void) {
    Fleet fleet = {0};
    if (!fleet_init(&fleet, CAPACIDADE_MAX)) {
        fprintf(stderr, "Erro ao reservar memoria para a frota.\n");
        return EXIT_FAILURE;
    }

    if (fleet_load(&fleet, BIKES_FILE) <= 0) {
        fprintf(stderr, "Nao foi possivel carregar bicicletas de %s.\n", BIKES_FILE);
        fleet_free(&fleet);
        return EXIT_FAILURE;
    }

    run_main_menu(&fleet);
    fleet_free(&fleet);
    return EXIT_SUCCESS;
}
