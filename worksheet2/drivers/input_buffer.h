#ifndef INPUT_BUFFER_H
#define INPUT_BUFFER_H

#include "types.h"

#define INPUT_BUFFER_SIZE 256

void input_buffer_init(void);
void input_buffer_put(char c);
int getc(void);
int readline(char *buffer, u32int size);
void input_buffer_backspace(void);
#endif
