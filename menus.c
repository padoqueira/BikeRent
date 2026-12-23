//
// Created by srpadouwu on 12/3/26.
//

#include "menus.h"
#include "session.h"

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
    if (supports_ansi()) printf("\x1b[36m");
    printf("====================================\n");
    printf("              BIKERENT              \n");
    printf("====================================\n");
    if (supports_ansi()) printf("\x1b[0m");
}

int run_main_menu(void) {
    Session *s = calloc(1,sizeof *s);
    if (!load_session(s)) {
        fprintf(stderr,"Erro ao abrir sessao. Verifique a instalacao ou o ficheiro bikerent.bin. Dados preservados.\n");
        free(s);
        return EXIT_FAILURE;
    }
    for (;;) {
        int op = -1, available = 0, rented = 0;
        for (int i = 0; i < s->nb; i++) {
            available += s->bikes[i].status == 'D';
            rented += s->bikes[i].status == 'A';
        }
        show_header();
        printf("Disponiveis: %d | Alugadas: %d | Manutencao: %d\n",
               available,rented,s->nb-available-rented);
        puts("\n  1. Registar aluguer          7. Manutencao");
        puts("  2. Registar devolucao        8. Alugueres por dia");
        puts("  3. Consultar bicicletas      9. Faturacao entre datas");
        puts("  4. Listar alugueres         10. Tipo mais alugado");
        puts("  5. Consultar por numero     11. Duracao media");
        puts("  6. Cancelar aluguer         12. Guardar sessao");
        puts("  0. Guardar e sair");
        printf("\nEscolha uma opcao: ");
        if (!read_int(&op)) {
            if (feof(stdin) || ferror(stdin)) op = 0;
            else { puts("Opcao invalida."); continue; }
        }
        clear_screen();
        switch (op) {
            case 1: show_menu1(s->bikes,s->nb,s->rentals,&s->nr,MAX_RENTALS); break;
            case 2: show_menu2(s->bikes,s->nb,s->rentals,s->nr,s->tariffs,MAX_TARIFFS); break;
            case 3: show_menu3(s->bikes,s->nb); break;
            case 4: show_menu4(s->rentals,s->nr); break;
            case 5: show_menu5(s->rentals,s->nr); break;
            case 6: show_menu6(s->bikes,s->nb,s->rentals,s->nr); break;
            case 7: maintenance(s); break;
            case 8: case 9: case 10: case 11: report_menu(s,op); break;
            case 0: case 12:
                if (!save_session(s)) {
                    fprintf(stderr,"Falha ao guardar. Verifique o espaco e as permissoes.\n");
                    if (feof(stdin) || ferror(stdin)) { free(s); return EXIT_FAILURE; }
                    break;
                }
                puts("Sessao guardada.");
                if (!op) { free(s); return EXIT_SUCCESS; }
                break;
            default: puts("Opcao invalida.");
        }
    }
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

    // Listar apenas os alugueres ainda ativos
    active_count = write_rentals_list(stdout, rentals, total_rentals, 'A');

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

    // Para alugueres importados, pedir o inicio antes de calcular o preco.
    const Rental *found = find_rental_by_id(rentals,total_rentals,rental_id);
    if (found && found->status == 'A' && !found->start_time) {
        time_t start = ask_start();
        if (!start) { puts("Inicio invalido. Aluguer mantido em curso."); return; }
        rentals[found-rentals].start_time = start;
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
    } else if (result < 0) {
        puts("Data ou tarifa invalida. Aluguer mantido em curso.");
    } else {
        printf("\nAluguer #%d nao encontrado ou ja devolvido.\n", rental_id);
    }

    printf("\nPressione Enter para voltar...");
    fflush(stdout);
    wait_for_enter();
    clear_screen();
}

static void print_bikes(FILE *out, const Bike *bikes, int start, int end) {
    fprintf(out,"  ID | Tipo       | Estado | Motivo\n");
    for (int i = start; i < end; i++)
        fprintf(out,"%4d | %-10s | %-6c | %s\n",bikes[i].id,bikes[i].type,
                bikes[i].status,reason_name(&bikes[i]));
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
            printf("Terminal demasiado pequeno\n");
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

        print_bikes(stdout,bikes,startIndex,endIndex);

        printf("\nPagina %d de %d\n", currentpages, totalpages);
        printf("\n [A] Anterior | [D] Seguinte | [E] Exportar frota | [Q] Voltar\n");
        printf("Escolha uma opcao: ");

        if (!read_char(&command)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        if (command == 'E') {
            FILE *f = ask_export();
            if (f) {
                print_bikes(f,bikes,0,totalbikes);
                finish_export(f);
            }
            puts("Enter para continuar.");
            wait_for_enter();
        } else if ((command == 'd'  || command == 'D') && currentpages < totalpages) {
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
        printf("Erro ao ler a frota.\n");
        printf("\nPressione Enter para voltar...");
        fflush(stdout);
        wait_for_enter();
    }

    clear_screen();
}

void show_menu4(const Rental *rentals, int total_rentals) {
    char command = '\0';
    char status_filter = '\0';

    // Manter a listagem aberta ate o utilizador escolher voltar
    do {
        clear_screen();
        show_header();
        printf("\nFiltro: %s\n\n",
               status_filter == 'A' ? "Ativos (A)" :
               status_filter == 'T' ? "Terminados (T)" :
               status_filter == 'C' ? "Cancelados (C)" : "Todos");

        int shown_count = write_rentals_list(stdout, rentals, total_rentals, status_filter);

        printf("\n [L] Todos | [A] Ativos | [T] Terminados | [C] Cancelados | [E] Exportar TXT | [Q] Voltar\n");
        printf("Escolha uma opcao: ");

        // Ler comando de navegacao da listagem
        if (!read_char(&command)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }

        // Atualizar filtro ou exportar a listagem visivel
        if (command == 'L') {
            status_filter = '\0';
        } else if (command == 'A') {
            status_filter = 'A';
        } else if (command == 'T') {
            status_filter = 'T';
        } else if (command == 'C') {
            status_filter = 'C';
        } else if (command == 'E') {
            if (shown_count <= 0) {
                printf("\nNao ha alugueres para exportar com este filtro.\n");
            } else {
                char filename[MAX_FILENAME_LEN] = "";
                char saved_path[MAX_PATH_LEN] = "";
                int export_result = 0;

                printf("\nNome do ficheiro TXT (sera guardado em %s/): ", OUTPUT_DIR);
                if (!read_string(filename, sizeof(filename))) {
                    printf("Nome de ficheiro invalido.\n");
                } else {
                    export_result = export_rentals_txt(rentals, total_rentals, status_filter,
                                                       filename, saved_path, sizeof(saved_path));
                    // Apresentar resultado da exportacao
                    if (export_result == 1) {
                        printf("Listagem guardada em: %s\n", saved_path);
                    } else if (export_result == -1) {
                        printf("Nome de ficheiro invalido (use letras, numeros, '-', '_' ou '.').\n");
                    } else {
                        printf("Erro ao gravar ficheiro em %s/.\n", OUTPUT_DIR);
                    }
                }
            }

            printf("\nPressione Enter para continuar...");
            fflush(stdout);
            wait_for_enter();
        }
    } while (command != 'Q');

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

    // Listar apenas os alugueres ainda ativos
    active_count = write_rentals_list(stdout, rentals, total_rentals, 'A');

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
