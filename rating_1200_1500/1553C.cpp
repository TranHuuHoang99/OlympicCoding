/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-03 07:36:14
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
    str = " " + str;
    int min_val = 10;
    auto back_track = [&](auto& self, string n_str, int len) -> void {
        if (len == 10) {
            int get_val = 10;
            int first_goals = 0;
            int second_goals = 0;
            for (int i = 1; i <= n; i++) {
                if (n_str[i] == '1') {
                    if (i&1) {
                        first_goals += 1;
                    } else {
                        second_goals += 1;
                    }
                }
                int rem_first_kicks = (10 - i + (i % 2 == 0 ? 1 : 0)) / 2;
                int rem_second_kicks = (10 - i + (i % 2 == 1 ? 1 : 0)) / 2;
                if (first_goals + rem_first_kicks < second_goals || second_goals + rem_second_kicks < first_goals) {
                    get_val = i;
                    break;
                }
            }
            min_val = min(min_val, get_val);
            return;
        }
        if (len + 1 <= 10) {
            if (str[len+1] == '?') {
                n_str[len+1] = '0';
                self(self, n_str, len+1);
                n_str[len+1] = '1';
                self(self, n_str, len+1);
            } else {
                self(self, n_str, len+1);
            }
        }
    };
    back_track(back_track, str, 0);
    cout << min_val << '\n';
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





