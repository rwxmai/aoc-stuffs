#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint64_t ull;

char a[200][201];
int id[200][200], q[40000], mv[12][5000][4], hd[12][5000], bits[12], off[12], goal[12];
int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};

int build(int h, ull *target) {
    int rx[12], ry[12], n = 0, w = strlen(a[0]), shift = 0;
    *target = 0;
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++)
        if (a[i][j] == '@') rx[n] = i, ry[n++] = j;
    for (int k = 0; k < n; k++) {
        memset(id, -1, sizeof id);
        int l = 0, r = 1;
        q[0] = rx[k] * w + ry[k], id[rx[k]][ry[k]] = 0;
        while (l < r) {
            int cur = q[l++], x = cur / w, y = cur % w;
            for (int z = 0; z < 4; z++) {
                int u = x + dr[z], v = y + dc[z];
                if (u >= 0 && u < h && v >= 0 && v < w && a[u][v] != '#' && id[u][v] < 0)
                    id[u][v] = r, q[r++] = u * w + v;
            }
        }
        for (int i = 0; i < r; i++) {
            int x = q[i] / w, y = q[i] % w;
            if (a[x][y] == 'S') goal[k] = i;
            for (int z = 0; z < 4; z++) {
                int u = x + dr[z], v = y + dc[z];
                mv[k][i][z] = u >= 0 && u < h && v >= 0 && v < w && id[u][v] >= 0 ? id[u][v] : i;
            }
        }
        for (int i = 0; i < r; i++) hd[k][i] = -1;
        l = 0, q[0] = goal[k], hd[k][goal[k]] = 0, r = 1;
        while (l < r) {
            int u = q[l++];
            for (int z = 0; z < 4; z++) {
                int v = mv[k][u][z];
                if (hd[k][v] < 0) hd[k][v] = hd[k][u] + 1, q[r++] = v;
            }
        }
        bits[k] = 0;
        while ((1 << bits[k]) < r) bits[k]++;
        off[k] = shift, *target |= (ull)goal[k] << shift, shift += bits[k];
    }
    return n;
}

int solve(int h) {
    ull target;
    int n = build(h, &target), ans = 0;
    for (int k = 0; k < n; k++) ans += hd[k][0];
    return ans;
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
    printf("%llu\n", (unsigned long long)ans);
}
