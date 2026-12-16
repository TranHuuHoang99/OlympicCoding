/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-16 15:32:16
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

void solve(void) {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    map<int,int> cnt;
    vector<int> temp(k);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) cin >> temp[j];
        reverse(temp.begin(), temp.end());
        int val = 0;
        for (int j = 0; j < k; j++) {
            if (temp[j]) val += (int)(1ll << j);
        }
        cnt[val] += 1;
        a[i] = val;
    }
    for (int e : a) {
        for (int mask = 0; mask < (1ll << k); mask++) {
            int cnt_one = 0;
            for (int i = 0; i < k; i++) {
                if (e & (1ll << i)) cnt_one += 1;
            }
            int cnt_zero = 0;
            for (int i = 0; i < k; i++) {
                if ((e & (1ll << i)) && !(mask & (1ll << i))) cnt_zero += 1;
            }
            if (cnt_one != cnt_zero) continue;
            if (cnt.find(mask) != cnt.end()) {
                cout << "YES\n";
                return;
            }
        }
    }
    cout << "NO\n";
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






