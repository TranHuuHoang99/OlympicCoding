/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-08 14:36:41
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 1e5;
int n;
int ret[maxn+10];
bool is_prime[maxn+10];
void solve(void) {
    cin >> n;
    for (int i = 2; i <= maxn; i++) {
        is_prime[i] = true;
    }
    int cur_val = 0;
    for (int i = 2; i <= maxn; i++) {
        if (is_prime[i]) {
            ret[i] = ++cur_val;
            for (int j = i * i; j <= maxn; j+=i) {
                is_prime[j] = false;
                if (ret[j] == 0) {
                    ret[j] = cur_val;
                }
            }
        }
    }
    for (int i = 2; i <= n; i++) cout << ret[i] << ' ';
    cout << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






