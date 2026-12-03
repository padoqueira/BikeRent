#include <stdbool.h>
#include <stdio.h>
#include "bike.h"
#include <stdlib.h>
#include "config.h"
#include "terminal.h"
#include "menus.h"



int main(void) {
  int op = 0;

  do {
    printf("\x1b[36m");
    printf("====================================\n");
    printf("              BIKERENT              \n");
    printf("====================================\n");
    printf("\x1b[0m");

    printf("\n");
    printf("  1. Registar aluguer\n");
    printf("  2. Registar devolucao\n");
    printf("  3. Consultar bicicletas\n");
    printf("  0. Sair\n");

    printf("\nEscolha uma opcao: ");
    scanf("%d", &op);

    switch (op) {
    case 1:
      clear_screen();
      printf("registar aluguer\n");
      show_menu1();
      break;
    case 2:
      clear_screen();
      printf("registar devolucao\n");
      show_menu2();
      break;
    case 3:
      clear_screen();
      printf("consultar bicicletas\n");
      show_menu3();
      break;
    case 0:
      printf("sair");
      break;
    default: ;
    }
  } while (op != 0);

  return 0;
}
