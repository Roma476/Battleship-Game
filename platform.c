#include <stdlib.h>
#include "platform.h"

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

void platform_clean() {
    #ifdef _WIN32 
        system("cls");
    #else
        system("clear");
    #endif
}

void platform_sleep(int ms) {
    #ifdef _WIN32
        Sleep(ms);
    #else
        usleep(ms * 1000);
    #endif
}