// Created by srpadouwu on 12/3/26.
#include "terminal.h"
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

// Em consolas antigas ou com saida redirecionada, usar texto simples.
int supports_ansi(void) {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    return GetConsoleMode(output, &mode) &&
           SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    return isatty(STDOUT_FILENO);
#endif
}

void clear_screen(void) {
    if (supports_ansi()) printf("\x1b[2J\x1b[H");
    fflush(stdout);
}

//pegar o tamanho do terminal
int get_terminal_height(void) {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        if (rows > 0) {
            return rows;
        }
    }
#else
    struct winsize terminal = {0};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &terminal) == 0
        && terminal.ws_row > 0) {
        return terminal.ws_row;
    }
#endif

    return 24;
}
