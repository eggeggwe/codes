// 圓方樹：每個點雙(橋也算)縮成方點，連向其成員圓點，原圖變樹。圓1..n 方n+1..np
// 用法: np=n; 每邊 wirte(x,y),wirte(y,x); 對未走訪點 tarjan(i),q.pop(); 樹存 nhead/nedges
// 性質: u-v 樹路徑上的圓點(不含u,v)=必經點; c 可在簡單路徑上<=>屬路徑上某方點; 度>=2圓點=割點
// 可達點數: 方點權w(含割點),圓點權-1,路徑和=除u,v外可出現點數; LCA為方點時要加其父
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <stack>
using namespace std;

const int MAXN = 100010;
const int MAXM = 200010;
const int MAX_NODE = MAXN * 2;
const int MAX_EDGE = MAXN * 4;

struct Edge {
    int to, next;
} edges[MAXM << 1], nedges[MAX_EDGE];

int n, m;
int head[MAXN], indexx = 1;
void wirte(int x, int y) {
    edges[indexx].to = y;
    edges[indexx].next = head[x];
    head[x] = indexx++;
}

int nhead[MAX_NODE], nindexx = 1;
void nwirte(int x, int y) {
    nedges[nindexx].to = y;
    nedges[nindexx].next = nhead[x];
    nhead[x] = nindexx++;
}

int dfn[MAXN], low[MAXN], num, np;
int w[MAX_NODE]; // 方點記錄分量圓點數
int ind;         // 當前連通分量的圓點總數
stack<int> q;

void tarjan(int now) {
    dfn[now] = low[now] = ++num;
    q.push(now);
    ind++; // 統計當前連通塊的圓點數

    for (int i = head[now]; i; i = edges[i].next) {
        int v = edges[i].to;
        if (!dfn[v]) {
            tarjan(v);
            low[now] = min(low[now], low[v]);
            // 關鍵修正：>= 同時涵蓋割點與橋
            if (low[v] >= dfn[now]) {
                np++;
                w[np] = 0;
                while (true) {
                    int nq = q.top();
                    q.pop();
                    nwirte(np, nq);
                    nwirte(nq, np);
                    w[np]++;
                    if (nq == v) break;
                }
                nwirte(now, np);
                nwirte(np, now);
                w[np]++;
            }
        } else {
            low[now] = min(low[now], dfn[v]);
        }
    }
}

int main()
{
cin >> n >> m;
np = n;
for(int i = 0;i<m;i++)
{
    int x,y;
    scanf("%d%d",&x,&y);
    wirte(x,y);
    wirte(y,x);
}
for(int i = 1;i<=n;i++)
{
    if(!dfn[i])tarjan(i),q.pop();
}
}

