#include <stdio.h>
#include <string.h>

#define N 20
#define INF (1LL << 60)

typedef long long ll;

char rec[128][N][N], maze[128][N][N];
int used[128], n, q[N * N], bd[N][N];
int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1}, er[4], ec[4];
ll cost[128][4][4], next[128][4][4], dist[N * N * 4];

// part 1: bfs each mundane room from all 4 doors and keep the shortest distance between every pair
void base(int room) {
    for (int s = 0; s < 4; s++) {
        memset(bd, -1, sizeof bd);
        int l = 0, r = 1;
        q[0] = er[s] * n + ec[s], bd[er[s]][ec[s]] = 0;
        while (l < r) {
            int u = q[l++], x = u / n, y = u % n;
            for (int d = 0; d < 4; d++) {
                int xx = x + dr[d], yy = y + dc[d];
                if (xx >= 0 && xx < n && yy >= 0 && yy < n && maze[room][xx][yy] == '.' && bd[xx][yy] < 0)
                    bd[xx][yy] = bd[x][y] + 1, q[r++] = xx * n + yy;
            }
        }
        for (int t = 0; t < 4; t++)
            cost[room][s][t] = bd[er[t]][ec[t]] < 0 ? INF : bd[er[t]][ec[t]];
    }
}

// the generated graph is loopless enough that recursive relaxation is simpler than keeping a dijkstra heap
void dfs(int room, int v, ll d) {
    if (d >= dist[v]) return;
    dist[v] = d;
    int cell = v / 4, side = v % 4, x = cell / n, y = cell % n;
    int type = rec[room][x][y];
    for (int t = 0; t < 4; t++) if (cost[type][side][t] < INF)
        dfs(room, cell * 4 + t, d + cost[type][side][t]);
    x += dr[side], y += dc[side];
    if (x >= 0 && x < n && y >= 0 && y < n)
        dfs(room, (x * n + y) * 4 + (side + 2) % 4, d + 1);
}

void search(int room, int side) {
    for (int i = 0; i < n * n * 4; i++) dist[i] = INF;
    if (side < 4) dfs(room, (er[side] * n + ec[side]) * 4 + side, 0);
    else for (int r = 0; r < n; r++) dfs(room, (r * n) * 4 + 3, 0);
}

void collapse(int room) {
    for (int s = 0; s < 4; s++) {
        search(room, s);
        for (int t = 0; t < 4; t++)
            next[room][s][t] = dist[(er[t] * n + ec[t]) * 4 + t];
    }
}

ll solve(void) {
    search('T', 4);
    ll ans = INF;
    for (int r = 0; r < n; r++) {
        ll x = dist[(r * n + n - 1) * 4 + 1];
        if (x < ans) ans = x;
    }
    return ans;
}

int main(void) {
    char room;
    while (scanf(" Room \"%c\":", &room) == 1) {
        used[(int)room] = 1, scanf("%s", rec[(int)room][0]);
        if (!n) n = strlen(rec[(int)room][0]);
        for (int r = 1; r < n; r++) scanf("%s", rec[(int)room][r]);
        for (int r = 0; r < n; r++) scanf("%s", maze[(int)room][r]);
    }
    int m = n / 2;
    er[0] = 0, er[1] = m, er[2] = n - 1, er[3] = m;
    ec[0] = m, ec[1] = n - 1, ec[2] = m, ec[3] = 0;
    for (int room = 0; room < 128; room++) if (used[room]) base(room);

    // collapse 8 inner layers into the same 4 by 4 tables first, then run the graph one last time on T from every left door to every right door
    for (int layer = 0; layer < 8; layer++) {
        for (int room = 0; room < 128; room++) if (used[room]) collapse(room);
        memcpy(cost, next, sizeof cost);
    }
    printf("%lld\n", solve());
}
