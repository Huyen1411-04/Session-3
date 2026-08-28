#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>



void create_daemon(void) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    }

    if (pid > 0) {
        printf("[DAEMON CREATOR] Tiến trình cha thoát (PID: %d). Daemon con tiếp tục chạy ngầm với PID: %d\n", getpid(), pid);

        printf("[DAEMON CREATOR] Dừng daemon bằng lệnh: kill %d\n", pid);
        exit(EXIT_SUCCESS);
    }
    if (setsid() < 0) {
        exit(EXIT_FAILURE);
    }

    if (chdir("/") < 0) {
        exit(EXIT_FAILURE);
    }

    umask(0);

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    int dev_null = open("/dev/null", O_RDWR);
    if (dev_null != -1) {
        dup2(dev_null, STDIN_FILENO);
        dup2(dev_null, STDOUT_FILENO);
        dup2(dev_null, STDERR_FILENO);
        if (dev_null > 2) {
            close(dev_null);
        }
    }
}

int main(void) {

    create_daemon();

    const char *log_file = "/tmp/my_daemon.log";

    for (int i = 0; i < 5; i++) {
        FILE *fp = fopen(log_file, "a");
        if (fp != NULL) {
            time_t now = time(NULL);
            char *time_str = ctime(&now);
            time_str[strlen(time_str) - 1] = '\0'; 

            fprintf(fp, "[%s] Daemon (PID: %d, PPID: %d) đang hoạt động bình thường...\n", 
                    time_str, getpid(), getppid());
            fclose(fp);
        }
        sleep(3);
    }

    FILE *fp = fopen(log_file, "a");
    if (fp != NULL) {
        fprintf(fp, "[Daemon PID: %d] Hoàn thành phiên demo và tự kết thúc.\n\n", getpid());
        fclose(fp);
    }

    return 0;
}
