#include <bits/stdc++.h>
 
using namespace std;
#define int long long
 
#define For(i,a,b) for(int i = a; i <= b; i++)
#define Ford(i,a,b) for(int i = a; i >= b; i--)
#define ll long long
#define ii pair<int,int>
#define fi first
#define se second
#define pb push_back
#define all(v) v.begin(),v.end()
#define RRH(v) v.resize(unique(all(v)) - v.begin())
const int  N = 1e6+7;
const int M = 1e9+7;
const ll oo = 1e18;
const int block = 708;
 
int n, q;
int a[N];
 
vector<int> g[N];
int tin[N], tout[N];
int b[N];
int timedfs = 0;
 
ll d[N];
 
void dfs(int u, int pre) {
    tin[u] = ++timedfs;
    d[u] = d[pre] + a[u];
    for(int v: g[u]) {
        if(v == pre) continue;
        dfs(v, u);
    }
    tout[u] = timedfs;
}
 
ll st[N], lazy[N];
 
void push(int l, int r, int id) {
    if(lazy[id] == 0) return;
    int m = l + r >> 1;
    st[id * 2] += lazy[id] * (m - l + 1);
    st[id * 2 + 1] += lazy[id] * (r - m);
    lazy[id * 2] += lazy[id];
    lazy[id * 2 + 1] += lazy[id];
    lazy[id] = 0;
}
 
void build(int id, int l, int r) {
    if(l == r) {
        st[id] = b[l];
        return;
    }
    int m = l + r >> 1;
    build(id * 2, l, m);
    build(id * 2 + 1, m + 1, r);
    st[id] = st[id * 2] + st[id * 2 + 1];
}
 
void up(int id, int l, int r, int u, int v, int val) {
    if(l > v || r < u) return;
    if(u <= l && r <= v) {
        st[id] += val * (r - l + 1);
        lazy[id] += val;
        return;
    }
    int m = l + r >> 1;
    push(l, r, id);
    up(id * 2, l, m, u, v, val);
    up(id * 2 + 1, m + 1, r, u, v, val);
    st[id] = st[id * 2] + st[id * 2 + 1];
}
 
ll get(int id, int l, int r, int u, int v) {
    if(l > v || r < u) return 0;
    if(u <= l && r <= v) {
        return st[id];
    }
    int m = l + r >> 1;
    push(l, r, id);
    return get(id * 2, l, m, u, v) + get(id * 2 + 1, m + 1, r, u, v);
}
 
int32_t main() {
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
 
    For(i, 1, n) cin >> a[i];
 
    for(int i = 1; i <= n - 1; i ++) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
 
    d[0] = 0;
 
    dfs(1, 0);
 
    For(i ,1, n) {
        b[tin[i]] = d[i];
    }
 
    build(1, 1, n);
 
 
    while(q--) {
        int t;
        cin >> t;
        if(t == 2) {
            int x;
            cin >> x;
            cout << get(1, 1, n, tin[x], tin[x]) << '\n';
        }
        else {
            int s, x;
            cin >> s >> x;
            up(1, 1, n, tin[s], tout[s], x - a[s]);
            a[s] = x;
        }
    }
 
 
    return 0;
}
