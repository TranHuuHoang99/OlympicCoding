/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-02 17:12:13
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
    vector<int> one_pos;
    int len = -1;
    for (int i = 1; i <= n; i++) {
        if (str[i] == '0') {
            len = n - i + 1;
            break;
        }
    }
    if (len == -1) {
        cout << 1 << ' ' << n << ' ' << 1 << ' ' << 1 << '\n';
        return;
    }
    pair<int,int> ret = {-1, -1};
    string max_xor = "";
    for (int i = 1; i+len-1 <= n; i++) {
        string sub = " " + string(n - len, '0') + str.substr(i, len);
        string cur_xor = " ";
        for (int j = 1; j <= n; j++) {
            cur_xor += (sub[j] != str[j] ? '1' : '0');
        }
        if (ret.first == -1 || cur_xor > max_xor) {
            max_xor = cur_xor;
            ret = {i, i + len - 1};
        }
    }
    cout << 1 << ' ' << n << ' ' << ret.first << ' ' << ret.second << '\n';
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






