#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10000

int g[N][4], z[N], d[3][N], q[N];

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
    int a[3][2] = {{47, 30}, {29, 59}, {56, 35}};
    while (fgets(s, sizeof s, stdin)) {
        int u = atoi(strtok(s, "-,\n")), v;
        while ((p = strtok(NULL, "-,\n"))) {
            v = atoi(p);
            g[u][z[u]++] = v, g[v][z[v]++] = u;
        }
    }
    for (int i = 0; i < 3; i++) bfs(i + 1, i);
    for (int x = -100; x <= 100; x++) for (int y = -100; y <= 100; y++)
        if (abs(x - a[0][0]) + abs(y - a[0][1]) == d[0][2026] &&
            abs(x - a[1][0]) + abs(y - a[1][1]) == d[1][2026] &&
            abs(x - a[2][0]) + abs(y - a[2][1]) == d[2][2026]) {
            printf("%d,%d\n", x, y);
            return 0;
        }
}
