#include <bits/stdc++.h>
using namespace std;

int main(int argc,char** argv){
    mt19937 rng(stoul(argv[1]));

    int n = 1+rng()%8;
    cout << n << '\n';

    for(int i=0;i<n;i++){
        cout << int(rng()%21)-10 << ' ';
    }
    cout << '\n';
}