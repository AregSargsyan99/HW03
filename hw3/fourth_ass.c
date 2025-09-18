#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    
    pid_t first_child_pid  = fork();
    if (first_child_pid < 0) { perror("fork first"); return 1; }
    if (first_child_pid == 0) { exit(10); }           

    pid_t second_child_pid = fork();
    if (second_child_pid < 0) { perror("fork second"); return 1; }
    if (second_child_pid == 0) { exit(100); }           
    
    int child_status;

    if (waitpid(first_child_pid, &child_status, 0) == -1) { perror("waitpid first"); return 1; }
    if (WIFEXITED(child_status))
        printf("first child exit with status %d\n", WEXITSTATUS(child_status));  
    else
        printf("first child exit with error\n");                                        

    if (waitpid(second_child_pid, &child_status, 0) == -1) { perror("waitpid second"); return 1; }
    if (WIFEXITED(child_status))
        printf("second child exite with status %d\n", WEXITSTATUS(child_status));  
    else
        printf("second child exit with error\n");                                      

    return 0;
}
