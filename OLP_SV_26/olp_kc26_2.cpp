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

int n, a[N], fa[N], la[N];
int bit[N];

void up(int x, int val) {
    for (; x <= n; x += x& - x) bit[x] += val;
}

int get (int x) {
    int ans = 0;
    for (; x > 0; x -= x& - x) ans += bit[x];
    return ans;
}

int ma[22][N], mi[22][N];
int query(int l, int r) {
    int k = __lg(r - l + 1);
    return max(ma[k][l], ma[k][r - (1 << k) + 1]);
}

int get(int l, int r) {
    int k = __lg(r - l + 1);
    return min(mi[k][l], mi[k][r - (1 << k) + 1]);
}

vector <int> g[N];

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
    memset(fa, 0, sizeof fa);
    memset(la, 0, sizeof la);
    For (i, 1, n) cin >> a[i];

    For (i, 1, n) {
        if (fa[a[i]] == 0) fa[a[i]] = i;
    }

    Ford (i, n, 1) {
        if (la[a[i]] == 0) la[a[i]] = i;
    }

    memset(bit, 0, sizeof bit);
    For (i, 1, n) ma[0][i] = la[a[i]], mi[0][i] = fa[a[i]];
    for (int j = 1; j <= 20; j++) {
        For (i, 1, n - (1 << j) + 1) ma[j][i] = max(ma[j - 1][i], ma[j - 1][i + (1 << j - 1)]), mi[j][i] = min(mi[j - 1][i], mi[j - 1][i + (1 << j - 1)]);
    }

    For (i, 1, n) {
        if (i == fa[a[i]]) {
            int low = i;
            int high = n;
            int res = i;
            while (low <= high) {
                int mid = low + high >> 1;
                if (get(i, mid) == i) {
                    res = mid;
                    low = mid + 1;
                }
                else high = mid - 1;
            }
            g[res].push_back(i);
        }
    }

    ll ans = 0;

    For (i, 1, n) {
        if (i == fa[a[i]]) {
            up(i, 1);
        }
        if (la[a[i]] == i) {
            int low = 1;
            int high = i;
            int res = i;
            while (low <= high) {
                int mid = low + high >> 1;
                if (query(mid, i) <= i) {
                    res = mid;
                    high = mid - 1;
                }
                else low = mid + 1;
            }
            ans += get(i) - get(res - 1);
        }
        for (auto x: g[i]) {
            up(x, -1);
        }
    }

    cout << ans << '\n';
    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
