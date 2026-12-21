/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-21 20:18:54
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
    int n, k;
    cin >> n >> k;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    vector<int> left(n), right(n);
    left[0] = a[0];
    for (int i = 1; i < n; i++) left[i] = max(a[i], left[i-1] + a[i]);
    right[n-1] = a[n-1];
    for (int i = n-2; i >= 0; i--) right[i] = max(a[i], right[i+1] + a[i]);
    int ret = LLONG_MIN;
    if (k % 2 == 0) {
        for (int i = 0; i < n; i++) ret = max(ret, left[i] + right[i] - a[i]);
    } else {
        for (int i = 0; i < n; i++) ret = max(ret, left[i] + right[i] - a[i] + b[i]);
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





