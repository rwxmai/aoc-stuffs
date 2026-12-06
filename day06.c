#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10000

int g[N][4], z[N], d[4][N], q[N], mx;

void bfs(int s, int k) {
    int l = 0, r = 1;
    memset(d[k], -1, sizeof d[k]);
    d[k][s] = 0, q[0] = s;
    while (l < r) {
        int u = q[l++];
        for (int i = 0; i < z[u]; i++) {
            int v = g[u][i];
            if (d[k][v] < 0) d[k][v] = d[k][u] + 1, q[r++] = v;
        }
    }
}

int main(void) {
    char s[128], *p;
    int c[4], n = 0;
    while (fgets(s, sizeof s, stdin)) {
        int u = atoi(strtok(s, "-,\n")), v;
        while ((p = strtok(NULL, "-,\n"))) {
            v = atoi(p);
            g[u][z[u]++] = v, g[v][z[v]++] = u;
            if (v > mx) mx = v;
        }
        if (u > mx) mx = u;
    }
    for (int i = 0; i <= mx; i++) if (z[i] == 2) c[n++] = i;
    for (int i = 0; i < 4; i++) bfs(c[i], i);
    for (int i = 0; i <= mx; i++)
        if (z[i] && d[0][i] == d[1][i] && d[0][i] == d[2][i] && d[0][i] == d[3][i]) {
            printf("%d\n", i);
            break;
        }
}
