/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-07 05:51:25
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

double get_drop(int p) {
    return 1.0 - p / 100.0;
}
void solve(void) {
    int n;
    cin >> n;
    vector<double> c(n+10), p(n+10);
    for (int i = 1; i <= n; i++) {
        cin >> c[i] >> p[i];
    }
    vector<double> f(n+10, 0.0);
    for (int i = n; i >= 1; i--) {
        f[i] = max(f[i+1], c[i] + get_drop(p[i]) * f[i+1]);
    }
    cout << fixed << setprecision(6) << f[1] << '\n';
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




