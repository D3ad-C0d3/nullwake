// name : nullwipe.c
// date : 2026-12-01
// std  : C 23 standard

//---------------------------------- include header files -------------------------------
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_HOSTNAME 64
#define MAX_PATHNAME 256

#ifndef TESTING
#define TESTING true
#endif

// TESTDIR is a relative path, depends on the location of calling the program.
#define TESTDIR "./test"

//--------------------------------------- function declarations ------------------------
bool is_root(void);
void gethome(char *target);

//--------------------------------------- main program ----------------------------------
int main(void) {
    // effective user permission.
    printf("The user running this process is %s.\n", is_root() ? "root" : "not root");

    // home directory.
    char target[MAX_PATHNAME] = {0};
    gethome(target);
    printf("The target directory is '%s'.\n", target);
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

void gethome(char *target) {
    // if you are testing this program 'non violently'
    if (TESTING) {
        strcpy(target, TESTDIR);
        return;
    }
    if (is_root()) {
        strncpy(target, "/", 2);
        return;
    }
    const char *home = getenv("HOME");
    // if the home directory is not set.
    if (!home) {
        // target directory is the directory from which this program is running
        strncpy(target, "./", 3);
        return;
    }
    // else, the target directory is the home directory.
    strcpy(target, home);
    return;
}
