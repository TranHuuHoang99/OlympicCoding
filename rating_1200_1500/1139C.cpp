/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-17 16:47:36
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 1e5+10;
const int mod = 1e9+7;
vector<int> adj[maxn];
int n, k;
int cnt[maxn];
void dfs(int u, int parent) {
    for (int v : adj[u]) {
        if (v == parent) continue;
        dfs(v, u);
        cnt[u] += cnt[v];
    }
    cnt[u] += 1;
}
int pow(int a, int b) {
    int ret = 1;
    while (b) {
        if (b&1) ret = (ret % mod * a % mod) % mod;
        a = (a % mod * a % mod) % mod;
        b >>= 1;
    }
    return ret;
}
void solve(void) {
    cin >> n >> k;
    for (int i = 1; i <= n-1; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        if (c == 1) continue;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int invalid_cnt = 0;
    for (int i = 1; i <= n; i++) {
        if (cnt[i] != 0) continue;
        dfs(i, i);
        int numb = cnt[i];
        invalid_cnt = (invalid_cnt % mod + pow(numb, k) % mod) % mod;
    }
    int total = pow(n, k) % mod;
    int ret = (total - invalid_cnt + mod) % mod;
    cout << ret << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






