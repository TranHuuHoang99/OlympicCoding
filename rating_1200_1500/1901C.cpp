/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-21 15:28:32
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int n;
    cin >> n;
    int min_val = INT32_MAX;
    int max_val = 0;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        min_val = min(min_val, val);
        max_val = max(max_val, val);
    }
    vector<int> ret;
    while (min_val < max_val) {
        ret.push_back(min_val % 2);
        min_val = (min_val + ret.back()) >> 1;
        max_val = (max_val + ret.back()) >> 1;
    }
    cout << ret.size() << '\n';
    if (!ret.empty() && ret.size() <= n) {
        for (int r : ret) cout << r << ' ';
        cout << '\n';
    }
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






