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

int n, m, a[N], deg[N];

int cnt = 0, T[N][30], par[N];
int node[N];

ll dp[N], mn[N], val[N];

vector <int> g[N];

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
    For (i, 1, n) {
        string s; cin >> s;
        cin >> a[i];
        int cur = 0;
        for (int j = 0; j < s.size(); j++) {
            if (T[cur][s[j] - 'A'] == 0) {
                T[cur][s[j] - 'A'] = ++cnt;
                par[cnt] = cur;
            }
            cur = T[cur][s[j] - 'A'];
        }

        node[i] = cur;
    }

    memset(dp, 0, sizeof dp);
    memset(mn, 0, sizeof mn);
    memset(deg, 0, sizeof deg);
    memset(val, 0, sizeof val);
    
    vector<pair<int,int>> e(m);
    for (auto &x : e) {
        cin >> x.fi >> x.se;
        if (x.fi > x.se) swap(x.fi, x.se);
    }

    sort (all(e));
    RRH(e);

    for (auto &x : e) {
        deg[x.fi]++, deg[x.se]++;
    }

    for (auto &x : e) {
        int a = x.fi, b = x.se;
        if (deg[a] > deg[b]) swap(a, b);
        g[a].push_back(b); 
    }

    ll ans = 0;
    For (i, 1, n) {

        ll f = max(dp[node[i]], mn[a[i]]);

        for (int v: g[a[i]]) {
            f = max(f, val[v]);
        }

        f += a[i];

        ans = max(ans, f);

        for (int u = par[node[i]]; u and dp[u] < f; u = par[u]) {
            dp[u] = f;
        }

        if (val[a[i]] < f) {
            val[a[i]] = f;
            for (int v: g[a[i]]) {
                mn[v] = max(mn[v], f);
            }
        }
    }

    cout << ans << '\n';


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
