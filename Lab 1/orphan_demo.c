#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(void) {

    printf("PID cha ban đầu: %d\n", getpid());


    pid_t pid = fork();

    if (pid < 0) {
        perror("fork() thất bại");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0) {

        printf("[CHILD] PID: %d\n", getpid());
        printf("[CHILD] PPID: %d\n\n", getppid());

        printf("[CHILD]  ngủ 5 giây để đợi cha kết thúc trước...\n");
        sleep(5);

        printf("[CHILD] thức dậy sau 5 giây.\n");
        printf("[CHILD] PID của tôi: %d\n", getpid());
        printf("[CHILD] PPID mới (init/systemd): %d\n", getppid());



        for (int i = 5; i > 0; i--) {
            printf("[CHILD] Đang chạy dưới quyền cha nuôi (PPID: %d)... còn %d giây\n", getppid(), i);
            sleep(1);
        }

        printf("[CHILD] Tiến trình con hoàn thành và tự thoát an toàn. (PID 1 sẽ tự dọn dẹp)\n");

        exit(0);
    }
    else {

        printf("[PARENT] PID %d. Tạo con (PID %d).\n", getpid(), pid);
        printf("[PARENT] THOÁT NGAY BÂY GIỜ để con thành Orphan\n\n");
        sleep(1); 
        printf("[PARENT] Cha kết thúc\n");
        exit(0);
    }

    return 0;
}
