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

int n, q, timer;
ll val[N], bit[N];
int tin[N], tout[N], par[N], it[N];
vector<int> adj[N];

void update(int i, ll d) {
    for (; i <= n; i += i & -i) bit[i] += d;
}

ll get(int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

void dfs() {
    vector<int> st;
    st.push_back(1);
    par[1] = 0;
    tin[1] = ++timer;
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (v == par[u]) continue;
            par[v] = u;
            tin[v] = ++timer;
            st.push_back(v);
        } else {
            tout[u] = timer;
            st.pop_back();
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

    cin >> n >> q;
    For(i, 1, n) cin >> val[i];
    For(i, 1, n - 1) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs();
    For(i, 1, n) update(tin[i], val[i]);

    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            int s; ll x;
            cin >> s >> x;
            update(tin[s], x - val[s]);
            val[s] = x;
        } else {
            int s;
            cin >> s;
            cout << get(tout[s]) - get(tin[s] - 1) << '\n';
        }
    }

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
