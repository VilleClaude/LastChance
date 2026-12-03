#include <bits/stdc++.h>
#define TIME  (1.0 * clock() / CLOCKS_PER_SEC)
#define For(i,a,b) for(int i = a; i <= b; i++)
#define Ford(i,a,b) for(int i = a; i >= b; i--)
#define ll long long
#define ii pair<int,int>
#define fi first
#define se second
#define all(v) v.begin(),v.end()
#define RRH(v) v.resize(unique(all(v)) - v.begin())

using namespace std;
const int  N = 1e5+7;
const int M = 1e9+7;
const ll oo = 3e18;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long GetRandom(long long l, long long r) {
    return uniform_int_distribution<long long> (l, r)(rng);
}

int n, a[N];
vector<int> adj[N];
int par[N], sz[N], heavy[N], head[N], pos[N], curPos;
int ans[N];

int bit[N];
void update(int i) { for (; i <= n; i += i & -i) bit[i]++; }
int get(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
int get(int l, int r) { return get(r) - get(l - 1); }

int queryPath(int u) {
    int res = 0;
    while (u) {
        res += get(pos[head[u]], pos[u]);
        u = par[head[u]];
    }
    return res;
}

void buildHLD() {
    vector<int> order;
    order.reserve(n);
    order.push_back(1);
    par[1] = 0;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : adj[u]) if (v != par[u]) {
            par[v] = u;
            order.push_back(v);
        }
    }
    Ford(i, n - 1, 0) {
        int u = order[i];
        sz[u] = 1; heavy[u] = 0;
        int mx = 0;
        for (int v : adj[u]) if (v != par[u]) {
            sz[u] += sz[v];
            if (sz[v] > mx) mx = sz[v], heavy[u] = v;
        }
    }
    curPos = 0;
    for (int u : order) {
        if (par[u] == 0 || heavy[par[u]] != u) {
            for (int v = u; v; v = heavy[v]) {
                head[v] = u;
                pos[v] = ++curPos;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    #define TASK ""
    if (fopen (".inp", "r")) {
        freopen (".inp", "r", stdin);
        freopen (".out", "w", stdout);
    }
    if(fopen(TASK".inp", "r")) {
        freopen(TASK".inp", "r", stdin);
        freopen(TASK".out", "w", stdout);
    }

    cin >> n;
    For(i, 1, n) cin >> a[i];
    For(i, 1, n - 1) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    buildHLD();

    vector<int> idx(n);
    iota(all(idx), 1);
    sort(all(idx), [&](int x, int y) { return a[x] > a[y]; });

    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && a[idx[j]] == a[idx[i]]) j++;
        For(k, i, j - 1) ans[idx[k]] = queryPath(idx[k]);
        For(k, i, j - 1) update(pos[idx[k]]);
        i = j;
    }

    For(i, 1, n) cout << ans[i] << " \n"[i == n];

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
