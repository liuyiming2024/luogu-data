/*
============================================================================
 P1132  数字生成游戏
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D040 ｜ 主题：图论与树上问题 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1132
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1132 朴素（**对每个询问单独做迭代加深 DFS（IDDFS）**，不复用全图 BFS）：
实现文件：`tools/std/brute/P1132.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：s<10^5、m≤5×10^4；对拍限 len(s)≤4、深度≤6（逐询问 IDDFS）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1132 朴素（**对每个询问单独做迭代加深 DFS（IDDFS）**，不复用全图 BFS）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1132 数字生成游戏 · std（一次 BFS 求初始数到所有可达数字的最短路）： 规则逐字：①换任意两位 ②删任意一位 ③相邻两位间插入 x 满足 s_i<x<s_{i+1}，长度不超初始串长。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1132.py

【原题面摘要（逐字截取）】
 小明完成了这样一个数字生成游戏，对于一个不包含 $0$ 的数字 $s$ 来说，有以下 $3$ 种生成新的数的规则：  1.    将 $s$ 的任意两位对换生成新的数字，例如 $143$ 可以生成 $341,413,134$；  2.    将 $s$ 的任意一位删除生成新的数字，例如 $143$ 可以生成 $14,13,43$；  3.    在 $s$ 的相邻两位之间 $s_i,s_{i + 1}$ 之间插入一个数字 $x$，$x$

【题面样例】
 样例 1 输入：143 / 3 / 134 / 133 / 32
 样例 1 输出：1 / -1 / 4

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1132 数字生成游戏 · std（一次 BFS 求初始数到所有可达数字的最短路）：
// 规则逐字：①换任意两位 ②删任意一位 ③相邻两位间插入 x 满足 s_i<x<s_{i+1}，长度不超初始串长。
#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string s; int m; if(!(cin>>s)) return 0; cin>>m;
    int LIM=(int)s.size();
    unordered_map<string,int> dist; dist[s]=0;
    queue<string> q; q.push(s);
    while(!q.empty()){
        string u=q.front(); q.pop(); int du=dist[u]; int len=(int)u.size();
        vector<string> nxt;
        // ① 交换两位
        for(int i=0;i<len;i++) for(int j=i+1;j<len;j++){
            string v=u; swap(v[i],v[j]); if(v!=u) nxt.push_back(v);
        }
        // ② 删除一位
        if(len>=2) for(int i=0;i<len;i++){ string v=u.substr(0,i)+u.substr(i+1); nxt.push_back(v); }
        // ③ 插入
        if(len<LIM) for(int i=0;i+1<len;i++){
            char lo=u[i], hi=u[i+1];
            for(char x='1';x<='9';x++) if(lo<x && x<hi){
                string v=u.substr(0,i+1)+x+u.substr(i+1); nxt.push_back(v);
            }
        }
        for(string &v:nxt) if(!dist.count(v)){ dist[v]=du+1; q.push(v); }
    }
    while(m--){ string t; cin>>t; auto it=dist.find(t); cout<<(it==dist.end()?-1:it->second)<<"\n"; }
    return 0;
}
