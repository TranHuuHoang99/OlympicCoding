/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-05 13:29:14
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    int m;
    cin >> m;
    vector<int> q(m);
    for (int i = 0; i < m; i++) cin >> q[i];
    vector<int> pref(n);
    for (int i = 0; i < n; i++) {
        if (i == 0) {
            pref[i] = a[i];
        } else {
            pref[i] = pref[i-1] + a[i];
        }
    }
    for (int e : q) {
        int ret = lower_bound(pref.begin(), pref.end(), e) - pref.begin() + 1;
        cout << ret << '\n';
    }
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






