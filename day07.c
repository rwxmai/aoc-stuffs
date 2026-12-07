#include <stdio.h>
#include <string.h>

typedef long long ll;

typedef struct {
    char s[20];
    ll x, y;
    int ok;
} P;

typedef struct {
    int t, u, a, b;
    ll x, y;
} R;

P p[2000];
R r[2000];
int n, m;

int id(char *s) {
    for (int i = 0; i < n; i++) if (!strcmp(p[i].s, s)) return i;
    strcpy(p[n].s, s);
    return n++;
}

int set(int u, ll x, ll y) {
    if (p[u].ok) return 0;
    p[u].x = x, p[u].y = y, p[u].ok = 1;
    return 1;
}

int main(void) {
    char s[128], a[20], b[20], c[20];
    ll x, y;
    while (fgets(s, sizeof s, stdin)) {
        int u;
        if (sscanf(s, "%19s is at %lld,%lld", a, &x, &y) == 3) {
            u = id(a), p[u].x = x, p[u].y = y, p[u].ok = 1;
        } else if (sscanf(s, "%19s is %lld,%lld from %19s", a, &x, &y, b) == 4) {
            u = id(a), r[m++] = (R){1, u, id(b), 0, x, y};
        } else {
            sscanf(s, "%19s is between %19s and %19s", a, b, c);
            u = id(a), r[m++] = (R){2, u, id(b), id(c), 0, 0};
        }
    }
    for (int f = 1; f;) {
        f = 0;
        for (int i = 0; i < m; i++) {
            int u = r[i].u, a = r[i].a, b = r[i].b;
            if (r[i].t == 1) {
                if (p[a].ok) f |= set(u, p[a].x + r[i].x, p[a].y + r[i].y);
                if (p[u].ok) f |= set(a, p[u].x - r[i].x, p[u].y - r[i].y);
            } else {
                if (p[a].ok && p[b].ok) f |= set(u, (p[a].x + p[b].x) / 2, (p[a].y + p[b].y) / 2);
                if (p[u].ok && p[a].ok) f |= set(b, 2 * p[u].x - p[a].x, 2 * p[u].y - p[a].y);
                if (p[u].ok && p[b].ok) f |= set(a, 2 * p[u].x - p[b].x, 2 * p[u].y - p[b].y);
            }
        }
    }
    int u = id("SHOVEL");
    printf("%lld,%lld\n", p[u].x, p[u].y);
}
