#include <bits/stdc++.h>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector <int> a(n + 1);
        for (int i = 0; i < n; i++) cin >> a[i + 1];
        vector <int> l;
        for (int i = 1; i <= n; i++) {
            if (a[i] == 1) {
                l.push_back(i);
                for (int j = i; j <= n; j += i) a[j] = 1 - a[j];
            }
        }
        cout << l.size() << '\n';
        for (auto x: l) {
            cout << x << " ";
        }
        cout << '\n';
    }
    return 0;
}
