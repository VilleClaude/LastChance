#include <bits/stdc++.h>
#define For(i,a,b) for(int i = a; i <= b; i++)
#define ll long long

using namespace std;
const int N = 2e5 + 7;

int n, q;
struct edges {
    int u, v, w;
} e[N];

bool cmp(const edges &a, const edges &b) {
    return a.w < b.w;
}

struct query {
    int v;
    ll k;
} que[N];

int low[N], high[N], ans_idx[N];
int a[N], par[N], rnk[N];
ll sz[N];
vector<int> bucket[N]; 

int Find(int u) {
    return u == par[u] ? u : par[u] = Find(par[u]);
}

void Join(int u, int v) {
    u = Find(u);
    v = Find(v);
    if (u == v) return;
    if (rnk[u] < rnk[v]) swap(u, v);
    par[v] = u;
    sz[u] += sz[v];
    if (rnk[u] == rnk[v]) rnk[u]++;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin >> n >> q;
    For (i, 1, n) cin >> a[i];
    For (i, 1, n - 1) {
        cin >> e[i].u >> e[i].v >> e[i].w;
    }

    sort(e + 1, e + n, cmp);
    e[0].w = 0;

    For (i, 1, q) {
        cin >> que[i].v >> que[i].k;
        low[i] = 0;
        high[i] = n - 1;
        ans_idx[i] = -1;
    }

    while (true) {
        bool active = false;
        For (i, 1, q) {
            if (low[i] <= high[i]) {
                int mid = (low[i] + high[i]) >> 1;
                bucket[mid].push_back(i);
                active = true;
            }
        }
        if (!active) break;

        For (i, 1, n) {
            par[i] = i;
            sz[i] = a[i];
            rnk[i] = 0;
        }
        For (mid, 0, n - 1) {
            if (mid > 0) Join(e[mid].u, e[mid].v);
            for (int id : bucket[mid]) {
                if (sz[Find(que[id].v)] >= que[id].k) {
                    ans_idx[id] = mid;
                    high[id] = mid - 1;
                } else {
                    low[id] = mid + 1;
                }
            }
            bucket[mid].clear();
        }
    }

    For (i, 1, q) {
        if (ans_idx[i] == -1) cout << -1 << '\n';
        else cout << e[ans_idx[i]].w << '\n';
    }

    return 0;
}
