/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-16 10:20:17
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int n, x;
    cin >> n >> x;
    vector<int> a(n+10);
    for (int i = 1; i <= n; i++) cin >> a[i];
    int left = 1;
    int right = 1e9;
    int ret = 1;
    auto check = [&](int k) -> bool {
        vector<vector<int>> f(n+10, vector<int>(2, INT32_MAX));
        f[1][0] = 0;
        f[1][1] = 1;
        for (int i = 1; i < n; i++) {
            int diff_val = a[i+1] - a[i];
            if (diff_val <= k) {
                f[i+1][1] = min(f[i][0], f[i][1]);
                f[i+1][0] = min(f[i+1][0], f[i][1]);
            } else if (diff_val <= 2 * k) {
                if (f[i][0] != INT32_MAX) {
                    f[i+1][1] = min(f[i+1][1], f[i][0] + 1);
                    f[i+1][0] = min(f[i+1][0], f[i][0] + 1);
                }
                if (f[i][1] != INT32_MAX) {
                    f[i+1][1] = min(f[i+1][1], f[i][1] + 1);
                    f[i+1][0] = min(f[i+1][0], f[i][1]);
                }
            } else {
                if (f[i][0] != INT32_MAX) {
                    f[i+1][1] = min(f[i+1][1], f[i][0] + 2);
                    f[i+1][0] = min(f[i+1][0], f[i][0] + 1);
                }
                if (f[i][1] != INT32_MAX) {
                    f[i+1][1] = min(f[i+1][1], f[i][1] + 1);
                    f[i+1][0] = min(f[i+1][0], f[i][1]);
                }
            }
        }
        return f[n][1] <= x;
    };
    while (left <= right) {
        int mid = (left+right)>>1;
        if (check(mid)) {
            ret = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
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






