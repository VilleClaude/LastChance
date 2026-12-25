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
const int  N = 1e6+7;
const int M = 1e9+7;
const ll oo = 3e18;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long GetRandom(long long l, long long r) {
    return uniform_int_distribution<long long> (l, r)(rng);
}

int n, k, a, b;
vector<int> g[1005];
int sz[1005];
vector<ll> f[1005][5];
ll ans = 0;

void dfs(int u, int p) {
    sz[u] = 1;
    for (int j = 0; j <= k; j++) f[u][j].assign(1, 0);
    f[u][0][0] = f[u][1][0] = 1;

    for (int v : g[u]) {
        if (v == p) continue;
        dfs(v, u);
        for (int s = 0; s < sz[v]; s++)
            if (a <= s + 1 && s + 1 <= b) ans -= f[v][k][s];

        vector<ll> h[5];
        for (int j = 0; j <= k; j++) {
            h[j] = f[u][j];    
            h[j].resize(sz[u] + sz[v], 0);
        }

        for (int i = 0; i < k; i++)
            for (int s = 0; s < sz[u]; s++) {
                ll x = f[u][i][s];
                if (!x) continue;
                for (int j = 1; i + j <= k; j++)
                    for (int t = 0; t < sz[v]; t++)
                        h[i + j][s + t + 1] += x * f[v][j][t];
            }

        sz[u] += sz[v];
        for (int j = 0; j <= k; j++) {
            f[u][j].swap(h[j]);
            vector<ll>().swap(f[v][j]);  
        }
    }

    for (int s = a; s <= b && s < sz[u]; s++) ans += f[u][k][s];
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
    
    cin >> n >> k >> a >> b;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1, 0);
    cout << ans << '\n';


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
