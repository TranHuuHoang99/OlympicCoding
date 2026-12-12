/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-12 09:16:14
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
    int x;
    cin >> x;
    vector<int> ret;
    ret.push_back(x);
    for (int i = 0; i < 32; i++) {
        int c_val = (int)(1ll << i);
        if (c_val & x) {
            if (c_val < x) {
                x -= c_val;
                ret.push_back(x);
            }
        }
    }
    for (int i = 31; i >= 0; i--) {
        int val = (int)(1ll << i);
        if (val < x) {
            x -= val;
            ret.push_back(x);
        }
    }
    cout << ret.size() << '\n';
    for (int r : ret) cout << r << ' ';
    cout << '\n';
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





