/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-17 18:55:44
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int n, k;
    cin >> n >> k;
    vector<pair<int,int>> a(n);
    unordered_map<int,int> cnt;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        a[i] = {val, i};
        cnt[val] += 1;
    }
    sort(a.begin(), a.end(), [&](pair<int,int> l, pair<int,int> r) {
        if (cnt[l.first] != cnt[r.first]) return cnt[l.first] > cnt[r.first];
        return l.first < r.first;
    });
    unordered_map<int,int> cnt_max;
    vector<int> chosen;
    for (auto it : a) {
        if (cnt_max[it.first] < k) {
            cnt_max[it.first] += 1;
            chosen.push_back(it.second);
        }
    }
    int sz = chosen.size();
    vector<int> ret(n, 0);
    for (int i = 0; i < (sz - (sz % k)); i++) {
        ret[chosen[i]] = (i % k) + 1;
    }
    for (int r : ret) cout << r << ' ';
    cout << '\n';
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






