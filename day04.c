#include <stdio.h>
#include <string.h>

int main(void) {
    char s[100005], p[100005];
    int ans = 0;
    while (scanf("%100000s", s) == 1) {
        int n = strlen(s);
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
                ans += k;
                break;
            }
        }
    }
    printf("%d\n", ans);
}
