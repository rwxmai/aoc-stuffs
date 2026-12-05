#include <stdio.h>
#include <string.h>

int main(void) {
    char s[100005], p[100005], ch;
    int n = 0;
    while (scanf(" %c", &ch) == 1) s[n++] = ch;
    for (int k = 1; k <= n; k++) {
        int ok = 1;
        memset(p, '?', k);
        for (int i = 0; i < n; i++) if (s[i] != '?') {
            int j = i % k;
            if (p[j] != '?' && p[j] != s[i]) {
                ok = 0;
                break;
            }
            p[j] = s[i];
        }
        if (ok) {
            printf("%d\n", k);
            break;
        }
    }
}
