/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-10 06:53:19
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
    vector<int> is_prime(n+10, true);
    vector<int> color(n+10, 0);
    int c_color = 0;
    // Sieve of Eratosthenes
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            color[i] = ++c_color;
            for (int j = i * i; j <= n; j+=i) {
                is_prime[j] = false;
                color[j] = c_color;
            }
        }
    }
    for (int i = 2; i <= n; i++) cout << color[i] << ' ';
    cout << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}





