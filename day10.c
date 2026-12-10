#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint64_t ull;

typedef struct {
    ull *a;
    int *g;
    size_t n, cap;
} Set;

typedef struct {
    ull s;
    int g, f;
} Node;

char a[200][201];
int id[200][200], q[40000], mv[12][5000][4], hd[12][5000], bits[12], off[12], goal[12];
int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};

ull hash(ull x) {
    x += 0x9e3779b97f4a7c15;
    x = (x ^ x >> 30) * 0xbf58476d1ce4e5b9;
    x = (x ^ x >> 27) * 0x94d049bb133111eb;
    return x ^ x >> 31;
}

void grow(Set *s) {
    ull *old = s->a;
    int *og = s->g;
    size_t n = s->cap;
    s->cap *= 2, s->a = calloc(s->cap, sizeof(ull)), s->g = calloc(s->cap, sizeof(int));
    for (size_t i = 0; i < n; i++) if (old[i]) {
        size_t j = hash(old[i]) & (s->cap - 1);
        while (s->a[j]) j = (j + 1) & (s->cap - 1);
        s->a[j] = old[i], s->g[j] = og[i];
    }
    free(old), free(og);
}

int put(Set *s, ull x, int g) {
    if ((s->n + 1) * 2 > s->cap) grow(s);
    x++;
    size_t i = hash(x) & (s->cap - 1);
    while (s->a[i] && s->a[i] != x) i = (i + 1) & (s->cap - 1);
    if (s->a[i]) {
        if (s->g[i] <= g) return 0;
        s->g[i] = g;
        return 1;
    }
    s->a[i] = x, s->g[i] = g, s->n++;
    return 1;
}

int best(Set *s, ull x) {
    x++;
    size_t i = hash(x) & (s->cap - 1);
    while (s->a[i] != x) i = (i + 1) & (s->cap - 1);
    return s->g[i];
}

void push(Node **h, size_t *n, size_t *cap, Node x) {
    if (*n == *cap) *cap *= 2, *h = realloc(*h, *cap * sizeof(Node));
    size_t i = (*n)++;
    while (i && (*h)[(i - 1) / 2].f > x.f) (*h)[i] = (*h)[(i - 1) / 2], i = (i - 1) / 2;
    (*h)[i] = x;
}

Node pop(Node *h, size_t *n) {
    Node ans = h[0], x = h[--*n];
    size_t i = 0;
    while (i * 2 + 1 < *n) {
        size_t j = i * 2 + 1;
        if (j + 1 < *n && h[j + 1].f < h[j].f) j++;
        if (h[j].f >= x.f) break;
        h[i] = h[j], i = j;
    }
    if (*n) h[i] = x;
    return ans;
}

int lower(ull s, int n) {
    int ans = 0;
    for (int k = 0; k < n; k++) {
        int x = s >> off[k] & ((1 << bits[k]) - 1);
        if (hd[k][x] > ans) ans = hd[k][x];
    }
    return ans;
}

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
    int n = build(h, &target);
    Set seen = {calloc(1024, sizeof(ull)), calloc(1024, sizeof(int)), 0, 1024};
    size_t hn = 0, cap = 1024;
    Node *heap = malloc(cap * sizeof(Node));
    put(&seen, 0, 0), push(&heap, &hn, &cap, (Node){0, 0, lower(0, n)});
    while (hn) {
        Node cur = pop(heap, &hn);
        if (cur.g != best(&seen, cur.s)) continue;
        if (cur.s == target) {
            free(heap), free(seen.a), free(seen.g);
            return cur.g;
        }
        for (int z = 0; z < 4; z++) {
            ull next = 0;
            for (int k = 0; k < n; k++) {
                int mask = (1 << bits[k]) - 1;
                int x = cur.s >> off[k] & mask;
                next |= (ull)mv[k][x][z] << off[k];
            }
            if (put(&seen, next, cur.g + 1))
                push(&heap, &hn, &cap, (Node){next, cur.g + 1, cur.g + 1 + lower(next, n)});
        }
    }
    return -1;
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
