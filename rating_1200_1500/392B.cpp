/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-05 11:23:49
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

int cost[4][4];
int n;
int f[10010][4][4];
void solve(void) {
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            cin >> cost[i][j];
        }
    }
    cin >> n;
    for (int i = 0; i <= n; i++) {
        for (int j = 1; j <= 3; j++) {
            for (int k = 1; k <= 3; k++) {
                f[i][j][k] = LLONG_MAX;
            }
        }
    }
    for (int src = 1; src <= 3; src++) {
        for (int des = 1; des <= 3; des++) {
            if (src == des) continue;
            int aux = 6 - src - des;
            f[1][src][des] = min(cost[src][des], cost[src][aux] + cost[aux][des]);
        }
    }
    for (int i = 1; i < n; i++) {
        for (int src = 1; src <= 3; src++) {
            for (int des = 1; des <= 3; des++) {
                if (src == des) continue;
                int aux = 6 - src - des;
                if (f[i][src][aux] != LLONG_MAX && f[i][aux][des] != LLONG_MAX) {
                    int val = f[i][src][aux] + f[i][aux][des] + cost[src][des];
                    f[i+1][src][des] = min(f[i+1][src][des], val);
                }
                if (f[i][src][des] != LLONG_MAX && f[i][des][src] != LLONG_MAX) {
                    int val = f[i][src][des] + cost[src][aux] + f[i][des][src] + cost[aux][des] + f[i][src][des];
                    f[i+1][src][des] = min(f[i+1][src][des], val);
                }
            }
        }
    }
    cout << f[n][1][3] << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






