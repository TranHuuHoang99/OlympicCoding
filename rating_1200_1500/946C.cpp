/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-10 06:46:51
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
    string s;
    cin >> s;
    int n = s.size();
    int c_pos = 0;
    for (char c = 'a'; c <= 'z'; c++) {
        bool valid = false;
        for (int i = c_pos; i < n; i++) {
            if (s[i] <= c) {
                valid = true;
                s[i] = c;
                c_pos = i+1;
                break;
            }
        }
        if (!valid) {
            cout << -1 << '\n';
            return;
        }
    }
    cout << s << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





