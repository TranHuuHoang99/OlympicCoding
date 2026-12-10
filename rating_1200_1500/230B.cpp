/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-10 07:01:44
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
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<bool> is_prime(1e6+2, true);
    set<int> t_prime;
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= 1e6; i++) {
        if (!is_prime[i]) continue;
        t_prime.insert(i * i);
        for (int j = i * i; j <= 1e6; j+=i) {
            is_prime[j] = false;
        }
    }
    for (int e : a) {
        auto it = t_prime.find(e);
        if (it != t_prime.end()) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





