/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-16 11:15:44
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int n, k;
    cin >> n >> k;
    vector<int> a(n+10,0);
    vector<int> pref(n+10,0);
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        a[val] += 1;
    }
    for (int i = 1; i <= n; i++) {
        pref[i] = pref[i-1] + a[i];
    }
    for (int i = n; i >= 1; i--) {
        int invalid_cnt = pref[min(i*4-1, n)];
        int valid_cnt = 0;
        if (i <= n) valid_cnt += a[i];
        if (i*2 <= n) valid_cnt += a[i*2];
        if (i*3 <= n) valid_cnt += a[i*3];
        if (invalid_cnt - valid_cnt > k) continue;
        cout << i << '\n';
        return;
    }
    cout << 1 << '\n';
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






