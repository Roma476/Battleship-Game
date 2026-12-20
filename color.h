#ifndef COLOR_H
#define COLOR_H

#include <stdbool.h>

extern const char *RED;
extern const char *GREEN;
extern const char *YELLOW;
extern const char *BLUE;
extern const char *MAGENTA;
extern const char *CYAN;
extern const char *RESET;

void initialize_colors(bool disabled);

#endif