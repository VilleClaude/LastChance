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
    ll n, k; cin >> n >> k;
    set <ll> ans;

    if (k == 1) {
        cout << n << '\n';
        return;
    }

    k -= 2;
    ans.insert(n + 1);
    ans.insert(n * (n + 1ll));

    priority_queue<ll, vector <ll>, greater <ll>> pq;
    pq.push(n + 1ll);
    pq.push(n * n + n);

    while (k > 0) {
        ll x = pq.top();
        pq.pop();

        if (ans.find(x + 1) != ans.end()) {
            pq.push(x + 1); continue;
        }

        if (ans.find(x * x + x) != ans.end()) {
            pq.push(x * x + x); continue;
        }

        ans.erase(ans.find(x));
        ans.insert(x + 1);
        ans.insert(x * x + x);
        k--;
        pq.push(x + 1);
        pq.push(x * x + x);
     //   cout << k << " " << ans.size() << '\n';
    }

    for (auto x: ans) cout << x << " ";
    cout << '\n';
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
