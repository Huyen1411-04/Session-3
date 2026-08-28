#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(void) {
    const char *config_file = "/tmp/race_config.txt";

    unlink(config_file);
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) {

        printf("[CHILD] gọi execvp() để đọc file...\n");

        char *args[] = {"cat", (char *)config_file, NULL};
        execvp(args[0], args);

        perror("[CHILD] execvp thất bại");
        exit(EXIT_FAILURE);
    }
    else {

        printf("[PARENT]bắt đầu chuẩn bị file: %s\n", config_file);

        usleep(100000); 

        FILE *fp = fopen(config_file, "w");
        if (fp != NULL) {
            fprintf(fp, "CẤU HÌNH: PORT=8080, DB=MYSQL\n");
            fclose(fp);
            printf("[PARENT] đã tạo xong file\n");
        }

        int status;
        waitpid(pid, &status, 0);


    }

    return 0;
}
