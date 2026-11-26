#include <stdbool.h>
#include <stdio.h>
#include "bike.h"
#include <stdlib.h>
#include "config.h"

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
  int opm;
  showHeader();
  printf("\n");
  printf("  1. BTT\n");
  printf("  2. Estrada\n");
  printf("  3. Electrica\n");
  printf("  4. Infantil\n");

  printf("\nEscolha uma opcao: ");
  scanf("%d", &opm);
  clearScreen();
}

void showMenu2(void) {
  int opm;
  showHeader();

  int bikeRented = 0;
  
  bool hasbikeRented = bikeRented > 0;

  if (hasbikeRented) {
    printf("\n");
    printf("  1. nenhuma bike alugada\n");

    printf("\nEscolha uma opcao: ");
    scanf("%d", &opm);
  } else {
    printf("Nenhuma bicicleta alugada.\n");
    printf("\nPressione Enter para voltar...");
    fflush(stdout);

    int character = 0;

    // Clear the remaining input
    while ((character = getchar()) != '\n' && character != EOF);

    // Wait for new input
    if (character == EOF || getchar() == EOF) {
      return;
    }
  }
  clearScreen();
}

void showMenu3(void) {
  int opm;
  int currentpages;
  int totalpages;
  int totalbikes = 0;
  int bikesperpage;
  int command;



  Bike bike = {0};

  FILE *file = fopen("Bicicletas_instalacao", "r");

  if (file == NULL) {
    printf("Error opening file.\n");
    return;
  }

  Bike *bikes = malloc(CAPACIDADE_MAX * sizeof(bike));
  if (bikes == NULL) {
    printf("Error allocating memory.\n");
    fclose(file);
    return;
  }

  showHeader();

  int result = fscanf(file, "%d %15s %c",
      &bike.id,
      bike.type,
      &bike.status  
  );

  if(result == 3 && totalbikes < CAPACIDADE_MAX){
    while(result == 3 && totalbikes < CAPACIDADE_MAX){
      bikes[totalbikes] = bike;
      totalbikes++;

      if (totalbikes < CAPACIDADE_MAX) {
        result = fscanf(file, "%d %15s %c", &bike.id, bike.type, &bike.status);
      }
    }

    for (int i = 0; i < totalbikes; i++) {
      printf("%d | %s | %c \n",
         bikes[i].id,
         bikes[i].type,
         bikes[i].status
          );
    }
  } else {
    printf("Error to reading bike data");
  }

  fclose(file);
  free(bikes);

  printf("\n");
  
  printf("\nEscolha uma opcao: ");
  scanf("%d", &opm);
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

    switch (op) {
    case 1:
      clearScreen();
      printf("registar aluguer\n");
      showMenu1();
      break;
    case 2:
      clearScreen();
      printf("registar devolucao\n");
      showMenu2();
      break;
    case 3:
      clearScreen();
      printf("consultar bicicletas\n");
      showMenu3();
      break;
    case 0:
      printf("sair");
      break;
    }
  } while (op != 0);

  return 0;
}
