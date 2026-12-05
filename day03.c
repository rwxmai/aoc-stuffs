#include <stdio.h>
#include <string.h>

int main(void) {
    char a[200][201];
    int n = 0, w;
    long long ans = 0;
    while (scanf("%200s", a[n]) == 1) n++;
    w = strlen(a[0]);
    for (int i = 0; i < n; i++) for (int j = 0; j < w; j++)
        for (int k = 1; i + k < n && j + k < w; k++)
            ans += a[i][j] == '#' && a[i + k][j] == '#' &&
                   a[i][j + k] == '#' && a[i + k][j + k] == '#';
    printf("%lld\n", ans);
}
