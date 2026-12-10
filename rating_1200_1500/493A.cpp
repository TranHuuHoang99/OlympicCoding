/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-10 07:19:32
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

struct node {
    string club_name;
    int player_number;
    int minute;
};
void solve(void) {
    string home, away;
    cin >> home >> away;
    int n;
    cin >> n;
    vector<node> ret;
    set<pair<int, char>> save;
    set<pair<int,char>> save_red;
    for (int i = 1; i <= n; i++) {
        int m, p_n;
        char h_a, y_r;
        cin >> m >> h_a >> p_n >> y_r;
        string c_name = "";
        if (h_a == 'h') {
            c_name = home;
        } else {
            c_name = away;
        }
        if (y_r == 'r') {
            auto it = save_red.find({p_n, h_a});
            if (it != save_red.end()) continue;
            ret.push_back(node{c_name, p_n, m});
            save_red.insert({p_n, h_a});
            continue;
        }
        auto it = save.find({p_n, h_a});
        if (it != save.end()) {
            auto it = save_red.find({p_n, h_a});
            if (it != save_red.end()) continue;
            ret.push_back(node{c_name, p_n, m});
            save_red.insert({p_n, h_a});
        } else {
            save.insert({p_n, h_a});
        }
    }
    for (node r : ret)
        cout << r.club_name << ' ' << r.player_number << ' ' << r.minute << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





