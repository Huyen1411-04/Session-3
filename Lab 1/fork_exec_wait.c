#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(void) {

    printf("[PARENT] Tiến trình cha bắt đầu. PID: %d, PPID: %d\n", getpid(), getppid());


    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) {

        printf("[CHILD] Đang ở trong tiến trình con!\n");
        printf("[CHILD] PID của con = %d, PPID (PID của cha) = %d\n", getpid(), getppid());
        printf("[CHILD] Chuẩn bị gọi execvp() để chạy lệnh: 'ls -l -h'\n\n");

        char *args[] = {"ls", "-l", "-h", NULL};

        execvp(args[0], args);

        perror("[CHILD] execvp() thất bại");
        exit(EXIT_FAILURE);
    } 
    else {

        printf("[PARENT] Đã tạo tiến trình con thành công với PID = %d\n", pid);
        printf("[PARENT] Đang chờ tiến trình con (PID: %d) hoàn thành bằng waitpid()...\n\n", pid);

        int status;

        pid_t terminated_pid = waitpid(pid, &status, 0);

        if (terminated_pid == -1) {
            perror("waitpid() thất bại");
            exit(EXIT_FAILURE);
        }

        printf("[PARENT] Tiến trình con (PID: %d) đã kết thúc.\n", terminated_pid);

        if (WIFEXITED(status)) {

            int exit_code = WEXITSTATUS(status);
            printf("[PARENT] Tiến trình con kết thúc BÌNH THƯỜNG với mã thoát (Exit code): %d\n", exit_code);
        } else if (WIFSIGNALED(status)) {

            int term_signal = WTERMSIG(status);
            printf("[PARENT] Tiến trình con bị BUỘC DỪNG bởi tín hiệu (Signal): %d\n", term_signal);
        } else {
            printf("[PARENT] Tiến trình con kết thúc do nguyên nhân khác.\n");
        }

    }

    return 0;
}
