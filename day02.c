#include <stdio.h>
#include <string.h>

int main(void) {
    char *s = "roygbv", ch;
    int c[6] = {0}, n = 0, p = 0, ans = 0;
    while (scanf(" %c", &ch) == 1) c[strchr(s, ch) - s]++, n++;
    while (n--) for (int d = 6; d; d--) {
        int q = (p + d) % 6;
        if (c[q]) {
            c[q]--, p = q, ans += d;
            break;
        }
    }
    printf("%d\n", ans);
}
