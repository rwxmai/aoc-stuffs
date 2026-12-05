#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long ull;

ull go(char *s, ull x) {
    char a[32], b[512] = {0};
    if (!strcmp(s, "[oct]")) {
        sprintf(a, "%llo", x);
        return strtoull(a, 0, 10);
    }
    if (!strcmp(s, "[bksp]")) return x / 10;
    if (s[1] == '*') return x * strtoull(s + 2, 0, 10);
    if (s[1] == '/') return x / strtoull(s + 2, 0, 10);
    char *q = strstr(s, "->");
    if (q) {
        int l = q - s - 1, r = strlen(q + 2) - 1, i = 0, j = 0;
        sprintf(a, "%llu", x);
        while (a[i]) {
            if (!strncmp(a + i, s + 1, l))
                memcpy(b + j, q + 2, r), i += l, j += r;
            else b[j++] = a[i++];
        }
        return strtoull(b, 0, 10);
    }
    ull v = strtoull(s + 1, 0, 10), p = 1;
    for (int i = 2; s[i]; i++) p *= 10;
    return x ? x * p + v : v;
}

int cmp(const void *x, const void *y) {
    ull a = *(ull *)x, b = *(ull *)y;
    return (a > b) - (a < b);
}

int main(void) {
    char b[32][32];
    ull a[40000] = {0}, ans = 0;
    int n = 0, m = 1;
    while (n < 32 && scanf("%31s", b[n]) == 1) n++;
    for (int i = 0; i < n; i++) {
        ull x = go(b[i], 0);
        a[m++] = x;
        for (int j = 0; j < n; j++) {
            ull y = go(b[j], x);
            a[m++] = y;
            for (int k = 0; k < n; k++) a[m++] = go(b[k], y);
        }
    }
    qsort(a, m, sizeof(ull), cmp);
    for (int i = 0; i < m; i++) if (!i || a[i] != a[i - 1]) ans += a[i];
    printf("%llu\n", ans);
}
