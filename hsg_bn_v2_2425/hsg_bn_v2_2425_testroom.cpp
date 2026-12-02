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
const int  N = 1e4+7;
const int M = 1e9+7;
const ll oo = 3e18;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long GetRandom(long long l, long long r) {
    return uniform_int_distribution<long long> (l, r)(rng);
}

int n, k, opt[2][N];
ll a[N], S[N], dp[2][N];

ll w(int l, int r) {
    int m = (l + r) >> 1;
    return a[m] * (m - l + 1) - (S[m] - S[l - 1]) + (S[r] - S[m]) - a[m] * (r - m);
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    #define TASK "TESTROOM"
    if (fopen (".inp", "r")) {
        freopen (".inp", "r", stdin);
        freopen (".out", "w", stdout);
    }
    if(fopen(TASK".inp", "r")) {
        freopen(TASK".inp", "r", stdin);
        freopen(TASK".out", "w", stdout);
    }

    cin >> n >> k;
    For(i, 1, n) cin >> a[i];
    sort(a + 1, a + n + 1);
    For(i, 1, n) S[i] = S[i - 1] + a[i];

    int distinct = 0;
    For(i, 1, n) distinct += (i == 1 || a[i] != a[i - 1]);

    ll ans = 0;
    if (k < distinct) {
        For(i, 1, n) dp[1][i] = w(1, i), opt[1][i] = 0;

        For(j, 2, k) {
            int cur = j & 1, pre = cur ^ 1;
            Ford(i, n, j) {
                int L = max(j - 1, opt[pre][i]);
                int R = (i == n) ? n - 1 : min(i - 1, opt[cur][i + 1]);
                if (L > R) swap(L, R);
                ll best = oo; int bp = L;
                For(p, L, R) {
                    ll v = dp[pre][p] + w(p + 1, i);
                    if (v <= best) best = v, bp = p;
                }
                dp[cur][i] = best; opt[cur][i] = bp;
            }
        }
        ans = dp[k & 1][n];
    }
    cout << ans << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
