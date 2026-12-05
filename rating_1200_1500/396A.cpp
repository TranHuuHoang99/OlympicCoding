/*
**************************************************************************
    author     : hoangprodn
    email  	   : thhoang08091999@gmail.com
    local time : 2026-12-05 14:27:08
**************************************************************************
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 1e9+7;
const int maxn = 2e5;
int fact[maxn+5], inv_fact[maxn+5];
int pow(int a, int b) {
    int ret = 1;
    while (b) {
        if (b&1) ret = (ret % mod * a % mod) % mod;
        a = (a % mod * a % mod) % mod;
        b >>= 1;
    }
    return ret;
}
void cal_fact(void) {
    fact[0] = 1;
    for (int i = 1; i <= maxn; i++) {
        fact[i] = (fact[i-1] % mod * i % mod) % mod;
    }
    inv_fact[0] = 1;
    for (int i = 1; i <= maxn; i++) {
        inv_fact[i] = (inv_fact[i-1] % mod * pow(i, mod - 2) % mod) % mod;
    }
}
int ncr(int n, int r) {
    if (r < 0 || r > n) return 0;
    int ret = (fact[n] % mod * inv_fact[r] % mod * inv_fact[n-r] % mod) % mod;
    return ret;
}
void solve(void) {
    int n;
    cin >> n;
    map<int,int> cnt_prime;
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        for (int j = 2; j <= sqrt(val); j++) {
            while (val % j == 0) {
                cnt_prime[j] += 1;
                val /= j;
            }
        }
        if (val > 1) cnt_prime[val] += 1;
    }
    if (n == 1) {
        cout << 1 << '\n';
        return;
    }
    cal_fact();
    int ret = 1;
    for (auto const& [p, k] : cnt_prime) {
        ret = (ret % mod * ncr(n+k-1, n-1) % mod) % mod;
    }
    cout << ret << '\n';
}
signed main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}






