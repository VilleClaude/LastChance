#include <bits/stdc++.h>
#define TIME  (1.0 * clock() / CLOCKS_PER_SEC)
#define For(i,a,b) for(int i = a; i <= b; i++)
#define Ford(i,a,b) for(int i = a; i >= b; i--)
#define ll long long

using namespace std;
const int N = 1e6 + 7;

int n, k, sz[N], cnt[N];
int st[N + 2], nst[N + 2], adj[2 * N], buf[2 * N], eu[N], ev[N], id[N], ord_[N];
int cur_up = 0, uq = 0, udq[N], update[N];
bool removed[N];
ll ans = 0;

int calcSize(int u, int p) {
    sz[u] = 1;
    for (int e = st[u]; e < st[u + 1]; e++) {
        int v = adj[e];
        if (v != p && !removed[v]) sz[u] += calcSize(v, u);
    }
    return sz[u];
}

int findCentroid(int u, int p, int tot) {
    for (int e = st[u]; e < st[u + 1]; e++) {
        int v = adj[e];
        if (v != p && !removed[v] && 2 * sz[v] > tot) return findCentroid(v, u, tot);
    }
    return u;
}

void dfs2(int u, int pre, int len) {
    ans += cnt[k - len];
    udq[++uq] = len;
    if (len == k) return;             
    for (int e = st[u]; e < st[u + 1]; e++) {
        int v = adj[e];
        if (v != pre && !removed[v]) dfs2(v, u, len + 1);
    }
}

void build(int u) {
    int tot = calcSize(u, 0);
    if (tot <= k) return;                 
    int c = findCentroid(u, 0, tot);
    removed[c] = true;

    cnt[0] = 1; update[cur_up = 1] = 0;
    for (int e = st[c]; e < st[c + 1]; e++) {
        int v = adj[e];
        if (removed[v]) continue;
        uq = 0;
        dfs2(v, c, 1);                    
        For (i, 1, uq) {                    
            cnt[udq[i]]++;
            update[++cur_up] = udq[i];
        }
    }
    while (cur_up > 0) cnt[update[cur_up--]] = 0;

    for (int e = st[c]; e < st[c + 1]; e++)
        if (!removed[adj[e]]) build(adj[e]);
}

static char ibuf[1 << 16];
int ipos = 0, ilen = 0;
inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof ibuf, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc(), x = 0;
    while (c < '0' || c > '9') c = gc();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    #define TASK ""
    if (fopen(TASK".inp", "r")) {
        freopen(TASK".inp", "r", stdin);
        freopen(TASK".out", "w", stdout);
    }

    n = readInt(); k = readInt();
    For (i, 1, n - 1) {
        eu[i] = readInt(); ev[i] = readInt();
        st[eu[i]]++; st[ev[i]]++;
    }
    For (i, 1, n + 1) st[i] += st[i - 1];
    For (i, 1, n - 1) {
        adj[--st[eu[i]]] = ev[i];
        adj[--st[ev[i]]] = eu[i];
    }

    int tail = 0;
    ord_[tail++] = 1; id[1] = 1;
    for (int h = 0; h < tail; h++) {
        int x = ord_[h];
        for (int e = st[x]; e < st[x + 1]; e++)
            if (!id[adj[e]]) { id[adj[e]] = tail + 1; ord_[tail++] = adj[e]; }
    }
    For (i, 1, n) nst[i + 1] = nst[i] + st[ord_[i - 1] + 1] - st[ord_[i - 1]];
    For (i, 1, n) {
        int o = ord_[i - 1], p = nst[i];
        for (int e = st[o]; e < st[o + 1]; e++) buf[p++] = id[adj[e]];
    }
    For (i, 1, n + 1) st[i] = nst[i];
    For (i, 0, 2 * (n - 1) - 1) adj[i] = buf[i];

    build(1);
    cout << ans << '\n';
    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
