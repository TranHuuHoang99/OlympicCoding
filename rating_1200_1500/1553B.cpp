/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-08 05:55:31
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
    string s, t;
    cin >> s >> t;
    int n = s.size();
    int m = t.size();
    vector<int> pos;
    for (int i = 0; i < n; i++) {
        if (s[i] == t[0]) {
            pos.push_back(i);
        }
    }
    for (int p : pos) {
        for (int len = 0; len + p < n && len + 1 <= m; len++) {
            string ret = "";
            int i = p;
            while (i <= p + len) {
                ret += s[i++];
            }
            i = p + len - 1;
            while (i >= 0 && ret.size() < m) {
                ret += s[i--];
            }
            if (ret == t) {
                cout << "yes\n";
                return;
            }
        }
    }
    cout << "no\n";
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





