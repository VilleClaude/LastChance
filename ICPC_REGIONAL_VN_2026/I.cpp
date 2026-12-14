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

void solve() {
    int n, k; cin >> n >> k;
    vector <array <ll, 3>> red(n), blue(n);
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        red[i][0] = x;
        red[i][2] = i;
    }

    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        blue[i][0] = x;
        blue[i][2] = i;
    }

    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        red[i][1] = x;
        blue[i][1] = x;
    }

    vector <pair <int, ll> > bit(n + 10, {0, 0});

    auto up = [&] (int x, int val) {
        for (; x <= n; x += x& - x) {
            if (val < 0) bit[x].fi -= 1;
            if (val > 0) bit[x].fi += 1;
            bit[x].se += val;
        }
    };

    auto get = [&] (int x) {
        pair <int, ll> ans = {0, 0};
        for (; x > 0; x -= x& - x) ans.fi += bit[x].fi, ans.se += bit[x].se;
        return ans;
    };

    sort (all(red));
    sort (all(blue));
    reverse(all(red));
    reverse(all(blue));

    map <int, int> ma;

    for (int i = 1; i <= n; i++) {
        up(i, blue[i - 1][1]);
        ma[blue[i - 1][2]] = i;
    }

    ll ans = 0;
    ll cur_sum = 0;

    for (int i = 0; i < k; i++) {
        ans += blue[i][1];
    }

    for (int i = 1; i <= k; i++) {
        int color = red[i - 1][2];
        up(ma[color], -blue[ma[color] - 1][1]);
        cur_sum += red[i - 1][1];
        int low = 0;
        int high = n;
        while (low <= high) {
            int mid = low + high >> 1;
            auto x = get(mid);
            if (x.fi >= k - i) {
                ans = min(ans, cur_sum + x.se);
                high = mid - 1;
            }
            else low = mid + 1;
        }
    }

    cout << ans << '\n';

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

    int t; cin >> t;
    while (t--) {
        solve();
    }


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
