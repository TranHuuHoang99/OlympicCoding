/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-08 06:14:18
**************************************************************************
*/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#define int long long
#define pi acos(-1.0)
using namespace std;
using namespace __gnu_pbds;
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;

void solve(void) {
    int n;
    cin >> n;
    vector<string> a(n+10);
    vector<vector<int>> adj(n+10);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        a[i] = " " + a[i];
    }
    for (int i = 1; i <= n; i++) {
        for (int j = i+1; j <= n; j++) {
            if (a[i][j] == '1') {
                adj[i].push_back(j);
            } else {
                adj[j].push_back(i);
            }
        }
    }
    stack<int> st;
    vector<bool> visited(n+10, false);
    auto dfs = [&](auto& self, int u) -> void {
        visited[u] = true;
        for (int v : adj[u]) {
            if (visited[v]) continue;
            self(self, v);
        }
        st.push(u);
    };
    // topo sort
    for (int u = 1; u <= n; u++) {
        if (visited[u]) continue;
        dfs(dfs, u);
    }
    while (!st.empty()) {
        cout << st.top() << ' ';
        st.pop();
    }
    cout << '\n';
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





