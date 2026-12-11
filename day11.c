#include <stdio.h>

int main(void) {
    char s[128], c;
    long long acc = 2026, x, y;
    int n;

    while (fgets(s, sizeof s, stdin)) {
        n = sscanf(s, "acc = acc + %lld if acc %c %lld", &x, &c, &y);
        if (n) {
            if (n == 1 || (c == '<' ? acc < y : acc > y)) acc += x;
        } else {
            n = sscanf(s, "acc = %lld - acc if acc %c %lld", &x, &c, &y);
            if (n == 1 || (c == '<' ? acc < y : acc > y)) acc = x - acc;
        }
    }
    printf("%lld\n", acc);
}
