#include <stdio.h>

extern int test_link(int x);

int main() {
    int result = test_link(5);
    printf("15 = %d\n", result);
    return 0;
}