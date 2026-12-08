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
const int  N = 33+7;
const int M = 1e9+7;
const ll oo = 3e18;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long GetRandom(long long l, long long r) {
    return uniform_int_distribution<long long> (l, r)(rng);
}

ll n, m, k, x[N], y[N];

ll count_rec(ll x, ll y, ll u, ll v) {
    ll top_opt = x * y % M;
    ll bot_opt = (n - u + 1ll) * (m - v + 1ll) % M;
    return top_opt * bot_opt % M;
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

    cin >> n >> m >> k;
    For (i, 0, k - 1) {
        cin >> x[i] >> y[i];
    }

    ll ans = 0;

    For (mask, 1, (1 << k) - 1) {
        int cnt = 0;
        ll mx, my, mu, mv;
        mx = my = M;
        mu = mv = 0;
        for (int i = 0; i < k; i++) {
            if (mask & (1 << i)) {
                cnt += 1;
                mx = min(mx, x[i]);
                mu = max(mu, x[i]);
                my = min(my, y[i]);
                mv = max(mv, y[i]);
            }
        }

        if (cnt % 2 == 1) ans += count_rec(mx, my, mu, mv);
        else ans -= count_rec(mx, my, mu, mv);

        ans %= M;
        if (ans < 0) ans += M;
    }

    cout << ans << '\n';


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
