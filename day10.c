#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long long ull;

char a[200][201];
int d[200][200], q[40000];

int solve(int h) {
    int rx[20], ry[20], sx[20], sy[20], w = strlen(a[0]), n = 0, m = 0;
    int cost[20][20], dp[1 << 12];
    int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) {
        if (a[i][j] == '@') rx[n] = i, ry[n++] = j;
        if (a[i][j] == 'S') sx[m] = i, sy[m++] = j;
    }
    for (int k = 0; k < n; k++) {
        memset(d, -1, sizeof d);
        int l = 0, r = 1;
        q[0] = rx[k] * w + ry[k], d[rx[k]][ry[k]] = 0;
        while (l < r) {
            int cur = q[l++], x = cur / w, y = cur % w;
            for (int z = 0; z < 4; z++) {
                int u = x + dr[z], v = y + dc[z];
                if (u >= 0 && u < h && v >= 0 && v < w && a[u][v] != '#' && d[u][v] < 0)
                    d[u][v] = d[x][y] + 1, q[r++] = u * w + v;
            }
        }
        for (int j = 0; j < n; j++) cost[k][j] = d[sx[j]][sy[j]];
    }
    for (int s = 0; s < 1 << n; s++) dp[s] = INT_MAX / 2;
    dp[0] = 0;
    for (int s = 0; s < 1 << n; s++) {
        int k = 0;
        for (int x = s; x; x >>= 1) k += x & 1;
        if (k == n) continue;
        for (int j = 0; j < n; j++) if (!(s >> j & 1) && cost[k][j] >= 0) {
            int t = s | 1 << j, v = dp[s] + cost[k][j];
            if (v < dp[t]) dp[t] = v;
        }
    }
    return dp[(1 << n) - 1];
}

int main(void) {
    char s[256];
    int h = 0;
    ull ans = 1;
    while (fgets(s, sizeof s, stdin)) {
        s[strcspn(s, "\r\n")] = 0;
        if (*s) strcpy(a[h++], s);
        else if (h) ans *= solve(h), h = 0;
    }
    if (h) ans *= solve(h);
    printf("%llu\n", ans);
}
