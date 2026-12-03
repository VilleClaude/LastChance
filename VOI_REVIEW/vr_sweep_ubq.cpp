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

vector <int> uoc[N];

void sieve() {
    For (i, 1, N - 7) {
        for (int j = i; j <= N - 7; j += i) uoc[j].push_back(i);
    }
}

int cnt[N], mul[N];
int n, q, a[N];

struct query {
    int val, x, id;
};

vector <query> que[N];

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
    cin >> n >> q;
    For (i, 1, n) cin >> a[i];
    memset(cnt, 0, sizeof cnt);
    memset(mul, 0, sizeof mul);

    For (i, 1, q) {
        int l, r, x; cin >> l >> r >> x;
        que[r].push_back({1, x, i});
        que[l - 1].push_back({-1, x, i});
    }

    vector <int> ans(q + 10, 0);

    For (i, 1, n) {
        cnt[a[i]]++;
        for (auto x: uoc[a[i]]) {
            mul[x]++;
        }
        for (auto [val, x, id]: que[i]) {
            int res = 0;
            res -= cnt[x];
            for (auto d: uoc[x]) {
                res += cnt[d];
            }
            res += mul[x];
            ans[id] += val * res;
        }
    }

    For (i, 1, q) cout << ans[i] << '\n';


    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
