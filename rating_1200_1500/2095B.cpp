/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-02 11:05:00
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6+10;
vector<int> adj[N];
int dep[N];
bool visited[N];
int prop[N];
void dfs(int u) {
    for (int v : adj[u]) {
        prop[v] += prop[u];
        dfs(v);
    }
}
void solve(void) {
    string str;
    int x;
    cin >> str >> x;
    queue<int> q;
    for (int i = 1; i <= 16; i+=2) {
        visited[i] = true;
        dep[i] = 0;
        q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dep[u] + 1 >= 6) continue;
        if (u - 1 >= dep[u] * 30) {
            int v = u - 1 + 30;
            adj[u].push_back(v);
            dep[v] = dep[u] + 1;
            if (!visited[v]) {
                q.push(v);
                visited[v] = true;
            }
        }
        if (u + 1 <= dep[u] * 30 + 16) {
            int v = u + 1 + 30;
            adj[u].push_back(v);
            dep[v] = dep[u] + 1;
            if (!visited[v]) {
                q.push(v);
                visited[v] = true;
            }
        }
    }
    pair<double,int> ret = {0.0, -1};
    for (int i = 0; i <= 16; i++) {
        for (int j = 0; j <= 166; j++) prop[j] = 0;
        int u = i;
        if (i % 2 == 0) u += 30;
        prop[u] = 1;
        dfs(u);
        int sum_all = 0;
        for (int j = 150; j <= 168; j+=2) {
            sum_all += prop[j];
        }
        int sum_win = prop[152] + prop[158] + prop[164];
        double ans = (double)(double(sum_win) / double(sum_all));
        if (ret.first < ans) {
            ret = {ans, i};
        }
    }
    cout << ret.second << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






