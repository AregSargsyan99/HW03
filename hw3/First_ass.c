#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main(void) {
    pid_t child = fork();

    if (child < 0) {
        perror("fork");
        return 1;
    } else if (child == 0) {
        printf("Child PID: %d\n", getpid());
        exit(0);
    } else {
        printf("Parent PID: %d\n", getpid()); 
    }
    return 0;
}
