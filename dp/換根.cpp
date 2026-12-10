dfs():

dfs2(u, parent, up):
    top2 清空

    加入 (up, PARENT)
    if marked[u]:
        加入 (0, SELF)

    for child v:
        加入 (down[v] + 1, v)

    answer = min(answer, top1.value)

    for child v:
        if top1.source == v:
            nextUp = top2.value + 1
        else:
            nextUp = top1.value + 1

        dfs2(v, u, nextUp)
                
int main(){
    dfs(1,0);
    dfs2(1,0,-inf);//注意一定要是-inf
}
