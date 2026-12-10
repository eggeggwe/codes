#include<bits/stdc++.h>
using namespace std;
#define int long long
#define x first
#define y second

int n;
vector<pair<int,int> > p;
vector<pair<int ,int> > tmp;

bool cmp(pair<int,int> a, pair<int,int> b){
    return a.y < b.y;
}
int dis(pair<int,int> a, pair<int,int> b){
    return ((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y));
}
#define m (l + r) / 2
int cqd(int l, int r){
    if(r - l == 1)return 9223372036854775807;
    int d = min(cqd(l,m),cqd(m,r));
    tmp.clear();
    for(int i = l; i < r; i++){
        if((p[i].x - p[m].x)*(p[i].x - p[m].x) < d){
            tmp.push_back(p[i]);
        }
    }

    sort(tmp.begin(),tmp.end(),cmp);
    for(int i = 0; i < tmp.size(); i++){
        for(int j = i + 1; j < tmp.size(); j++){
            if((tmp[i].y - tmp[j].y)*(tmp[i].y - tmp[j].y)) > d){
                break;

            }
            d = min(d, dis(tmp[i],tmp[j]));
        }
    }
    return d;

}

signed main(){
    while(cin >> n){
        p.clear();
        tmp.clear();
        int x, y;
        for(int i = 0; i < n; i++){
            cin >> x >> y;
            p.push_back(make_pair(x,y));
        }
        sort(p.begin(),p.end());
        cout << cqd(0,n) << '\n';
    }

}
