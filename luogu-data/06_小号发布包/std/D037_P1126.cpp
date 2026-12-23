/*
============================================================================
 P1126  [CERC1996] 机器人搬重物
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D037 ｜ 主题：图论与树上问题 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1126
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1126 朴素（**Bellman-Ford 式全状态反复松弛**，不用队列 BFS）：
实现文件：`tools/std/brute/P1126.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：N,M≤50、障碍 0/1；对拍限 N,M≤5（Bellman-Ford 全状态松弛）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1126 朴素（**Bellman-Ford 式全状态反复松弛**，不用队列 BFS）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1126 [CERC1996] 机器人搬重物 · std（BFS 状态 (x,y,dir)）： 球直径 1.6 → 中心落在格点 (i,j) 时需 (i,j),(i+1,j),(i,j+1),(i+1,j+1) 四格皆空。 动作：左转/右转 1 秒；前进 1/2/3 格 1 秒（沿途每格都必须可站」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1126.py

【原题面摘要（逐字截取）】
 机器人移动学会（RMI）现在正尝试用机器人搬运物品。机器人的形状是一个直径 $1.6$ 米的球。在试验阶段，机器人被用于在一个储藏室中搬运货物。储藏室是一个 $N\times M$ 的网格，有些格子为不可移动的障碍。机器人的中心总是在格点上，当然，机器人必须在最短的时间内把物品搬运到指定的地方。机器人接受的指令有：  - 向前移动 $1$ 步（`Creep`）； - 向前移动 $2$ 步（`Walk`）； - 向前移动 $3$ 步（`R

【本题实测记录】
 题面逐字：球直径 1.6 → 中心在格点时需 2×2 四格皆空；左转/右转与前进 1/2/3 格均耗时 1 秒，终点方向任意

【题面样例】
 样例 1 输入：9 10 / 0 0 0 0 0 0 1 0 0 0 / 0 0 0 0 0 0 0 0 1 0 / 0 0 0 1 0 0 0 0 0 0 / 0 0 1 0 0 0 0 0 0 0 / 0 0 0 0 0 0 1 0 0 0 / 0 0 0 0 0 1 0 0 0 0 / 0 0 0 1 1 0 0 0 0 0 / 0 0 0 0 0 0 0 0 0 0 / 1 0 0 0 0 0 0 0 1 0 / 7 2 2 7 S
 样例 1 输出：12

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1126 [CERC1996] 机器人搬重物 · std（BFS 状态 (x,y,dir)）：
// 球直径 1.6 → 中心落在格点 (i,j) 时需 (i,j),(i+1,j),(i,j+1),(i+1,j+1) 四格皆空。
// 动作：左转/右转 1 秒；前进 1/2/3 格 1 秒（沿途每格都必须可站）。终点方向任意。
#include <bits/stdc++.h>
using namespace std;
int N,M;
bool ok[55][55];
int dx[4]={0,1,0,-1}, dy[4]={1,0,-1,0};   // E,S,W,N
int ddx(char c){ return c=='E'?0:c=='S'?1:c=='W'?2:3; }
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if(!(cin>>N>>M)) return 0;
    int g[55][55]={0};
    for(int i=1;i<=N;i++) for(int j=1;j<=M;j++) cin>>g[i][j];
    int sx,sy,tx,ty; char c; cin>>sx>>sy>>tx>>ty>>c;
    for(int i=1;i<N;i++) for(int j=1;j<M;j++)
        ok[i][j] = (g[i][j]==0 && g[i+1][j]==0 && g[i][j+1]==0 && g[i+1][j+1]==0);
    int sdir=ddx(c);
    const int INF=1e9;
    vector<vector<vector<int>>> dist(N+2, vector<vector<int>>(M+2, vector<int>(4,INF)));
    queue<tuple<int,int,int>> q;
    if(ok[sx][sy]){ dist[sx][sy][sdir]=0; q.push({sx,sy,sdir}); }
    int ans=-1;
    while(!q.empty()){
        auto [x,y,d]=q.front(); q.pop(); int cur=dist[x][y][d];
        if(x==tx && y==ty){ ans=cur; break; }
        for(int nd : {(d+3)%4, (d+1)%4})
            if(cur+1<dist[x][y][nd]){ dist[x][y][nd]=cur+1; q.push({x,y,nd}); }
        for(int step=1;step<=3;step++){
            int nx=x+dx[d]*step, ny=y+dy[d]*step;
            bool good=true;
            for(int k=1;k<=step;k++){
                int px=x+dx[d]*k, py=y+dy[d]*k;
                if(px<1||px>=N||py<1||py>=M||!ok[px][py]){ good=false; break; }
            }
            if(good && cur+1<dist[nx][ny][d]){ dist[nx][ny][d]=cur+1; q.push({nx,ny,d}); }
        }
    }
    cout<<ans<<"\n"; return 0;
}
