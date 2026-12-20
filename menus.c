//
// Created by srpadouwu on 12/3/26.
//

#include "menus.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "bike.h"
#include "config.h"
#include "input.h"
#include "terminal.h"

// cabeçalho
void show_header(void) {
    printf("\x1b[36m");
    printf("====================================\n");
    printf("              BIKERENT              \n");
    printf("====================================\n");
    printf("\x1b[0m");
}

void run_main_menu(void) {
    int op = 0;

    do {
        show_header();

        printf("\n");
        printf("  1. Registar aluguer\n");
        printf("  2. Registar devolucao\n");
        printf("  3. Consultar bicicletas\n");
        printf("  0. Sair\n");

        printf("\nEscolha uma opcao: ");
        if (!read_int(&op)) {
            if (feof(stdin)) {
                break;
            }
            clear_screen();
            printf("Opcao invalida.\n\n");
            op = -1;
            continue;
        }

        switch (op) {
        case 1:
            clear_screen();
            show_menu1();
            break;
        case 2:
            clear_screen();
            show_menu2();
            break;
        case 3:
            clear_screen();
            show_menu3();
            break;
        case 0:
            printf("sair\n");
            break;
        default:
            clear_screen();
            printf("Opcao invalida.\n\n");
            break;
        }
    } while (op != 0);
}

void show_menu1(void) {
    int opm;
    show_header();
    printf("\n");
    printf("  1. BTT\n");
    printf("  2. Estrada\n");
    printf("  3. Electrica\n");
    printf("  4. Infantil\n");
    printf("  0. Voltar\n");

    printf("\nEscolha uma opcao: ");
    if (!read_int(&opm)) {
        printf("Invalid input.\n");
        return;
    }
    if (opm == 0) {
        clear_screen();
        return;
    }
    clear_screen();
}

void show_menu2(void) {
    int opm;
    show_header();

    int bikeRented = 0;
    bool hasbikeRented = bikeRented > 0;

    if (hasbikeRented) {
        printf("\n");
        printf("  1. nenhuma bike alugada\n");

        printf("\nEscolha uma opcao: ");
        if (!read_int(&opm)) {
            printf("Invalid input.\n");
            return;
        }
    } else {
        printf("Nenhuma bicicleta alugada.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
    }
    clear_screen();
}

static void show_bikes_paginated(const Bike *bikes, int totalbikes) {
    int currentpages = 1;
    char command = '\0';

    do {
        clear_screen();
        show_header();

        const int terminalHeight = get_terminal_height();
        const int bikesperpage = terminalHeight - RESERVED_LINES;

        if (bikesperpage <= 0) {
            printf("Terminal is too short\n");
            printf("\nPressione Enter para voltar...");
            fflush(stdout);
            wait_for_enter();
            break;
        }

        const int totalpages = (totalbikes + bikesperpage - 1) / bikesperpage;

        if (currentpages > totalpages) {
            currentpages = totalpages;
        }

        const int startIndex = (currentpages - 1) * bikesperpage;
        int endIndex = startIndex + bikesperpage;

        if (endIndex > totalbikes) {
            endIndex = totalbikes;
        }

        for (int i = startIndex; i < endIndex; i++) {
            printf("%d | %s | %c\n",
                   bikes[i].id,
                   bikes[i].type,
                   bikes[i].status);
        }

        printf("\nPagina %d de %d\n", currentpages, totalpages);
        printf("\n [A] Anterior | [D] Seguinte | [Q] Voltar\n");
        printf("Escolha uma opcao: ");

        if (!read_char(&command)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        if ((command == 'd' || command == 'D') && currentpages < totalpages) {
            currentpages++;
        } else if ((command == 'a' || command == 'A') && currentpages > 1) {
            currentpages--;
        }
    } while (command != 'Q' && command != 'q');
}

void show_menu3(void) {
    Bike *bikes = malloc(CAPACIDADE_MAX * sizeof(Bike));
    if (bikes == NULL) {
        printf("Error allocating memory.\n");
        return;
    }

    const int totalbikes = load_bikes(BIKES_FILE, bikes, CAPACIDADE_MAX);

    if (totalbikes > 0) {
        show_bikes_paginated(bikes, totalbikes);
    } else {
        printf("Error reading bike data.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
    }

    free(bikes);
    clear_screen();
}
