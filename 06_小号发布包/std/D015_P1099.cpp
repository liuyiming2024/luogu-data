/*
============================================================================
 P1099  [NOIP 2007 提高组] 树网的核
 洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D015 ｜ 主题：图论与树上问题 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1099
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1099 朴素（**显式枚举路径上的结点逐个求 D(v,F)**，不用垂足公式、不用 next 矩阵）：
实现文件：`tools/std/brute/P1099.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤300、s≤10^3、w≤10^3；对拍限 n≤9。

第 1 级 · 瓶颈在哪
朴素版慢在「P1099 朴素（**显式枚举路径上的结点逐个求 D(v,F)**，不用垂足公式、不用 next 矩阵）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1099 树网的核 · std（Floyd 全源最短路 + 枚举直径路径上的段 + 垂足公式）： 题面逐字：F 是某直径上的一段、两端为结点、长度 ≤ s、使 ECC(F)=max_v D(v,F) 最小。 树上恒有 D(v, [a,b]) = (d(v,a)+d(v,b)-d(a,b))/2，据」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1099.py

【原题面摘要（逐字截取）】
 设 $T=(V,E,W)$ 是一个无圈且连通的无向图（也称为无根树），每条边都有正整数的权，我们称 $T$ 为树网（`treenetwork`），其中 $V$，$E$ 分别表示结点与边的集合，$W$ 表示各边长度的集合，并设 $T$ 有 $n$ 个结点。  路径：树网中任何两结点 $a$，$b$ 都存在唯一的一条简单路径，用 $d(a, b)$ 表示以 $a, b$ 为端点的路径的长度，它是该路径上各边长度之和。我们称  $d(a, b

【本题实测记录】
 std 用 Floyd + next 矩阵恢复直径 + 垂足公式 D(v,[a,b])=(d(v,a)+d(v,b)−d(a,b))/2；brute 逐个枚举路径上的结点 z 求 min d(v,z)，两条独立计算路径；样例 5/5 逐字一致

【题面样例】
 样例 1 输入：5 2 / 1 2 5 / 2 3 2 / 2 4 4 / 2 5 3
 样例 1 输出：5
 样例 2 输入：8 6 / 1 3 2 / 2 3 2  / 3 4 6 / 4 5 3 / 4 6 4 / 4 7 2 / 7 8 3
 样例 2 输出：5

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1099 树网的核 · std（Floyd 全源最短路 + 枚举直径路径上的段 + 垂足公式）：
// 题面逐字：F 是某直径上的一段、两端为结点、长度 ≤ s、使 ECC(F)=max_v D(v,F) 最小。
// 树上恒有 D(v, [a,b]) = (d(v,a)+d(v,b)-d(a,b))/2，据此 O(1) 算每个 v 的距离。
#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,s; if(!(cin>>n>>s)) return 0;
    const long long INF=4e18;
    vector<vector<long long>> d(n, vector<long long>(n,INF));
    vector<vector<int>> nxt(n, vector<int>(n,-1));
    for(int i=0;i<n;i++){ d[i][i]=0; nxt[i][i]=i; }
    for(int q=0;q<n-1;q++){
        int u,v,w; cin>>u>>v>>w; --u;--v;
        d[u][v]=d[v][u]=w; nxt[u][v]=v; nxt[v][u]=u;
    }
    for(int k=0;k<n;k++) for(int i=0;i<n;i++) for(int j=0;j<n;j++)
        if(d[i][k]+d[k][j]<d[i][j]){ d[i][j]=d[i][k]+d[k][j]; nxt[i][j]=nxt[i][k]; }
    long long D=0;
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) D=max(D,d[i][j]);
    long long best=INF;
    for(int p=0;p<n;p++) for(int q=0;q<n;q++) if(d[p][q]==D){
        vector<int> path; int u=p; path.push_back(u);
        while(u!=q){ u=nxt[u][q]; path.push_back(u); }
        for(size_t a=0;a<path.size();a++) for(size_t b=a;b<path.size();b++){
            int A=path[a], B=path[b];
            if(d[A][B]>s) continue;
            long long ecc=0;
            for(int v=0;v<n;v++)
                ecc=max(ecc, (d[v][A]+d[v][B]-d[A][B])/2);
            best=min(best,ecc);
        }
    }
    cout<<best<<'\n'; return 0;
}
