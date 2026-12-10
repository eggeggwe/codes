#include <bits/stdc++.h>
using namespace std;

mt19937 rng;

long long rnd(long long l, long long r){
    return uniform_int_distribution<long long>(l,r)(rng);
}

int main(int argc, char** argv){
    rng.seed(stoul(argv[1]));

    // 根據題目修改以下部分
    int n = rnd(1, 10);
    cout << n << "\n";

    for(int i=0;i<n;i++){
        cout << rnd(-10, 10) << " ";
    }
    cout << "\n";
}

//./gen 378 > input.txt