#include <stdio.h>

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
       printf("registar aluguer\n");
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
