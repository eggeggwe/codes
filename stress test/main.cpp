#include <bits/stdc++.h>
using namespace std;
//給定一個長度為 \(N\) 的整數陣列 \(A\)
//請找出一個非空的連續子陣列，使得其總和最大。
int main(){
    int n;
    cin >> n;

    long long cur=0, ans=0, x;

    while(n--){
        cin >> x;
        cur = max(0LL, cur+x);
        ans = max(ans, cur);
    }

    cout << ans << '\n';
}