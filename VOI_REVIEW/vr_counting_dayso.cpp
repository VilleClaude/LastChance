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

int n, a[N], c[N], f[2 * N];
vector<int> val;
ll ans = 0;

void solve(int lo, int hi) {
    if (lo == hi) { ans++; return; }
    int mid = (lo + hi) / 2;
    solve(lo, mid);
    solve(mid + 1, hi);

    vector<int> cand;
    int mx = 0, mv = -1;
    Ford(i, mid, lo) {
        int t = ++c[a[i]];
        if (t > mx) mx = t, mv = a[i];
        if (2 * mx > mid - i + 1) cand.push_back(mv);
    }
    Ford(i, mid, lo) c[a[i]]--;
    mx = 0;
    For(i, mid + 1, hi) {
        int t = ++c[a[i]];
        if (t > mx) mx = t, mv = a[i];
        if (2 * mx > i - mid) cand.push_back(mv);
    }
    For(i, mid + 1, hi) c[a[i]]--;
    sort(all(cand)); RRH(cand);

    int len = hi - lo + 1;
    for (int x : cand) {
        int s = 0;
        Ford(i, mid, lo) s += (a[i] == x ? 1 : -1), f[s + len]++;
        Ford(v, 2 * len - 1, 0) f[v] += f[v + 1];
        int p = 0;
        For(i, mid + 1, hi) {
            p += (a[i] == x ? 1 : -1);
            int id = 1 - p + len;
            if (id <= 2 * len) ans += f[id];
        }
        fill(f, f + 2 * len + 1, 0);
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
    For(i, 1, n) cin >> a[i], val.push_back(a[i]);
    sort(all(val)); RRH(val);
    For(i, 1, n) a[i] = lower_bound(all(val), a[i]) - val.begin();

    solve(1, n);

    cout << ans << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
