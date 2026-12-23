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
    
    int n, d;
    cin >> n >> d;
    vector<int> c(n * 2 + 10), h(n * 2 + 10);
    for (int i = 1; i <= n * 2; i++) cin >> c[i];
    iota(h.begin(), h.end(), 0);

    int ans = 0;
    for (int p = 1; p < n * 2; p++) {
        int v = 0, cnt = 0, x = c[p];
        for (int j = p + 1; j <= n * 2; j++) {
            int a = h[j];
            bool match = abs(x - c[j]) <= d;
            int lo = min(a, v), hi = max(a, v);
            h[j] = match ? v : hi;
            v = match ? a : lo;
            cnt += (h[j] <= p);
        }
        ans = max(ans, cnt);
    }
    cout << ans << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
