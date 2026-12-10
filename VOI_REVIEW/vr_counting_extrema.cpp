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

struct BIT {
    vector <ll> bit;
    int sz;
    BIT(int n) {
        sz = n + 10;
        bit.resize(sz, 0);
    }

    void add(int x, ll val) {
        for (; x <= sz - 1; x += x& - x) bit[x] = (bit[x] + val) % M;
    }

    ll get(int x) {
        ll ans = 0;
        for (; x > 0; x -= x& - x) ans += bit[x], ans %= M;
        return ans %= M;
    }
};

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

    int n; cin >> n;
    vector <ll> a(n);
    for (auto &x : a) cin >> x;

    vector <ll> v = a;
    sort(all(v));
    RRH(v);
    int m = v.size();

    BIT up(m), down(m);
    vector<ll> eq(m + 1, 0);

    ll bad = 0, total = 1;

    for (int i = 0; i < n; i++) {
        int c = lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
        ll none = 1;
        ll plus = up.get(c - 1);
        ll minus = (down.get(m) - down.get(c) + M) % M;
        ll zero = eq[c];
        up.add(c, (none + plus + zero) % M);
        down.add(c, (none + minus + zero) % M);
        ll all = (none + plus + minus + zero) % M;
        eq[c] = (eq[c] + all) % M;
        bad = (bad + all) % M;
        total = total * 2 % M;
    }

    cout << ((total - 1 - bad) % M + 2 * M) % M << "\n";


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
