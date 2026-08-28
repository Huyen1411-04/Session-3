#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) {

        printf("[CHILD]  PID: %d | PPID: %d | PGID: %d | SID: %d\n",
               getpid(), getppid(), getpgrp(), getsid(0));
        
        printf("[CHILD]  ngủ 15 giây, gõ lệnh ps quan sát...\n\n");
        sleep(15);
        exit(0);
    }
    else {

        printf("[PARENT] PID: %d | PPID: %d | PGID: %d | SID: %d\n",
               getpid(), getppid(), getpgrp(), getsid(0));
        
        printf("[PARENT] chờ Con (15s)...\n");
        wait(NULL);
    }

    return 0;
}
