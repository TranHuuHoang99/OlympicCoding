/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-06 08:08:07
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

int n;
int a[4][4];
int f[50][4][4];
void solve(void) {
    for (int i = 1; i <= 3; i++) {
        for (int j = 1; j <= 3; j++) {
            cin >> a[i][j];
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
    // base case, one disk can be moved without aux
    for (int i = 1; i <= n; i++) {
        for (int src = 1; src <= 3; src++) {
            for (int des = 1; des <= 3; des++) {
                if (src == des) continue;
                int move_direct = a[src][des];
                int aux = 6 - src - des;
                int move_via_aux = a[src][aux] + a[aux][des];
                f[1][src][des] = min(move_direct, move_via_aux);
            }
        }
    }
    for (int i = 1; i < n; i++) {
        for (int src = 1; src <= 3; src++) {
            for (int des = 1; des <= 3; des++) {
                if (src == des) continue;
                int aux = 6 - src - des;
                // case move i number of disks to aux and move directly (i+1)'th disk to des
                // and move all disk from aux to des
                if (f[i][src][aux] != LLONG_MAX && f[i][aux][des] != LLONG_MAX) {
                    f[i+1][src][des] = min(f[i+1][src][des], f[i][src][aux] + a[src][des] + f[i][aux][des]);
                }
                // call A is i number of disks
                // case move A from src -> des, move (i+1)'th disk from src -> aux
                // move A from des -> src, move (i+1)'th disk from aux -> des, move A from src -> des
                if (f[i][src][des] != LLONG_MAX && f[i][des][src] != LLONG_MAX) {
                    f[i+1][src][des] = min(f[i+1][src][des], 2 * f[i][src][des] + f[i][des][src] + a[src][aux] + a[aux][des]);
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






