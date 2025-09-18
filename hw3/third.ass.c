#include <stdio.h>
#include <stdlib.h>

static void on_shutdown_A(void) { printf("clean A\n"); }
static void on_shutdown_B(void) { printf("clean B\n"); }

int main(int argc, char **argv) {
    atexit(on_shutdown_A);
    atexit(on_shutdown_B);  

    if (argc > 1 && argv[1][0] == 'x') {
        printf("exiting via exit()\n");
        exit(0);
    }

    printf("returning out of main\n");
    return 0;
}

//For example, a program that writes to a log can register an atexit() handler to fflush and close the log file—so even if the program returns from different places, the log is safely flushed and the file is closed.