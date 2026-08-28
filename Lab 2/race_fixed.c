#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>



int main(void) {
    const char *config_file = "/tmp/race_config.txt";

    unlink(config_file);

    int sync_pipe[2];
    if (pipe(sync_pipe) < 0) {
        perror("pipe() thất bại");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) {

        close(sync_pipe[1]);

        char dummy;
        if (read(sync_pipe[0], &dummy, 1) < 0) {
            perror("[CHILD] read pipe thất bại");
            exit(EXIT_FAILURE);
        }


        close(sync_pipe[0]);


        char *args[] = {"cat", (char *)config_file, NULL};
        execvp(args[0], args);

        perror("[CHILD] execvp thất bại");
        exit(EXIT_FAILURE);
    }
    else {

        close(sync_pipe[0]);

        printf("[PARENT]  bắt đầu chuẩn bị file : %s\n", config_file);

        usleep(100000); 

        FILE *fp = fopen(config_file, "w");
        if (fp != NULL) {
            fprintf(fp, "CẤU HÌNH: PORT=8080, DB=MYSQL\n");
            fclose(fp);

        }

        if (write(sync_pipe[1], "K", 1) < 0) {
            perror("[PARENT] write pipe thất bại");
        }
        close(sync_pipe[1]); 

        int status;
        waitpid(pid, &status, 0);
    }

    return 0;
}
