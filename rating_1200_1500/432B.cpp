/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-02 17:11:56
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5+10;
int n;
int x[N], y[N];
int home[N], pref_home[N];
int ret_home[N], ret_away[N];
void solve(void) {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> x[i] >> y[i];
        home[x[i]] += 1;
    }
    for (int i = 1; i <= n; i++) {
        ret_home[i] = n - 1;
        ret_home[i] += home[y[i]];
        ret_away[i] = n - 1 - home[y[i]];
        cout << ret_home[i] << ' ' << ret_away[i] << '\n';
    }
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






