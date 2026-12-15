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

ll d1[N], d2[N], ans[N];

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

    int n, m, q;
    cin >> m >> n >> q;
    memset(d1, 0, sizeof d1);
    memset(d2, 0, sizeof d2);

    For (i, 1, m) {
        int x; cin >> x;
        d1[x]++;
    }

    For (i, 1, n) {
        int x; cin >> x;
        d2[x]++;
    }

    For (i, 1, N - 7) {
        for (int j = i * 2; j <= N - 7; j += i) {
            d1[i] += d1[j];
            d2[i] += d2[j];
        }
    }

    memset(ans, 0, sizeof ans);

    For (i, 1, N - 7) {
        ans[i] = d1[i] * d2[i];
    }

    Ford (i, N - 7, 1) {
        for (int j = i * 2; j <= N - 7; j += i) {
            ans[i] -= ans[j];
        }
    }

    while (q--) {
        int x; cin >> x; cout << ans[x] << '\n';
    }

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
