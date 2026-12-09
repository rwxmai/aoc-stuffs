#include <stdio.h>
#include <string.h>

int p[40000], z[40000];

int root(int x) {
    return p[x] == x ? x : (p[x] = root(p[x]));
}

void join(int a, int b) {
    a = root(a), b = root(b);
    if (a != b) p[b] = a, z[a] += z[b];
}

int main(void) {
    char a[200][201], *s = "|-F7LJ";
    int d[200][200], f[200][200], m[] = {5, 10, 6, 12, 3, 9};
    int w[] = {2, 3, 5, 7, 11, 13};
    int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
    int bit[] = {1, 2, 4, 8}, n = 0, c, total = 0;
    long long ans = 0;
    while (scanf("%200s", a[n]) == 1) n++;
    c = strlen(a[0]);
    for (int i = 0; i < n; i++) for (int j = 0; j < c; j++) {
        char *p = strchr(s, a[i][j]);
        d[i][j] = a[i][j] == '.' ? 63 : p ? 1 << (p - s) : 0;
        total += !!d[i][j];
    }
    // remove shapes that cannot agree with a neighbour or would close a smaller loop
    for (int change = 1; change;) {
        change = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < c; j++)
            for (int x = 0; x < 6; x++) if (d[i][j] >> x & 1) {
                int ok = 1;
                for (int k = 0; k < 4 && ok; k++) {
                    int r = i + dr[k], q = j + dc[k], same = 0;
                    if (r < 0 || r >= n || q < 0 || q >= c || !d[r][q])
                        same = !(m[x] & bit[k]);
                    else for (int y = 0; y < 6; y++) if (d[r][q] >> y & 1)
                        same |= !!(m[x] & bit[k]) == !!(m[y] & bit[k ^ 2]);
                    ok &= same;
                }
                if (!ok) d[i][j] ^= 1 << x, change = 1;
            }
        for (int i = 0; i < n * c; i++) p[i] = i, z[i] = 1;
        for (int i = 0; i < n; i++) for (int j = 0; j < c; j++) if (d[i][j]) {
            int all = 15;
            for (int x = 0; x < 6; x++) if (d[i][j] >> x & 1) all &= m[x];
            f[i][j] = all;
            if (all & 2) join(i * c + j, i * c + j + 1);
            if (all & 4) join(i * c + j, (i + 1) * c + j);
        }
        for (int i = 0; i < n; i++) for (int j = 0; j < c; j++) if (d[i][j])
            for (int k = 1; k <= 2; k++) {
                int r = i + dr[k], q = j + dc[k];
                if (r < n && q < c && d[r][q] && !(f[i][j] & bit[k]) && !(f[r][q] & bit[k ^ 2]) &&
                    root(i * c + j) == root(r * c + q) && z[root(i * c + j)] < total)
                    for (int x = 0; x < 6; x++) if ((d[i][j] >> x & 1) && (m[x] & bit[k]))
                        d[i][j] ^= 1 << x, change = 1;
            }
    }
    for (int i = 0; i < n; i++) for (int j = 0; j < c; j++)
        for (int k = 0; k < 6; k++) if (d[i][j] == 1 << k)
            ans += (long long)w[k] * (1 + i + 1000 * j);
    printf("%lld\n", ans);
}
