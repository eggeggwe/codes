// 樹剖: 重兒子優先DFS，使每條重鏈、每棵子樹的dfs序連續→路徑/子樹變成序列區間，配線段樹(懶標)。路徑跨O(logn)條鏈
// 用法: dfs1(root,0,1); dfs2(root,root); build(1,1,n); addRange/sumRange(x,y)=路徑加/和; addSon/sumSon(x)=子樹加/和 (點1起,mod p)
// 路徑: 兩點鏈頂較深者先跳,最後同鏈查一段; 跳完較淺的點=LCA; 子樹=[id[x],id[x]+siz[x]-1]
// 變形: 邊權→權值放較深端點,最後一段查[id[x]+1,id[y]]; 換根子樹查詢; 線段樹換成別的merge(7.8)可維護顏色段數、最大子段和等
#include<iostream>
#include<algorithm>
#include<stdio.h>
using namespace std;
typedef long long ll;
#define N 400010
struct nice{
    int to,next;
}edges[N << 1];
int n,m,r,p;
int head[N],index = 1;
void wirte(int x,int y)
{
    edges[index].to = y;
    edges[index].next = head[x];
    head[x] = index++;
}
int w[N],wt[N];
int lenght[N],check[N],size[N],depth[N];
int son[N],id[N],fa[N],cnt,top[N];
//重兒子，新編號，父親，count，鍊的頂端

//線段數
long long a[N<<2], lazy[N<<2];
long long res = 0;//查詢答案
void pushdown(int rt,int len)
{
    lazy[rt<<1]+=lazy[rt];
    lazy[rt<<1|1]+=lazy[rt];//rt<<1是偶數 所以在or1就等於是加一 but faster
    a[rt<<1]+=lazy[rt]*(len-(len>>1));
    a[rt<<1|1]+=lazy[rt]*(len>>1);
    a[rt<<1]%=p;
    a[rt<<1|1]%=p;
    lazy[rt]=0;
}

void build(int rt,int l,int r)
{
    if(l==r){
        a[rt]=wt[l]%p;
        if(a[rt]>p)a[rt]%=p;
        return;
    }
    int mid=(l+r)>>1;
    build(rt<<1,l,mid);
    build(rt<<1|1,mid+1,r);
    a[rt]=(a[rt<<1]+a[rt<<1|1])%p;
}

void qurey(int rt,int l,int r,int L,int R)
{
    if(L<=l && r<=R)
    {
        res+=a[rt];
        res%=p;
        return;
    }else{
        if(lazy[rt])pushdown(rt,r-l+1);
        int mid=(l+r)>>1;
        if(L<=mid)qurey(rt<<1,l,mid,L,R);
        if(mid<R)qurey(rt<<1|1,mid+1,r,L,R);
    }
}

void update(int rt,int l,int r,int L,int R,int k)
{
    if(L<=l && r<=R)
    {
        lazy[rt] = (lazy[rt]+k)%p;
        a[rt] = (a[rt]+(long long)k*(r-l+1))%p;
    }else{
        if(lazy[rt])pushdown(rt,r-l+1);
        int mid=(l+r)>>1;
        if(L<=mid)update(rt<<1,l,mid,L,R,k);
        if(mid<R)update(rt<<1|1,mid+1,r,L,R,k);
        a[rt]=(a[rt<<1]+a[rt<<1|1])%p;
    }
}
//============================================================================
int sumRange(int x,int y)
{
    long long ans = 0;
    while(top[x]!=top[y])
    {
        if(depth[top[x]]<depth[top[y]])swap(x,y);
        res = 0;
        qurey(1,1,n,id[top[x]],id[x]);//ans加上x點到鍊頂端的區間和
        ans+=res;
        ans%=p;
        x=fa[top[x]];//移動x點
    }
    //在同條鍊上
    if(depth[x]>depth[y])swap(x,y);
    res = 0;
    qurey(1,1,n,id[x],id[y]);
    ans+=res;
    return ans%p;
}

void addRange(int x,int y,int k)
{
    k%=p;
    while(top[x]!=top[y])
    {
        if(depth[top[x]]<depth[top[y]])swap(x,y);
        update(1,1,n,id[top[x]],id[x],k);
        x=fa[top[x]];
    }
    if(depth[x]>depth[y])swap(x,y);
    update(1,1,n,id[x],id[y],k);
}

int sumSon(int x)
{
    res = 0;
    qurey(1,1,n,id[x],id[x]+size[x]-1);//子樹編號是連續的
    return res;
}

void addSon(int x,int k)
{
    update(1,1,n,id[x],id[x]+size[x]-1,k);
}
//================================================================
void dfs1(int x,int f,int deep)
{
    depth[x] = deep;
    fa[x] = f;
    size[x] = 1;
    int maxson = -1;//找重兒子
    for(int i = head[x]; i; i = edges[i].next){
        int next = edges[i].to;
        if(next!=f)
        {
            dfs1(next, x, deep+1);
            size[x] += size[next];
            if(size[next]>maxson)son[x] = next,maxson = size[next];
        }
    }
}

void dfs2(int x,int topf){
    id[x] = ++cnt;
    wt[cnt] = w[x];
    top[x] = topf;
    if(!son[x])return;
    dfs2(son[x],topf);
    for(int i = head[x]; i; i = edges[i].next)
    {
        int next = edges[i].to;
        if(next == fa[x] || next == son[x])continue;
        dfs2(next,next);
    }
}

int main(){
cin >> n >> m >> r >> p;
for(int i = 1;i<=n;i++)
{
    cin >> w[i];
}
for(int i = 1;i<n;i++)
{
    int x,y;
    cin >> x >> y;
    wirte(x,y);
    wirte(y,x);
}
dfs1(r,0,1);
dfs2(r,r);
build(1,1,n);
for(int i = 1;i<=m;i++)
{
    int mode;
    cin >>mode;
    if(mode == 1)
    {
        int x,y,z;
        cin >> x >> y >> z;
        addRange(x, y, z);
    }else if(mode == 2)
    {
        int x,y;
        cin >> x >> y;
        cout << sumRange(x, y) << endl;
    }else if(mode == 3)
    {
        int x,z;
        cin >> x >> z;
        addSon(x, z);
    }else if(mode == 4)
    {
        int x;
        cin >> x;
        cout << sumSon(x) << endl;
    }
}
}
