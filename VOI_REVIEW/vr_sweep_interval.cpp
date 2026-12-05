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

int n, m, R[N], L[N], A[N];
vector <int> event[N];

ll st[N], lazy[N];

void push(int id) {
    if (lazy[id] == 0) return;
    st[id * 2] += lazy[id];
    st[id * 2 + 1] += lazy[id];
    lazy[id * 2] += lazy[id];
    lazy[id * 2 + 1] += lazy[id];
    lazy[id] = 0;
}

ll get (int id, int l, int r, int u, int v) {
    if (l > v or r < u) return -oo;
    if (u <= l and r <= v) return st[id];
    push(id);
    int mid = l + r >> 1;
    return max(get(id * 2, l, mid, u, v), get(id * 2 + 1, mid + 1, r, u, v));
}

void up(int id, int l, int r, int u, int v, ll val) {
    if (l > v or r < u) return;
    if (u <= l and r <= v) {
        st[id] += val;
        lazy[id] += val;
        return;
    }
    push(id);
    int mid = l + r >> 1;
    up(id * 2, l, mid, u, v, val);
    up(id * 2 + 1, mid + 1, r, u, v, val);
    st[id] = max(st[id * 2], st[id * 2 + 1]);
}

ll dp[N];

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
    For (i, 1, m) {
        int l, r, a; cin >> l >> r >> a;
        L[i] = l;
        R[i] = r;
        A[i] = a;
        event[l].push_back(i);
        event[r].push_back(-i);
    }

    memset(st, 0, sizeof st);
    memset(lazy, 0, sizeof lazy);
    memset(dp, 0, sizeof dp);

    For (i, 1, n) {
        sort (all(event[i]), greater<int>());
        for (auto x: event[i]) {
            if (x < 0) break;
            up(1, 0, n, 0, L[x] - 1, A[x]);
        }
        dp[i] = get(1, 0, n, 0, i - 1);
        reverse(all(event[i]));
        for (auto x: event[i]) {
            if (x > 0) break;
            up(1, 0, n, 0, L[-x] - 1, -A[-x]);
        }
        up(1, 0, n, i, i, dp[i]);
    }

    cout << *max_element(dp + 0, dp + n + 1) << '\n';
    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
