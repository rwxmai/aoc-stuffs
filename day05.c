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

int main(void) {
    char b[32][32];
    int vis[10000] = {1}, q[10000] = {0}, n = 0, l = 0, r = 1;
    ull ans = 0;
    while (n < 32 && scanf("%31s", b[n]) == 1) n++;
    while (l < r) {
        int x = q[l++];
        for (int i = 0; i < n; i++) {
            ull y = go(b[i], x);
            if (y >= 10000) y = x;
            if (!vis[y]) vis[y] = 1, q[r++] = y;
        }
    }
    for (int i = 0; i < 10000; i++) if (vis[i]) ans += i;
    printf("%llu\n", ans);
}
