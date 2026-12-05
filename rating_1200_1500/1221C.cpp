/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-05 13:40:12
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int c, m, x;
    cin >> c >> m >> x;
    int total = c + m + x;
    int min_full = min({c, m, x});
    c -= min_full;
    m -= min_full;
    x -= min_full;
    if (c == 0 || m == 0) {
        cout << min_full << '\n';
        return;
    }
    int remain = total - 3 * min_full;
    int min_val = min(c, m);
    int left = 0;
    int right = min_val;
    int ret = 0;
    while (left <= right) {
        int mid = (left+right)>>1;
        if (mid * 3 <= remain) {
            ret = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    cout << ret + min_full << '\n';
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






