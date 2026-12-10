// 同餘最短路: 步長可重複用、值域極大(1e18)時，取最小步長x，按「模x的餘數」分類，每類只記最小可達值
// 用途: 用 x,y,z 湊數，問 [1,h] 內能湊出幾個 / 最大湊不出 / 湊出模x餘r的最小花費。本檔: 從1樓起，每次可 +x/+y/+z，數可達樓層
// 用法: 節點 0..x-1 (0-indexed); i->(i+y)%x 權y, i->(i+z)%x 權z; SPFA 從0出發; lenght[i]=餘i的最小可達值
//   答案=Σ (h-lenght[i])/x+1 (h先--; lenght 仍是 INF 的餘數不可達，要排除，否則 h 很大時會 WA)
// 變形: k 種步長→每點 k 條邊; 最大湊不出=max(lenght)-x (須所有餘數皆可達); x 取最小的步長，圖才最小
#include<iostream>
#include<algorithm>
#include<stdio.h>
#include <queue>
#include <cstring>
using namespace std;
using ll = long long;
#define N 500010
struct nice{
    int to,next;
    ll weight;
}edges[N << 1];
ll h,x,y,z;
ll head[N],indexx = 1;
void wirte(int x,int y,ll z)
{
    edges[indexx].weight = z;
    edges[indexx].to = y;
    edges[indexx].next = head[x];
    head[x] = indexx++;
}

queue<int> q;

ll lenght[N],check[N],check_times[N];//length[n][0] indeicate the shortest [1] indeicate the second shortest 
void spfa(){
    memset(check, 0, sizeof(check));
    memset(check_times, 0, sizeof(check_times));
    memset(lenght,0x3f,sizeof(lenght));
    lenght[0] = 0;
    check[0] = 1;
    q.push(0);
    while(!q.empty())
    {
        int now = q.front();
        q.pop();
        check[now] = 0;
        for(int i = head[now]; i; i = edges[i].next)
        {
            int next = edges[i].to;
            if(lenght[next]>lenght[now]+edges[i].weight)
           {
                lenght[next] = lenght[now]+edges[i].weight;
                if(!check[next])
                {
                    check[next] = 1;
                    q.push(next);
                }
            }
        }
    }
}


int main(){
cin >> h >> x >> y >> z;
for(int i = 0;i<x;i++)
{
    wirte(i,(i+y)%x,y);
    wirte(i,(i+z)%x,z);
}
h--;
spfa();
ll ans = 0;
for(int i = 0;i<x;i++)
{
    if(h>=lenght[i]) ans+=(h-lenght[i])/x+1;
    /*claude神奇建議
    if(lenght[i] < 0x3f3f3f3f3f3f3f3fLL && h >= lenght[i]) ans += (h-lenght[i])/x+1;*/
    }
cout << ans<<endl;

return 0;
}
