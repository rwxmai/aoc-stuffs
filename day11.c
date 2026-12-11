#include <stdio.h>
#include <stdlib.h>

typedef long long ll;

typedef struct {
    ll x, y;
    char op, cmp;
    int cond;
} Ins;

typedef struct {
    ll l, r;
} Range;

int cmp(const void *a, const void *b) {
    ll x = ((Range *)a)->l, y = ((Range *)b)->l;
    return (x > y) - (x < y);
}

void add(Range *a, size_t *n, ll l, ll r, char c, ll y, int ok) {
    if (c == '<') ok ? (r = r < y ? r : y - 1) : (l = l > y ? l : y);
    else ok ? (l = l > y ? l : y + 1) : (r = r < y ? r : y);
    if (l <= r) a[(*n)++] = (Range){l, r};
}

int main(void) {
    char s[128];
    Ins a[256];
    int n = 0, k;
    Range *v = malloc(sizeof(Range)), *w;
    size_t m = 1, z, t;
    unsigned long long ans = 0;

    while (fgets(s, sizeof s, stdin)) {
        k = sscanf(s, "acc = acc + %lld if acc %c %lld", &a[n].x, &a[n].cmp, &a[n].y);
        a[n].op = '+';
        if (!k) k = sscanf(s, "acc = %lld - acc if acc %c %lld", &a[n].x, &a[n].cmp, &a[n].y), a[n].op = '-';
        a[n++].cond = k == 3;
    }
    v[0] = (Range){2026, 2026};
    while (n--) {
        w = malloc(2 * m * sizeof(Range)), z = 0;
        for (size_t i = 0; i < m; i++) {
            ll l = a[n].op == '+' ? v[i].l - a[n].x : a[n].x - v[i].r;
            ll r = a[n].op == '+' ? v[i].r - a[n].x : a[n].x - v[i].l;
            if (a[n].cond) add(w, &z, l, r, a[n].cmp, a[n].y, 1), add(w, &z, v[i].l, v[i].r, a[n].cmp, a[n].y, 0);
            else w[z++] = (Range){l, r};
        }
        free(v), v = w, m = z;
        qsort(v, m, sizeof(Range), cmp);
        for (size_t i = t = 0; i < m; i++) {
            if (t && v[i].l <= v[t - 1].r + 1) {
                if (v[i].r > v[t - 1].r) v[t - 1].r = v[i].r;
            } else v[t++] = v[i];
        }
        m = t;
    }
    for (size_t i = 0; i < m; i++) ans += v[i].r - v[i].l + 1;
    printf("%llu\n", ans);
    free(v);
}
