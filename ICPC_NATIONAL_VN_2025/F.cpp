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

int n;
ll a[N], P[N];

void solve() {
    cin >> n;
    For(i, 1, n) cin >> a[i], P[i] = P[i - 1] + a[i];
    // ans = max P[i] - P[j] + P[r], 0 <= i <= j <= r <= n
    ll b1 = -oo, b2 = -oo, ans = -oo;
    For(x, 0, n) {
        b1 = max(b1, P[x]);
        b2 = max(b2, b1 - P[x]);
        ans = max(ans, b2 + P[x]);
    }
    cout << ans << '\n';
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
    while (t--) solve();

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
