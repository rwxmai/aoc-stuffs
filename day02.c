#include <stdio.h>
#include <string.h>

int main(void) {
    char *s = "roygbv", c;
    int p = 0, ans = 0;
    while (scanf(" %c", &c) == 1) {
        int q = strchr(s, c) - s;
        ans += (q - p + 5) % 6 + 1;
        p = q;
    }
    printf("%d\n", ans);
}
