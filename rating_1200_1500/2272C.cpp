/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-13 10:51:02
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
    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    auto bin_search = [&](int k) -> bool {
        vector<vector<int>> f(n, vector<int>(2, INT32_MAX));
        f[0][0] = 0; // a[0] is not painted yet
        f[0][1] = 1; // a[0] is painted with j is smaller than a[1]
        for (int i = 0; i < n-1; i++) {
            int d = a[i+1] - a[i];
            if (d <= k) {
                f[i+1][1] = min(f[i][0], f[i][1]);
            } else if (d <= 2 * k) {
                int min_val = min(f[i][0], f[i][1]);
                if (min_val != INT32_MAX) f[i+1][1] = min_val + 1; // need one aux
                f[i+1][0] = f[i][1];
            } else {
                if (f[i][0] != INT32_MAX) {
                    f[i+1][1] = min(f[i+1][1], f[i][0] + 2); // need two aux to connect
                    f[i+1][0] = min(f[i+1][0], f[i][0] + 1);
                }
                if (f[i][1] != INT32_MAX) {
                    f[i+1][1] = min(f[i+1][1], f[i][1] + 1); // need one aux to connect
                    f[i+1][0] = min(f[i+1][0], f[i][1]);
                }
            }
        }
        return f[n-1][1] <= x;
    };
    int left = 1;
    int right = 1e9;
    int ret = 1;
    while (left <= right) {
        int mid = (left+right)>>1;
        if (bin_search(mid)) {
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





