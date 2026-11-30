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
const int  N = 1e3+7;
const int L = 45;
const ll oo = 3e18;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long GetRandom(long long l, long long r) {
    return uniform_int_distribution<long long> (l, r)(rng);
}


int n;
char c[N];
int prf[N][L + 2], dp[N][L + 2], rk[N][L + 2], cnt[L + 2];
int bit[L + 2][N];

void upd(int *b, int m, int p, int v) { for (; p <= m; p += p & -p) b[p] = max(b[p], v); }
int get(int *b, int p) { int r = 0; for (; p > 0; p -= p & -p) r = max(r, b[p]); return r; }

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    #define TASK "incseq"
    if (fopen (".inp", "r")) {
        freopen (".inp", "r", stdin);
        freopen (".out", "w", stdout);
    }
    if(fopen(TASK".inp", "r")) {
        freopen(TASK".inp", "r", stdin);
        freopen(TASK".out", "w", stdout);
    }

    cin >> n;
    For (i, 1, n) cin >> c[i];
    memset(prf, 0, sizeof prf);
    memset(dp, 0, sizeof dp);
    
    For (i, 1, n) rk[i][1] = c[i] - '0' + 1;
    cnt[1] = 10;
    For (len, 2, L) {
        if (len > n) break;
        vector<int> key;
        For (i, 1, n - len + 1) key.push_back(rk[i][len - 1] * 10 + (c[i + len - 1] - '0'));
        vector<int> v = key;
        sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());
        For (i, 1, n - len + 1) rk[i][len] = lower_bound(v.begin(), v.end(), key[i - 1]) - v.begin() + 1;
        cnt[len] = v.size();
    }

    int ans = 0;
    For (i, 1, n) {
        For (len, 1, L) {
            if (i + len - 1 > n) break;
            int j = i - len;                  
            if (j >= 1 && dp[j][len]) upd(bit[len], cnt[len], rk[j][len], dp[j][len]);

            prf[i][len] = prf[i - 1][len];
            if (len >= 2 && c[i] == '0') continue;
            dp[i][len] = 1;
            if (i - len + 1 >= 1) dp[i][len] = max(dp[i][len], prf[i - len + 1][len - 1] + 1);
            dp[i][len] = max(dp[i][len], get(bit[len], rk[i][len] - 1) + 1);
            ans = max(ans, dp[i][len]);
            prf[i][len] = max(prf[i][len], dp[i][len]);
        }
    }
    cout << ans << '\n';

    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
