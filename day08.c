#include <stdio.h>
#include <string.h>

typedef long long ll;

char get(char *s, ll p) {
    ll n = strlen(s);
    while (p > n) {
        ll l = 1, r = 1;
        while (n + r * (r + 1) / 2 < p) r *= 2;
        while (l < r) {
            ll m = (l + r) / 2;
            if (n + m * (m + 1) / 2 >= p) r = m;
            else l = m + 1;
        }
        p = 2 * l - (p - n - l * (l - 1) / 2);
    }
    return s[p - 1];
}

int main(void) {
    char *s = "snfmqphd";
    ll p = 100000000001679;
    for (int i = 0; i < 16; i++) putchar(get(s, p + i));
    putchar('\n');
}
