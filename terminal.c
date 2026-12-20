// Created by srpadouwu on 12/3/26.
#include "terminal.h"
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

// limpar tela
void clear_screen(void) {
    printf("\x1b[2J\x1b[H");
    fflush(stdout);
}

//pegar o tamanho do terminal
int get_terminal_height(void) {
    struct winsize terminal = {0};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal) == 0
        && terminal.ws_row > 0) {
        return terminal.ws_row;
    }

    return 24;
}
