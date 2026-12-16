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

int n, m, p;
int par[N], sz[N], cnt[N], mx[N];

int Find (int u) {
    if (u == par[u]) return u;
    return par[u] = Find(par[u]);
}

int Unite(int a, int b) {
    if (sz[a] > sz[b]) swap(a, b);
    par[a] = b; sz[b] += sz[a];
    cnt[b] += cnt[a]; mx[b] = max(mx[b], mx[a]);
    return b;
}

void solve() {
    cin >> n >> m >> p;
    vector <int> special(p);
    For (i, 0, p - 1) cin >> special[i];
    vector <array<int, 3>> edge(m);
    vector <int> e(m + 3);
    For (i, 0, m - 1) {
        int u, v, c; cin >> u >> v >> c;
        edge[i] = {u, v, c};
        e[c] = i;  
    }

    For (i, 1, n) par[i] = i, sz[i] = 1, cnt[i] = 0, mx[i] = 0;
    For (i, 0, p - 1) cnt[special[i]] = 1, mx[special[i]] = i + 1;

    vector <int> maxmin(p + 1), minmax(p + 1);
    int last = -1;       

    For (i, 1, m) {
        int pos = e[i];
        int u = edge[pos][0], v = edge[pos][1];
        if (Find(u) == Find(v)) {
            continue;
        }
        int a = Find(u), b = Find(v);
        if (cnt[a] && cnt[b]) {

            if (cnt[a] == 1) minmax[mx[a]] = mx[b];
            if (cnt[b] == 1) minmax[mx[b]] = mx[a];
            last = i;
        }
        Unite(a, b);
    }

    For (i, 1, n) par[i] = i, sz[i] = 1, cnt[i] = 0, mx[i] = 0;
    For (i, 1, last - 1) {
        int pos = e[i];
        int a = Find(edge[pos][0]), b = Find(edge[pos][1]);
        if (a == b) continue;
        Unite(a, b);
    }
    int root = Find(edge[e[last]][0]);
    int minL = p + 1, minR = p + 1;
    For (i, 0, p - 1) {
        if (Find(special[i]) == root) minL = min(minL, i + 1);
        else minR = min(minR, i + 1);
    }

    For (i, 0, p - 1) maxmin[i + 1] = (Find(special[i]) == root ? minR : minL);

    For (i, 1, p) cout << maxmin[i] << " ";
    For (i, 1, p) cout << minmax[i] << " ";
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

    int t; cin >> t;
    while (t--) {
        solve();
    }


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
