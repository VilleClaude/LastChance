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

ll fold(ll p, ll L) {
    ll P = 2 * L;
    ll r = p % P;
    if (r < 0) r += P;
    return 1 + (r <= L ? r : P - r);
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
    
    ll n, m, x, y, vx, vy;
    cin >> n >> m >> x >> y >> vx >> vy;
    int q;
    cin >> q;

    while (q--) {
        ll t;
        cin >> t;
        ll X = fold(x - 1 + vx * t, n - 1);
        ll Y = fold(y - 1 + vy * t, m - 1);
        cout << X << " " << Y << '\n';
    }

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
