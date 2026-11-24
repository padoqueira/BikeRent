#include <stdio.h>

void clearScreen(void) {
    printf("\x1b[2J\x1b[H");
    fflush(stdout);
}

void showHeader(void) {
  printf("\x1b[36m");
    printf("====================================\n");
    printf("              BIKERENT              \n");
    printf("====================================\n");
    printf("\x1b[0m");
}

void showMenu1(void) {
  int opm1;
  showHeader();
  printf("\n");
  printf("  1. BTT\n");
  printf("  2. Estrada\n");
  printf("  2. Electrica\n");
  printf("  2. Infantil\n");

  printf("\nEscolha uma opcao: ");
  scanf("%d", &opm1);
  clearScreen();
}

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

    switch(op){
      case 1: 
       clearScreen();
       printf("registar aluguer\n");
       showMenu1();
      break;
      case 2: 
       printf("registar devolucao\n");
      break;
      case 3: 
       printf("consultar bicicletas\n");
      break;
      case 0: 
       printf("sair");
      break;
    }
} while(op != 0);

    return 0;
}


