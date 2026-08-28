#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>



int global_initialized_var = 100;
static int static_initialized_var = 200;

int global_uninitialized_var;
static int static_uninitialized_var;

void dummy_function(void) {
    return;
}

int main(void) {

    char *heap_var1 = (char *)malloc(64);
    char *heap_var2 = (char *)malloc(64);

    int local_var1 = 10;
    int local_var2 = 20;

    printf("   VIRTUAL MEMORY LAYOUT - PID: %d\n", getpid());


    printf("    Địa chỉ biến local_var1      : %p\n", (void *)&local_var1);
    printf("    Địa chỉ biến local_var2      : %p \n\n", (void *)&local_var2);

    printf("    Địa chỉ vùng nhớ heap_var1   : %p\n", (void *)heap_var1);
    printf("    Địa chỉ vùng nhớ heap_var2   : %p \n\n", (void *)heap_var2);

    printf("    Địa chỉ global_uninitialized : %p\n", (void *)&global_uninitialized_var);
    printf("    Địa chỉ static_uninitialized : %p\n\n", (void *)&static_uninitialized_var);

    printf("    Địa chỉ global_initialized   : %p\n", (void *)&global_initialized_var);
    printf("    Địa chỉ static_initialized   : %p\n\n", (void *)&static_initialized_var);

    printf("    Địa chỉ hàm dummy_function   : %p\n", (void *)dummy_function);
    printf("    Địa chỉ hàm main             : %p\n", (void *)main);

    printf("    TEXT (%p) < DATA (%p) < BSS (%p) < HEAP (%p) < STACK (%p)\n",
           (void *)main, (void *)&global_initialized_var, (void *)&global_uninitialized_var,
           (void *)heap_var1, (void *)&local_var1);


    free(heap_var1);
    free(heap_var2);    

    return 0;
}
