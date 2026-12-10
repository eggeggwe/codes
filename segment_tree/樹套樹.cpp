// CDQ分治: 三維偏序計數。先依第一維排序，分治只算「左半→右半」的貢獻，合併時依第二維排序，第三維用BIT。O(nlog²n)
// n個點各有(a,b,c)。f(i)=滿足 aj<=ai 且 bj<=bi 且 cj<=ci 且 j≠i 的 j 的個數
// 輸入: n k (k=屬性最大值, 所有 a,b,c 需在 1..k)，接著 n 行 a b c
// 輸出: n 行，第 d 行(d=0..n-1)輸出「恰好 f(i)=d 的 i 有幾個」。不是輸出每個點自己的f
// 重複點: 去重後指向同組最後一個代表點，才算得到「相同點互相支配」；想要每個點自己的f，讀 b[new_id[i]]
// 變形: 動態逆序對(刪除時間當第一維); 離線矩形查和(查詢拆4個前綴,時間為一維); CDQ優化DP(先左→左對右→再右,三維LIS)
#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;
#define N 1000010
typedef long long ll;

int n,k;

struct point{
    int x,y,z,id;
}p[N];

int new_id[N],c[N<<2],b[N],f[N];
bool cmp1(point a,point b)
{
    if(a.x!=b.x)
    return a.x<b.x;
    if(a.y!=b.y)
    return a.y<b.y;
    return a.z<b.z;
}

bool cmp2(point a,point b)
{
    if(a.y!=b.y)
    return a.y<b.y;
    if(a.z!=b.z)
    return a.z<b.z;
    return a.x<b.x;
}

int lowbit(int x)
{
    return x&(-x);
}

void add(int x,int v)
{
    while(x<=k)
    {
        c[x]+=v,x+=lowbit(x);
    }
}

int sum(int x)
{
    int ans = 0;
    while(x)
    {
        ans+=c[x];
        x-=lowbit(x);
    }
    return ans;
}

void cdq(int l,int r)
{
    if(l == r)return;
    int mid = (l+r)>>1;
    cdq(l,mid);
    cdq(mid+1,r);
    sort(p+l,p+1+r,cmp2);
    for(int i = l;i<=r;i++)
    {
        if(p[i].x<=mid)
        {
            add(p[i].z,1);
        }else{
            b[p[i].id]+=sum(p[i].z);
        }
    }
    for(int i = l;i<=r;i++)
    {
        if(p[i].x<=mid)
            add(p[i].z,-1);
    }
}



int main()
{
    cin >>n >> k;
    for(int i = 1;i<=n;i++)
    {
        int a,b,c;
        cin >> a >> b >> c;
        p[i].x = a;
        p[i].y = b;
        p[i].z = c;
        p[i].id = i;
    }
    sort(p+1,p+n+1,cmp1);
    for(int i = 1;i<=n;)
    {
        int j = i+1;
        while(j<=n&&p[i].x==p[j].x&&p[i].y==p[j].y&&p[i].z==p[j].z)
            j++;
        while(i<j)
            new_id[p[i].id] = p[j-1].id,i++;
    }
    for(int i=1;i<=n;i++)
		p[i].x=i;
    cdq(1,n);
    for(int i = 1;i<=n;i++)
        f[b[new_id[p[i].id]]]++;
    for(int i = 0;i<n;i++)
        cout << f[i] << endl;
}
