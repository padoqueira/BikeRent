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
#include "rental.h"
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
    int total_bikes = 0;
    int total_rentals = 0;
    int total_tariffs = 0;

    // Alocar frota, alugueres e tarifario em memoria dinamica
    Bike *bikes = malloc(CAPACIDADE_MAX * sizeof(Bike));
    Rental *rentals = malloc(MAX_RENTALS * sizeof(Rental));
    Tariff *tariffs = malloc(MAX_TARIFFS * sizeof(Tariff));

    if (bikes == NULL || rentals == NULL || tariffs == NULL) {
        free(bikes);
        free(rentals);
        free(tariffs);
        printf("Erro ao alocar memoria.\n");
        return;
    }

    total_bikes = load_bikes(BIKES_FILE, bikes, CAPACIDADE_MAX);
    total_tariffs = load_tariffs(TARIFF_FILE, tariffs, MAX_TARIFFS);

    do {
        show_header();

        printf("\n");
        printf("  1. Registar aluguer\n");
        printf("  2. Registar devolucao\n");
        printf("  3. Consultar bicicletas\n");
        printf("  4. Listar alugueres\n");
        printf("  5. Consultar aluguer por numero\n");
        printf("  6. Cancelar aluguer\n");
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
            show_menu1(bikes, total_bikes, rentals, &total_rentals, MAX_RENTALS);
            break;
        case 2:
            clear_screen();
            show_menu2(bikes, total_bikes, rentals, total_rentals, tariffs, total_tariffs);
            break;
        case 3:
            clear_screen();
            show_menu3(bikes, total_bikes);
            break;
        case 4:
            clear_screen();
            show_menu4(rentals, total_rentals);
            break;
        case 5:
            clear_screen();
            show_menu5(rentals, total_rentals);
            break;
        case 6:
            clear_screen();
            show_menu6(bikes, total_bikes, rentals, total_rentals);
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

    free(bikes);
    free(rentals);
    free(tariffs);
}

void show_menu1(Bike *bikes, int total_bikes,
                Rental *rentals, int *total_rentals, int max_rentals) {
    int opm = 0;
    const char *selected_type = NULL;
    Rental created = {0};
    int result = 0;

    show_header();
    printf("\n");
    printf("  1. BTT\n");
    printf("  2. Estrada\n");
    printf("  3. Electrica\n");
    printf("  4. Infantil\n");
    printf("  0. Voltar\n");

    printf("\nEscolha uma opcao: ");
    if (!read_int(&opm)) {
        clear_screen();
        printf("Opcao invalida.\n\n");
        return;
    }

    // Selecionar o tipo de bicicleta conforme a opcao do menu
    switch (opm) {
    case 1:
        selected_type = "BTT";
        break;
    case 2:
        selected_type = "ESTRADA";
        break;
    case 3:
        selected_type = "ELETRICA";
        break;
    case 4:
        selected_type = "INFANTIL";
        break;
    case 0:
        clear_screen();
        return;
    default:
        clear_screen();
        printf("Opcao invalida.\n\n");
        return;
    }

    clear_screen();
    show_header();

    result = create_rental(bikes, total_bikes, rentals, total_rentals, max_rentals,
                           selected_type, &created);

    // Apresentar talao ou mensagem de erro/indisponibilidade
    if (result == 1) {
        char time_buf[32] = "";
        format_rental_time(created.start_time, time_buf, sizeof(time_buf));

        printf("\n--- TALAO DE ALUGUER ---\n");
        printf("Numero do aluguer: %d\n", created.id);
        printf("Bicicleta:         #%d (%s)\n", created.bike_id, created.bike_type);
        printf("Data/hora inicio:  %s\n", time_buf);
        printf("------------------------\n");
    } else if (result == 0) {
        printf("\nNenhuma bicicleta do tipo %s disponivel.\n", selected_type);
    } else {
        printf("\nNao foi possivel registar o aluguer (limite atingido).\n");
    }

    printf("\nPressione Enter para voltar...");
    fflush(stdout);
    wait_for_enter();
    clear_screen();
}

