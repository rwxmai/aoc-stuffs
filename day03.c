#include <stdio.h>
#include <string.h>

int main(void) {
    char a[200][201];
    int x[40000], y[40000], n = 0, m = 0, w;
    long long ans = 0;
    while (scanf("%200s", a[n]) == 1) n++;
    w = strlen(a[0]);
    for (int i = 0; i < n; i++) for (int j = 0; j < w; j++)
        if (a[i][j] == '#') x[m] = i, y[m++] = j;
    for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) if (i != j) {
        int dx = x[j] - x[i], dy = y[j] - y[i];
        int r = x[i] - dy, c = y[i] + dx;
        int u = x[j] - dy, v = y[j] + dx;
        if (r >= 0 && r < n && c >= 0 && c < w &&
            u >= 0 && u < n && v >= 0 && v < w &&
            a[r][c] == '#' && a[u][v] == '#') ans++;
    }
    printf("%lld\n", ans / 4);
}
