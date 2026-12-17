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

int n, k, lst[N], dp[N], dq[N];
ll a[N], pre[N];
char c[N];

bool check(ll value) {
    int head = 1, tail = 0;
    int L = 0, add = 0;
    dp[0] = 0;
    For (i, 1, n) {
        while (pre[i] - pre[L] > value) L++;
        while (add <= lst[i] - 1) {
            while (head <= tail && dp[dq[tail]] >= dp[add]) tail--;
            dq[++tail] = add++;
        }
        while (head <= tail && dq[head] < L) head++;
        if (head > tail || dp[dq[head]] >= M) dp[i] = M;
        else dp[i] = dp[dq[head]] + 1;
    }
    return dp[n] <= k;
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

    cin >> n >> k;
    For (i, 1, n) cin >> a[i];
    For (i, 1, n) cin >> c[i];
    For (i, 1, n) pre[i] = pre[i - 1] + a[i];
    For (i, 1, n) lst[i] = (c[i] == '1') ? i : lst[i - 1];

    ll low = *max_element(a + 1, a + n + 1);
    ll high = pre[n];
    ll ans = high;

    while (low <= high) {
        ll mid = low + high >> 1;
        if (check(mid)) {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }

    cout << ans << '\n';


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
