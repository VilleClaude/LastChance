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

int n, a[2005], bit[2005];
int W[3003][3003];

void upd(int i, int v) {
    for (++i; i <= n + 1; i += i & -i) {
        bit[i] += v;
        if (bit[i] >= M) bit[i] -= M;
    }
}

ll get(int i) {
    ll s = 0;
    for (++i; i > 0; i -= i & -i) s += bit[i];
    return s % M;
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
    For(i, 1, n) cin >> a[i];
    a[0] = 0;

    memset(W, 0, sizeof W);

    ll ans = 0;
    For(r, 0, n) {
        memset(bit, 0, sizeof(int) * (n + 2));
        For(p, 0, r - 1) upd(a[p], W[r][p]); 
        ll eq = 0; 
        For(k, r + 1, n) {
            int x = a[k];
            ll v;
            if (x <= a[r]) v = get(x - 1);
            else v = get(x - 1) - get(a[r]) + eq;
            v = ((v % M) + M + (r == 0)) % M;
            W[k][r] = v;
            upd(x, v);
            if (x == a[r]) eq = (eq + v) % M;
            ans += v;
        }
    }

    cout << ((ans - n) % M + M) % M << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
vr_counting_double_lis
