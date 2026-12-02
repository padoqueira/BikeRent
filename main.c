#include <asm-generic/ioctls.h>
#include <stdbool.h>
#include <stdio.h>
#include "bike.h"
#include <stdlib.h>
#include "config.h"

//controlo do terminal.
#include <sys/ioctl.h>
#include <unistd.h>

static void clear_screen(void) {
  printf("\x1b[2J\x1b[H");
  fflush(stdout);
}

static void show_header(void) {
  printf("\x1b[36m");
  printf("====================================\n");
  printf("              BIKERENT              \n");
  printf("====================================\n");
  printf("\x1b[0m");
}

static int get_terminal_height(void){

    struct winsize terminal = {0};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal) == 0
        && terminal.ws_row > 0) {
        return terminal.ws_row;
        }
  return 24;
}

static void show_menu1(void) {
  int opm;
  show_header();
  printf("\n");
  printf("  1. BTT\n");
  printf("  2. Estrada\n");
  printf("  3. Electrica\n");
  printf("  4. Infantil\n");

  printf("\nEscolha uma opcao: ");
  scanf("%d", &opm);
  clear_screen();
}

static void show_menu2(void) {
  int opm;
  show_header();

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
  clear_screen();
}

static void show_menu3(void) {
  int currentpages;
  int totalpages;
  int totalbikes = 0;
  int bikesperpage;
  char command = '\0';

  const int reservedLines = 12;

  Bike bike = {0};

  FILE *file = fopen("Bicicletas_instalacao", "r");

  if (file == NULL) {
    perror("Error opening file.\n");
    return;
  }

  Bike *bikes = malloc(CAPACIDADE_MAX * sizeof(bike));
  if (bikes == NULL) {
    printf("Error allocating memory.\n");
    fclose(file);
    return;
  }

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
    totalpages = (totalbikes + bikesperpage - 1) / bikesperpage;
    currentpages = 1;

    do {
      clear_screen();
      show_header();

      const int terminalHeight = get_terminal_height();
      bikesperpage = terminalHeight - reservedLines;

      if (bikesperpage <= 0) {
        printf("Terminal is too short \n");
        break;
      }
      totalpages = (totalbikes + bikesperpage - 1) / bikesperpage;

      if (currentpages > totalpages) {
        currentpages = totalpages;
      }

      const int startIndex = (currentpages - 1) * bikesperpage;
      int endIndex = startIndex + bikesperpage;

      if (endIndex > totalbikes) {
        endIndex = totalbikes;
      }

      for (int i = startIndex; i < endIndex; i++) {
        printf("%d | %s | %c \n",
           bikes[i].id,
           bikes[i].type,
           bikes[i].status
            );
      }

      printf("\nPagina %d de %d \n ", currentpages, totalpages);

      printf("\n [A] anterior | [D] Seguinte | [Q] Voltar\n");
      printf("escolha uma opção: ");
      if (scanf(" %c", &command) != 1) {
        break;
      }

      if ((command == 'd'|| command == 'D') && (currentpages < totalpages)) {
        currentpages++;
      } else if ((command == 'a'|| command == 'A') && currentpages > 1) {
        currentpages--;
      }

    } while(command != 'Q' && command != 'q');
  } else {
    printf("Error to reading bike data");
  }

  fclose(file);
  free(bikes);
  clear_screen();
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
