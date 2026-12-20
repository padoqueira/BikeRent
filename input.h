//
// Created by srpadouwu on 12/3/26.
//

#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stddef.h>

bool read_int(int *value);
bool read_char(char *value);
bool read_string(char *buffer, size_t size);
void wait_for_enter(void);

#endif