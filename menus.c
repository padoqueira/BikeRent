//
// Created by srpadouwu on 12/3/26.
//

#include <stdio.h>
#include "menus.h"

#include "input.h"
#include "terminal.h"

//cabeçalho
void show_header(void) {
    printf("\x1b[36m");
    printf("====================================\n");
    printf("              BIKERENT              \n");
    printf("====================================\n");
    printf("\x1b[0m");
}

void show_menu1(void) {
    int opm;
    show_header();
    printf("\n");
    printf("  1. BTT\n");
    printf("  2. Estrada\n");
    printf("  3. Electrica\n");
    printf("  4. Infantil\n");

    printf("\nEscolha uma opcao: ");
    if (!read_int(&opm)) {
        printf("Invalid input.\n");
        return;
    }
    clear_screen();
}
