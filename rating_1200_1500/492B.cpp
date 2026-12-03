/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-03 07:01:31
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

const int N = 1e3+10;
int n, l;
double a[N];
bool check(double target) {
    double cover = 0.0f;
    for (int i = 1; i <= n; i++) {
        if (a[i] - target <= cover) {
            cover = a[i] + target;
        } else {
            return false;
        }
    }
    return a[n] + target >= double(l);
}
void solve(void) {
    cin >> n >> l;
    for (int i = 1; i <= n; i++) cin >> a[i];
    sort(a+1, a+1+n);
    double left = 0.0;
    double right = 1.0f * 1e9;
    for (int i = 0; i < 100; i++) {
        double mid = (left+right)/2.0f;
        if (check(mid)) {
            right = mid;
        } else {
            left = mid;
        }
    }
    cout << setprecision(9) << fixed << right << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