void show_menu2(Bike *bikes, int total_bikes,
                Rental *rentals, int total_rentals,
                const Tariff *tariffs, int total_tariffs) {
    int active_count = 0;
    int rental_id = 0;
    Rental closed = {0};
    int result = 0;

    show_header();
    printf("\n");

    // Percorrer e listar apenas os alugueres ainda ativos
    for (int i = 0; i < total_rentals; i++) {
        if (rentals[i].status == 'A') {
            char start_buf[32] = "";
            format_rental_time(rentals[i].start_time, start_buf, sizeof(start_buf));
            printf("  Aluguer #%d | Bike #%d (%s) | Inicio: %s\n",
                   rentals[i].id,
                   rentals[i].bike_id,
                   rentals[i].bike_type,
                   start_buf);
            active_count++;
        }
    }

    // Informar caso nao exista nenhum aluguer ativo
    if (active_count == 0) {
        printf("Nenhuma bicicleta alugada.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
        clear_screen();
        return;
    }

    printf("\nNumero do aluguer a devolver (0 para voltar): ");
    if (!read_int(&rental_id) || rental_id < 0) {
        printf("Opcao invalida.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
        clear_screen();
        return;
    }

    if (rental_id == 0) {
        clear_screen();
        return;
    }

    result = return_rental(bikes, total_bikes, rentals, total_rentals,
                           tariffs, total_tariffs, rental_id, &closed);

    clear_screen();
    show_header();

    // Apresentar talao final ou mensagem caso o aluguer nao esteja ativo
    if (result == 1) {
        char start_buf[32] = "";
        char end_buf[32] = "";
        format_rental_time(closed.start_time, start_buf, sizeof(start_buf));
        format_rental_time(closed.end_time, end_buf, sizeof(end_buf));

        printf("\n--- TALAO DE DEVOLUCAO ---\n");
        printf("Numero do aluguer: %d\n", closed.id);
        printf("Bicicleta:         #%d (%s)\n", closed.bike_id, closed.bike_type);
        printf("Data/hora inicio:  %s\n", start_buf);
        printf("Data/hora fim:     %s\n", end_buf);
        printf("Valor a pagar:     %.2f EUR\n", closed.price);
        printf("--------------------------\n");
    } else {
        printf("\nAluguer #%d nao encontrado ou ja devolvido.\n", rental_id);
    }

    printf("\nPressione Enter para voltar...");
    fflush(stdout);
    wait_for_enter();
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

void show_menu3(const Bike *bikes, int total_bikes) {
    if (bikes != NULL && total_bikes > 0) {
        show_bikes_paginated(bikes, total_bikes);
    } else {
        printf("Error reading bike data.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
    }

    clear_screen();
}

void show_menu4(const Rental *rentals, int total_rentals) {
    char command = '\0';

    // Manter a listagem aberta ate o utilizador escolher voltar
    do {
        clear_screen();
        show_header();
        printf("\n");

        write_rentals_list(stdout, rentals, total_rentals);

        // Sem alugueres: apenas aguardar Enter para voltar
        if (total_rentals <= 0) {
            printf("\nPressione Enter para voltar...");
            fflush(stdout);
            wait_for_enter();
            break;
        }

        printf("\n [E] Exportar para TXT | [Q] Voltar\n");
        printf("Escolha uma opcao: ");

        // Ler comando de navegacao da listagem
        if (!read_char(&command)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        // Exportar listagem completa para ficheiro TXT em OUTPUT_DIR
        if (command == 'e' || command == 'E') {
            char filename[MAX_FILENAME_LEN] = "";
            char saved_path[MAX_PATH_LEN] = "";
            int export_result = 0;

            printf("\nNome do ficheiro TXT (sera guardado em %s/): ", OUTPUT_DIR);
            if (!read_string(filename, sizeof(filename))) {
                printf("Nome de ficheiro invalido.\n");
            } else {
                export_result = export_rentals_txt(rentals, total_rentals, filename,
                                                   saved_path, sizeof(saved_path));
                // Apresentar resultado da exportacao
                if (export_result == 1) {
                    printf("Listagem guardada em: %s\n", saved_path);
                } else if (export_result == -1) {
                    printf("Nome de ficheiro invalido (use letras, numeros, '-', '_' ou '.').\n");
                } else {
                    printf("Erro ao gravar ficheiro em %s/.\n", OUTPUT_DIR);
                }
            }

            printf("\nPressione Enter para continuar...");
            fflush(stdout);
            wait_for_enter();
        }
    } while (command != 'q' && command != 'Q');

    clear_screen();
}

void show_menu5(const Rental *rentals, int total_rentals) {
    int rental_id = 0;
    const Rental *found = NULL;

    show_header();
    printf("\nNumero do aluguer a consultar (0 para voltar): ");

    // Validar entrada do numero de aluguer
    if (!read_int(&rental_id) || rental_id < 0) {
        printf("Opcao invalida.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
        clear_screen();
        return;
    }

    if (rental_id == 0) {
        clear_screen();
        return;
    }

    found = find_rental_by_id(rentals, total_rentals, rental_id);
    clear_screen();
    show_header();

    // Apresentar os dados do aluguer ou mensagem de nao encontrado
    if (found != NULL) {
        char start_buf[32] = "";
        char end_buf[32] = "";
        format_rental_time(found->start_time, start_buf, sizeof(start_buf));
        format_rental_time(found->end_time, end_buf, sizeof(end_buf));

        printf("\n--- CONSULTA DE ALUGUER ---\n");
        printf("Numero do aluguer: %d\n", found->id);
        printf("Bicicleta:         #%d (%s)\n", found->bike_id, found->bike_type);
        printf("Estado:            %c\n", found->status);
        printf("Data/hora inicio:  %s\n", start_buf);
        printf("Data/hora fim:     %s\n", end_buf);
        printf("Valor:             %.2f EUR\n", found->price);
        printf("---------------------------\n");
    } else {
        printf("\nAluguer #%d nao encontrado.\n", rental_id);
    }

    printf("\nPressione Enter para voltar...");
    fflush(stdout);
    wait_for_enter();
    clear_screen();
}

void show_menu6(Bike *bikes, int total_bikes, Rental *rentals, int total_rentals) {
    int active_count = 0;
    int rental_id = 0;
    Rental cancelled = {0};
    int result = 0;

    show_header();
    printf("\n");

    // Percorrer e listar apenas os alugueres ainda ativos
    for (int i = 0; i < total_rentals; i++) {
        if (rentals[i].status == 'A') {
            char start_buf[32] = "";
            format_rental_time(rentals[i].start_time, start_buf, sizeof(start_buf));
            printf("  Aluguer #%d | Bike #%d (%s) | Inicio: %s\n",
                   rentals[i].id,
                   rentals[i].bike_id,
                   rentals[i].bike_type,
                   start_buf);
            active_count++;
        }
    }

    // Informar caso nao exista nenhum aluguer ativo para cancelar
    if (active_count == 0) {
        printf("Nenhum aluguer ativo para cancelar.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
        clear_screen();
        return;
    }

    printf("\nNumero do aluguer a cancelar (0 para voltar): ");
    if (!read_int(&rental_id) || rental_id < 0) {
        printf("Opcao invalida.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
        clear_screen();
        return;
    }

    if (rental_id == 0) {
        clear_screen();
        return;
    }

    result = cancel_rental(bikes, total_bikes, rentals, total_rentals, rental_id, &cancelled);
    clear_screen();
    show_header();

    // Apresentar confirmacao do cancelamento ou mensagem de erro
    if (result == 1) {
        printf("\nAluguer #%d cancelado com sucesso.\n", cancelled.id);
        printf("Bicicleta #%d (%s) reposta como disponivel (D).\n",
               cancelled.bike_id, cancelled.bike_type);
        printf("Valor cobrado: 0.00 EUR\n");
    } else {
        printf("\nAluguer #%d nao encontrado ou nao esta ativo.\n", rental_id);
    }

    printf("\nPressione Enter para voltar...");
    fflush(stdout);
    wait_for_enter();
    clear_screen();
}
