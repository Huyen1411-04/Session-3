#include <stdio.h>


int calculate(int a, int b, int c, int d, int e, int f, int g, int h) {
    int sum = a + b + c + d + e + f + g + h; 
    int result = sum * 2;                  
    return result;
}

int main(void) {
    int res = calculate(1, 2, 3, 4, 5, 6, 7, 8);
    printf("Result: %d\n", res);
    return 0;
}
