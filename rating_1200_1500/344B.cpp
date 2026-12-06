/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-03 08:09:12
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
    int a, b, c;
    cin >> a >> b >> c;
    if (a - b - c > 0 || (a - b - c) % 2 != 0) {
        cout << "Impossible\n";
        return;
    }
    int y = (a - b - c) / (-2);
    int x = b - y;
    if (x < 0) {
        cout << "Impossible\n";
        return;
    }
    int z = c - y;
    if (z < 0) {
        cout << "Impossible\n";
        return;
    }
    if ((x == 0 && y == 0) || (y == 0 && z == 0) || (x == 0 && z == 0)) {
        cout << "Impossible\n";
        return;
    }
    cout << x << ' ' << y << ' ' << z << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





