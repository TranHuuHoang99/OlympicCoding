/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-01 09:17:47
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 998244353;
void solve(void) {
    int n;
    cin >> n;
    vector<vector<int>> adj(n+10);
    for (int i = 1; i <= n-1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    string str1, str2;
    cin >> str1 >> str2;
    vector<int> a(n+10);
    vector<int> b(n+10);
    for (int i = 0; i < n; i++) {
        a[i+1] = str1[i] - '0';
        b[i+1] = str2[i] - '0';
    }
    vector<int> c(n+10,0);
    vector<int> k(n+10,0);
    vector<int> dep(n+10, 0);
    int max_dep = 0;
    auto dfs = [&](auto& self, int u, int parent) -> void {
        int expected_k = a[u] ^ b[u] ^ c[u];
        k[u] = expected_k & 1;
        int sum_cur_bit = a[u] + c[u] + k[u];
        for (int v : adj[u]) {
            if (v == parent) continue;
            if (sum_cur_bit > 1) {
                c[v] = 1;
            }
            dep[v] = dep[u] + 1;
            max_dep = max(max_dep, dep[v]);
            self(self, v, u);
        }
    };
    dfs(dfs, 1, 1);
    vector<vector<int>> layers(max_dep+1);
    for (int i = 1; i <= n; i++) {
        layers[dep[i]].push_back(i);
    }
    int ret = 0;
    int pow_val = 1;
    for (int i = 0; i <= max_dep; i++) {
        int k0 = k[layers[i][0]];
        for (int e : layers[i]) {
            if (k0 != k[e]) {
                cout << -1 << '\n';
                return;
            }
        }
        if (k0 == 1) {
            ret = (ret % mod + pow_val % mod) % mod;
        }
        pow_val = (pow_val % mod * 2 % mod) % mod;
    }
    cout << ret << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int i = 1; i <= t; i++) {
        solve();
    }
    return 0;
}






