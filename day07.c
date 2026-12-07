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
double A[1000][1002];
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
    // some ids appear in more than one instruction, so keep every equation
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
    // first resolve everything we can from the known coordinates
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
    // X is still stuck in a cycle, only keep its part of the graph
    int qq[2000], vv[2000] = {0}, mp[2000], l = 0, h = 1, z = id("X");
    qq[0] = z, vv[z] = 1;
    while (l < h) {
        int v = qq[l++];
        for (int i = 0; i < m; i++) if (r[i].u == v || r[i].a == v || (r[i].t == 2 && r[i].b == v)) {
            int w[3] = {r[i].u, r[i].a, r[i].b};
            for (int j = 0; j < 2 + (r[i].t == 2); j++) if (!vv[w[j]]) vv[w[j]] = 1, qq[h++] = w[j];
        }
    }
    memset(mp, -1, sizeof mp);
    int w = 0, e = 0;
    for (int i = 0; i < n; i++) if (vv[i]) mp[i] = w++;
    // turn each instruction into an equation, x and y use the same coefficients
    for (int i = 0; i < n; i++) if (vv[i] && p[i].ok) {
        A[e][mp[i]] = 1;
        A[e][w] = p[i].x, A[e++][w + 1] = p[i].y;
    }
    for (int i = 0; i < m; i++) if (vv[r[i].u]) {
        A[e][mp[r[i].u]] = r[i].t == 1 ? 1 : 2;
        A[e][mp[r[i].a]] = -1;
        if (r[i].t == 1) A[e][w] = r[i].x, A[e][w + 1] = r[i].y;
        else A[e][mp[r[i].b]] = -1;
        e++;
    }
    // row reduce, set the unrelated free variables to 0, then back substitute
    int row = 0, at[1000];
    memset(at, -1, sizeof at);
    for (int col = 0; col < w && row < e; col++) {
        int k = row;
        for (int i = row; i < e; i++) if ((A[i][col] < 0 ? -A[i][col] : A[i][col]) > (A[k][col] < 0 ? -A[k][col] : A[k][col])) k = i;
        if ((A[k][col] < 0 ? -A[k][col] : A[k][col]) < 1e-9) continue;
        for (int j = col; j < w + 2; j++) {
            double t = A[row][j];
            A[row][j] = A[k][j], A[k][j] = t;
        }
        at[col] = row;
        for (int i = row + 1; i < e; i++) {
            double f = A[i][col] / A[row][col];
            for (int j = col; j < w + 2; j++) A[i][j] -= f * A[row][j];
        }
        row++;
    }
    double ans[2][1000] = {0};
    for (int col = w - 1; col >= 0; col--) if (at[col] >= 0)
        for (int k = 0; k < 2; k++) {
            double v = A[at[col]][w + k];
            for (int j = col + 1; j < w; j++) v -= A[at[col]][j] * ans[k][j];
            ans[k][col] = v / A[at[col]][col];
        }
    printf("%.0f,%.0f\n", ans[0][mp[z]], ans[1][mp[z]]);
}
