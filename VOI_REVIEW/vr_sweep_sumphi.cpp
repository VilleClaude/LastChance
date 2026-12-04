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
const int  N = 2e5+7;
const int M = 1e9+7;
const ll oo = 3e18;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long GetRandom(long long l, long long r) {
    return uniform_int_distribution<long long> (l, r)(rng);
}

int n, q, a[N], p[N], inv_p[N];

void sieve() {
    For (i, 1, N - 7) p[i] = i;
    for (int i = 2; i <= N - 7; i++) {
        if (p[i] == i) for (int j = i; j <= N - 7; j += i) {
            if (p[j] == j) p[j] = i;
        }
    }
}

ll po(ll a, ll b) {
    if (b == 0) return 1;
    if (b == 1) return a;
    ll t = po(a, b / 2);
    t = t * t % M;
    if (b % 2 == 1) t = t * a % M;
    return t;
}

ll bit[N];

void up(int x, ll val) {
    for (; x <= N - 7; x += x& - x) bit[x] *= val, bit[x] %= M;
}

ll get (int x) {
    ll ans = 1;
    for (; x > 0; x -= x& - x) ans *= bit[x], ans %= M;
    return ans;
}

int L[N];
ll ans[N];
vector <int> query[N];
ll pref[N], inv[N];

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

    sieve();

    cin >> n;
    For (i, 1, n) cin >> a[i];

    For (i, 0, N - 7) inv_p[i] = 1;
    For (i, 2, N - 7) inv_p[i] = (M - 1ll * (M / i) * inv_p[M % i] % M) % M;

    For (i, 1, n) bit[i] = 1;

    pref[0] = 1;
    For (i, 1, n) {pref[i] = pref[i - 1] * a[i] % M; pref[i] %= M;}

    inv[n] = po(pref[n], M - 2);
    Ford (i, n, 1) inv[i - 1] = 1ll * inv[i] * a[i] % M;

    vector <int> last(N, 0);
    
    cin >> q;
    For (i, 1, q) {
        int l, r; cin >> l >> r;
        query[r].push_back(i);
        L[i] = l;
    }

    For (r, 1, n) {
        int x = a[r];
        while (x > 1) {
            int pri = p[x];
            while (x % pri == 0) x /= pri;
            ll f = 1ll * (pri - 1) * inv_p[pri] % M;
            ll g = 1ll * pri * inv_p[pri - 1] % M;  
            if (last[pri] != 0) {
                up(last[pri], g);
            } 
            up(r, f);
            last[pri] = r;
        }
        for (int id: query[r]) {
            int l = L[id];
            ll res = get(r) * po(get(l - 1), M - 2) % M;
            ans[id] = pref[r] * inv[l - 1] % M * res % M;
        }
    }

    For (i, 1, q) cout << ans[i] << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
