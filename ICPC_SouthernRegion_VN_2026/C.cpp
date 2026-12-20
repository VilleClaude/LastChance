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

int n, R[N], bit[N];

void add(int x, int val) {
    for (; x <= n; x += x& -x) bit[x] += val;
}

int get(int x) {
    int ans = 0;
    for (; x > 0; x -= x& - x) ans += bit[x];
    return ans;
}

int getk(int k) {
    int low = 1;
    int high = n;
    int ans;
    while (low <= high) {
        int mid = low + high >> 1;
        if (get(mid) >= k) {
            ans = mid;
            high = mid - 1;
        }
        else low = mid + 1;
    }
    return ans;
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

    cin >> n;
    For (i, 1, n) cin >> R[i];
    memset(bit, 0, sizeof bit);
    For (i, 1, n) add(i, 1);

    vector <int> a(n + 10);
    
    For (i, 1, n) {
        int len = n - i + 1;
        int k = R[i] % len;  
        int pos = getk(k + 1);
        add(pos, -1);
        a[pos] = i;      
    }

    For (i, 1, n) cout << a[i] << " ";
    cerr << "Time elapsed: " << TIME << " s.\n";
    return 0;
}
