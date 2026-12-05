#include <stdio.h>

int main(void) {
    int c[1000] = {0}, a[3] = {-1, -1, -1}, x;
    while (scanf("%d", &x) == 1) c[x]++;
    for (x = 0; x < 1000; x++) if (c[x])
        for (int i = 0; i < 3; i++)
            if (a[i] < 0 || c[x] < c[a[i]]) {
                for (int j = 2; j > i; j--) a[j] = a[j - 1];
                a[i] = x;
                break;
            }
    printf("%d\n", a[0] * a[1] * a[2]);
}
