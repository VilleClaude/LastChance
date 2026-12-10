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

ll Pow(ll a, unsigned ll b) {
    if (b == 0) return 1;
    ll t = Pow(a, b / 2);
    t = t * t % M;
    if (b & 1) t = t * a % M;
    return t;
}

int n;
ll m;
pair<ll,ll> a[N];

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
    For(i, 1, n) cin >> a[i].fi >> a[i].se;
    sort(a + 1, a + n + 1);

    vector<pair<ll,ll>> st;
    ll best = 0;
    Ford(i, n, 1) if (a[i].se > best) {
        st.push_back(a[i]);
        best = a[i].se;
    }
    reverse(all(st));
    int t = st.size();

    unsigned ll U = 0;
    ll prevR = 0, D = 1, S = 0;
    For(j, 0, t - 1) {
        ll R = st[j].fi, C = st[j].se;
        ll h = R - prevR;
        ll w = C - (j + 1 < t ? st[j + 1].se : 0);
        U += (unsigned ll)h * (unsigned ll)C;
        S = (S + D * (h % M)) % M;
        D = (D + S * (w % M)) % M;
        prevR = R;
    }

    unsigned ll fr = (unsigned ll)m * (unsigned ll)m - U;
    cout << D * Pow(2, fr) % M << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
