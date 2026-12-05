/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-05 10:27:46
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    string str;
    cin >> str;
    int n = str.size();
    str = " " + str;
    vector<int> ret(n+10);
    int left = 1;
    int right = n;
    for (int i = 1; i <= n; i++) {
        if (str[i] == 'l') {
            ret[right--] = i;
        } else {
            ret[left++] = i;
        }
    }
    for (int i = 1; i <= n; i++) cout << ret[i] << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






