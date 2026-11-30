/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-11-30 14:23:04
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5+10;
int n;
int d[N];
void solve(void) {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> d[i];
    int left = 0;
    int right = n+1;
    int sum_left = 0;
    int sum_right = 0;
    int ret = 0;
    while (left < right) {
        if (sum_left == sum_right) {
            ret = max(ret, sum_left);
            sum_left += d[++left];
        } else if (sum_left < sum_right) {
            sum_left += d[++left];
        } else {
            sum_right += d[--right];
        }
    }
    cout << ret << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






