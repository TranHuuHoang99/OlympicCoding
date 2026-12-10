/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-10 07:57:45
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
    int n, m, k;
    cin >> n >> m >> k;
    int min_edge = n - 1;
    int max_edges = n * (n-1) / 2;
    if (m < min_edge || m > max_edges) {
        cout << "NO\n";
        return;
    }
    int min_d;
    if (n == 1) {
        min_d = 0;
    } else if (m == max_edges) {
        min_d = 1;
    } else {
        min_d = 2;
    }

    if (min_d < k-1) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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





