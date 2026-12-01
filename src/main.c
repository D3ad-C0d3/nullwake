// name : nullwipe.c
// date : 2026-12-01
// std  : C 23 standard

//---------------------------------- include header files -------------------------------
#define _DEFAULT_SOURCE
#include <dirent.h>
#include <errno.h>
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
// you can specify the directory to test during compilation using -DTESTDIR='"path/goes/here"'
#ifndef TESTDIR
#define TESTDIR "../test"
#endif

//--------------------------------------- function declarations ------------------------
bool is_root(void);
void gethome(char *target);
bool logic(void);
bool walk(const char *path);
bool wipe(const char *path);
//--------------------------------------- main program ----------------------------------
int main(void) {
    // setup the main stack frame.
    char target[MAX_PATHNAME] = {0};
    if (!logic()) {
        printf("Logic not yet triggered...\n");
    } else {
        // effective user permission.
        printf("The user running this process is %s.\n", is_root() ? "root" : "not root");

        // home directory.
        gethome(target);
        printf("The target directory is '%s'.\n", target);
        walk(target);
    }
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

bool logic(void) {
    // do some validation, check some thing;
    return true;
}

bool walk(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir failed");
        return false;
    }

    struct dirent *entry = {0};
    static size_t count = 0;
    static size_t unwipe_count = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        char child[MAX_PATHNAME] = {0};
        if (!is_root()) {
            snprintf(child, MAX_PATHNAME, "%s/%s", path, entry->d_name);
        } else {
            snprintf(child, MAX_PATHNAME, "/%s", entry->d_name);
        }
        count++;
        printf("%zu. %s\n", count, child);

        struct stat st = {0};
        // lstat does not follow symlinks and is declared in _DEFAULT_SOURCE
        if (lstat(child, &st) == -1) {
            perror("lstat failed");
        } else {
            // if the child is a directory type, walk the child.
            if (S_ISDIR(st.st_mode)) {
                printf("[%s]--------------------------------------------------------------------\n", child);
                if (!walk(child)) {
                    fprintf(stderr, "[error] : unable to walk child => %s\n", child);
                }
            } else {
                if (!wipe(child)) {
                    unwipe_count++;
                }
            }
        }
    }
    closedir(dir);
    printf("Unwiped Files : %zu\n", unwipe_count);
    return true;
}

bool wipe(const char *path) {
    struct stat st = {0};
    if (lstat(path, &st) == -1) {
        if (errno == EACCES) {
            fprintf(stderr, "[error] : unable to wipe %s => permission denied\n", path);
            return false;
        }
        return false;
    }
    int fd = open(path, O_WRONLY | O_TRUNC | O_CREAT, 0666);
    if (fd == -1) {
        if (errno == EACCES) {
            fprintf(stderr, "[error] : unable to write wipe %s => permission denied\n", path);
            return false;
        }
    }
    write(fd, NULL, 0);
    close(fd);
    return true;
}
