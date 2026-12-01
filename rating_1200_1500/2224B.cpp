/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-01 06:04:28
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
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    sort(a.begin(), a.end());
    swap(a[0], a[n-1]);
    sort(a.begin()+1, a.end());
    vector<int> un_first;
    vector<int> rest_ele;
    for (int i = 1; i < n; i++) {
        if (!un_first.empty() && un_first.back() == a[i]) {
            rest_ele.push_back(a[i]);
        } else {
            un_first.push_back(a[i]);
        }
    }
    vector<int> b;
    b.push_back(a[0]);
    for (int e : un_first) b.push_back(e);
    for (int e : rest_ele) b.push_back(e);
    int cur_mex = 0;
    int max_val = 0;
    set<int> s;
    int ret = 0;
    for (int i = 0; i < n; i++) {
        s.insert(b[i]);
        max_val = max(max_val, b[i]);
        while (s.find(cur_mex) != s.end()) cur_mex += 1;
        ret += max_val + cur_mex;
    }
    cout << ret << '\n';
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





