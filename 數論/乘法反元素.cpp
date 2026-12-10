#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#ifdef __SIZEOF_INT128__
inline ll mul_mod(ll a, ll b, ll m) {
    return (ll)((__int128)a * b % m);
}
#else
inline ll mul_mod(ll a, ll b, ll m) {
    ll res = 0; a %= m;
    while (b) {
        if (b & 1) res = (res + a >= m ? res + a - m : res + a);
        a = (a + a >= m ? a + a - m : a + a);
        b >>= 1;
    }
    return res;
}
#endif

// ==========================================
// 2. 單點乘法逆元 (利用擴展歐幾里得 exgcd)
// 適用條件：只需 gcd(a, m) == 1，模數 m 可以是任意合數
// ==========================================
ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) { x = 1; y = 0; return a; }
    ll g = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return g;
}

ll inv_exgcd(ll a, ll m) {
    ll x, y;
    ll g = exgcd(a, m, x, y);
    if (g != 1) return -1; // gcd != 1，無逆元
    return (x % m + m) % m;
}

// ==========================================
// 3. 線性預處理 1 ~ n 的所有逆元 (O(n))
// 適用條件：模數 p 為質數，n < p
// ==========================================
const int MAXN = 3000005;
int inv[MAXN];

void init_linear_inv(int n, int p) {
    inv[1] = 1;
    for (int i = 2; i <= n; ++i) {
        inv[i] = (int)(1LL * (p - p / i) * inv[p % i] % p);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    if (cin >> n >> p) {
        init_linear_inv(n, p);
        for (int i = 1; i <= n; ++i) {
            cout << inv[i] << "\n";
        }
    }
    return 0;
}
