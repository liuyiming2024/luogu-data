/*
============================================================================
 P1073  [NOIP 2009 提高组] 最优贸易
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D031 ｜ 主题：模拟与数学 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1073
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1073 朴素（**Bellman-Ford 式逐边松弛迭代 n 轮**，不用队列/不用 BFS）：
实现文件：`tools/std/brute/P1073.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤10^5、m≤5×10^5；对拍限 n≤7、m≤12。

第 1 级 · 瓶颈在哪
朴素版慢在「P1073 朴素（**Bellman-Ford 式逐边松弛迭代 n 轮**，不用队列/不用 BFS）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1073 最优贸易 · std（队列松弛：正向最小买入价 + 反向最大卖出价）： dmin[v] = 从 1 到 v 的任意路径上可遇到的最低价； dmax[v] = 从 v 到 n 的任意路径上可遇到的最高价（在反图上从 n 松弛）。 答案 max(dmax[v]-dmin[v])，允许重复经过」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1073.py

【原题面摘要（逐字截取）】
 C 国有 $n$ 个大城市和 $m$ 条道路，每条道路连接这 $n$ 个城市中的某两个城市。任意两个城市之间最多只有一条道路直接相连。这 $m$ 条道路中有一部分为单向通行的道路，一部分为双向通行的道路，双向通行的道路在统计条数时也计为 $1$ 条。  C 国幅员辽阔，各地的资源分布情况各不相同，这就导致了同一种商品在不同城市的价格不一定相同。但是，同一种商品在同一个城市的买入价和卖出价始终是相同的。  商人阿龙来到 C 国旅游。当他得

【本题实测记录】
 正向最小买入价 + 反向最大卖出价；两条独立松弛实现都天然允许重复经过城市（题面样例 1→4→5→4→5）；对拍限 n≤7

【题面样例】
 样例 1 输入：5 5  / 4 3 5 6 1  / 1 2 1  / 1 4 1  / 2 3 2  / 3 5 1  / 4 5 2
 样例 1 输出：5

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1073 最优贸易 · std（队列松弛：正向最小买入价 + 反向最大卖出价）：
// dmin[v] = 从 1 到 v 的任意路径上可遇到的最低价；
// dmax[v] = 从 v 到 n 的任意路径上可遇到的最高价（在反图上从 n 松弛）。
// 答案 max(dmax[v]-dmin[v])，允许重复经过城市（松弛天然覆盖环）。
#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; if(!(cin>>n>>m)) return 0;
    vector<int> pr(n+1); for(int i=1;i<=n;i++) cin>>pr[i];
    vector<vector<int>> g(n+1), rg(n+1);
    for(int q=0;q<m;q++){
        int x,y,z; cin>>x>>y>>z;
        g[x].push_back(y); rg[y].push_back(x);
        if(z==2){ g[y].push_back(x); rg[x].push_back(y); }
    }
    const int INF=1e9;
    vector<int> dmin(n+1,INF), dmax(n+1,-INF);
    queue<int> qu;
    dmin[1]=pr[1]; qu.push(1);
    while(!qu.empty()){
        int u=qu.front(); qu.pop();
        int cand=min(dmin[u], pr[u]);
        if(cand<dmin[u]) dmin[u]=cand;
        for(int v:g[u]){
            int nv=min(dmin[u], pr[v]);
            if(nv<dmin[v]){ dmin[v]=nv; qu.push(v); }
        }
    }
    qu.push(n); dmax[n]=pr[n];
    while(!qu.empty()){
        int u=qu.front(); qu.pop();
        int cv=max(dmax[u], pr[u]);
        if(cv>dmax[u]) dmax[u]=cv;
        for(int v:rg[u]){          // 反图：v 能到达 u（故 v 能到达 n）
            int nv=max(dmax[u], pr[v]);
            if(nv>dmax[v]){ dmax[v]=nv; qu.push(v); }
        }
    }
    int ans=0;
    for(int i=1;i<=n;i++) if(dmin[i]<INF && dmax[i]>-INF)
        ans=max(ans, dmax[i]-dmin[i]);
    cout<<ans<<'\n'; return 0;
}
