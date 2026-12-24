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

ll pw(ll a, ll b) {
    if (b == 0) return 1;
    ll t = pw(a, b / 2);
    t = t * t % M;
    if (b & 1) t = t * a % M;
    return t;
}

ll fac[N];

ll C(int n, int k) {
    if (n < k) return 0;
    return (fac[n] * (pw(fac[k], M - 2) % M) % M) % M * (pw(fac[n - k], M - 2) % M) % M;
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

    int n, k, L, R;
    cin >> n >> k >> L >> R;
    fac[0] = 1;
    For (i, 1, n) fac[i] = 1ll * fac[i - 1] * i % M;
    memset(dp, 0, sizeof dp);

    For (i, 1, n) {
        int a; cin >> a;
        dp[a]++;
    }

    for (int b = 0; b <= 20; b++) {
        for (int mask = 0; mask <= N - 7; mask++) {
            if (mask & (1 << b)) {
                dp[mask] += dp[mask ^ (1 << b)];
            }
        }
    }

    For (i, 0, N - 7) dp[i] = C(dp[i], k);
    for (int b = 0; b <= 20; b++) {
        for (int mask = 0; mask <= N - 7; mask++) {
            if (mask & (1 << b)) {
                dp[mask] -= dp[mask ^ (1 << b)];
                dp[mask] %= M;
                if (dp[mask] < 0) dp[mask] += M;
            }
        }
    }

    ll ans = 0;
    For (i, L, R) {
        if (i % 3 == 0) ans += dp[i], ans %= M;
    }
    cout << ans << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
