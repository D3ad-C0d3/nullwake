// name : nullwipe.c
// date : 2026-12-01
// std  : C 23 standard

//---------------------------------- include header files -------------------------------
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_HOSTNAME 64
#define MAX_PATHNAME 256

//--------------------------------------- function declarations ------------------------
bool is_root(void);

//--------------------------------------- main program ----------------------------------
int main(void) {
    printf("The user running this process is %s.\n", is_root() ? "root" : "not root");
    return EXIT_SUCCESS;
}

//---------------------------------------- function definitions -------------------------

bool is_root(void) {
    int euid = 0;
    if ((euid = geteuid()) == -1) {
        perror("euid failed");
        // euid cannot be read, or permission denied, fallback
        euid = 1000;
    }
    if (euid == 0) {
        return true;
    }
    // else
    return false;
}
