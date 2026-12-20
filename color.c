#include <stdlib.h>
#include "color.h"

const char *RED = "\x1b[31m";
const char *GREEN = "\x1b[32m";
const char *YELLOW = "\x1b[33m";
const char *BLUE = "\x1b[34m";
const char *MAGENTA = "\x1b[35m";
const char *CYAN = "\x1b[36m";
const char *RESET = "\x1b[0m";

void initialize_colors(bool disabled) {
    const char *no_color = getenv("NO_COLOR");

    if (disabled || (no_color != NULL && no_color[0] != '\0')) {
        RED = "";
        GREEN = "";
        YELLOW = "";
        BLUE = "";
        MAGENTA = "";
        CYAN = "";
        RESET = "";
    }
}