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

int n, m;
vector <int> g[N];

int pre(int x, int t) {
    auto it = lower_bound(g[x].begin(), g[x].end(), t);
    return it == g[x].begin() ? 0 : *prev(it);
}

int nxt(int x, int t) {
    auto it = upper_bound(g[x].begin(), g[x].end(), t);
    return it == g[x].end() ? n + 1 : *it;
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
    
    cin >> n >> m;
    vector<pair<int, int>> E;
    For (i, 1, m) {
        int u, v; cin >> u >> v;
        if (u == v) continue;      
        if (u > v) swap(u, v);
        E.push_back({u, v});
    }

    sort(all(E));
    RRH(E);

    for (auto [u, v] : E) g[u].push_back(v), g[v].push_back(u);
    For (i, 1, n) sort(all(g[i]));

    ll ans = 0;
    
    For (x, 1, n) {
        int a = pre(x, x), b = nxt(x, x);
        ans += 1LL * (x - a) * (b - x);
    }

    for (auto [u, v] : E) {
        if (nxt(u, u) < v || pre(v, v) > u) continue;
        int a = max(pre(u, u), pre(v, u));
        int b = min(nxt(u, v), nxt(v, v));
        ans += 2LL * (u - a) * (b - v);
    }

    cout << ans << '\n';


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
