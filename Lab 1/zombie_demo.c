#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(void) {

    printf("PID cha: %d\n", getpid());


    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) {
        // --- TIẾN TRÌNH CON ---
        printf("[CHILD] PID = %d, PPID = %d\n", getpid(), getppid());
   
        exit(42); 
    }
    else {

        printf("[PARENT] Đã tạo con có PID = %d\n", pid);


        for (int i = 20; i > 0; i--) {
            printf("[PARENT] giữ tiến trình cha chạy_Còn %d giây (Quan sát Zombie ngay!)\n", i);
            sleep(1);
        }

        
        pid_t reaped_pid = wait(&status);

        if (reaped_pid == pid) {
            printf("[PARENT] Đã dọn dẹp thành công Zombie PID: %d!\n", reaped_pid);
            if (WIFEXITED(status)) {
                printf("[PARENT] Nhận được Exit Code của con: %d\n", WEXITSTATUS(status));
            }
        }

    }

    return 0;
}
