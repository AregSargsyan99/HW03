#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int use_wait = (argc > 1 && strcmp(argv[1], "wait") == 0);

    pid_t child_pid = fork();
    if (child_pid == -1) { perror("fork"); return 1; }

    if (child_pid == 0) {
        _exit(0);                    
    } else {
        if (!use_wait) {             
            printf("parent=%d child=%d (no wait; zombie ~30s)\n", getpid(), child_pid);
            fflush(stdout);
            sleep(30);              
        } else {                    
            int status = 0;
            if (wait(&status) == -1) { perror("wait"); return 1; }
            if (WIFEXITED(status))
                printf("reaped child %d with exit %d\n", child_pid, WEXITSTATUS(status));
            else
                printf("reaped child %d (abnormal termination)\n", child_pid);
        }
    }
    return 0;
}

// Our wait() just reads the child's exit status and removes its zombie entry