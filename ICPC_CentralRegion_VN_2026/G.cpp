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
    if (b % 2 == 1) t = t * a % M;
    return t;
}

ll solve(ll n) {
    ll ans = pw(2, n - 4);
    ans = ans * ((n + 1ll) % M) % M;
    ans = ans * (((n % M) * (n % M) % M + 5ll * (n % M) - 2ll) % M) % M;
    ans = ans % M;
    ans = ans + M;
    ans %= M;
    return ans;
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

    ll n; cin >> n;
    if (n == 1) {
        cout << 1;
        return 0;
    }

    if (n == 2) {
        cout << 9; return 0;
    }
    if (n == 3) {
        cout << 44; return 0;
    }

    if (n == 4) {
        cout << 170;
        return 0;
    }

    cout << solve(n);


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
