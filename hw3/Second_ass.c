#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(void) {
    pid_t child_main = fork();
    if (child_main < 0) { perror("fork child_main"); return 1; }
    if (child_main == 0) {                 
        printf("child_main PID=%d\n", getpid());
        exit(11);
    }

    pid_t child_extra = fork();
    if (child_extra < 0) { perror("fork child_extra"); return 1; }
    if (child_extra == 0) {                
        printf("child_extra PID=%d\n", getpid());
        exit(22);
    }

    int status;
    pid_t w = waitpid(child_extra, &status, 0);
    if (w == -1) { perror("waitpid"); return 1; }
    if (WIFEXITED(status))
        printf("waitpid -> child %d exit %d\n", w, WEXITSTATUS(status));
    else
        printf("waitpid -> child %d not normal\n", w);

    w = wait(&status);
    if (w == -1) { perror("wait"); return 1; }
    if (WIFEXITED(status))
        printf("wait -> child %d exit %d\n", w, WEXITSTATUS(status));
    else
        printf("wait -> child %d not normal\n", w);

    return 0;
}
