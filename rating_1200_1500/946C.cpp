/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-08 07:22:33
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
    string str;
    cin >> str;
    int n = str.size();
    string ret = str;
    int c_pos = 0;
    for (int i = 0; i <= 25; i++) {
        if (i == 0) {
            int idx = -1;
            for (int j = c_pos; j < n; j++) {
                if (str[j] == char(i+'a')) {
                    idx = j;
                    break;
                }
            }
            if (idx == -1) {
                cout << -1 << '\n';
                return;
            }
            c_pos = idx + 1;
            continue;
        }
        int idx = -1;
        for (int j = c_pos; j < n; j++) {
            if (str[j] <= char(i+'a')) {
                idx = j;
                break;
            }
        }
        if (idx == -1) {
            cout << -1 << '\n';
            return;
        }
        ret[idx] = char(i+'a');
        c_pos = idx + 1;
    }
    cout << ret << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





