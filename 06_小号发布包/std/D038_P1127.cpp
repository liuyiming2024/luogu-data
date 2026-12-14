/*
============================================================================
 P1127  词链
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D038 ｜ 主题：字符串与哈希 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1127
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1127 朴素（**枚举全部 n! 排列**，逐个检查首尾相接，取字典序最小的连接串）：
实现文件：`tools/std/brute/P1127.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤1000、词长 1..20；对拍限 n≤7（枚举全部 n! 排列）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1127 朴素（**枚举全部 n! 排列**，逐个检查首尾相接，取字典序最小的连接串）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1127 词链 · std（按字典序贪心 + 每步校验剩余图存在欧拉路径）： 每条单词是一条边（首字母→末字母）。每步按字典序试下一条边，临时移除后检查 剩余边的度条件与弱连通性；可行才真正采用。第一个完整方案即字典序最小词链。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1127.py

【原题面摘要（逐字截取）】
 如果单词 $X$ 的末字母与单词 $Y$ 的首字母相同，则 $X$ 与 $Y$ 可以相连成 $X.Y$。（注意：$X$、$Y$ 之间是英文的句号 `.`）。例如，单词 `dog` 与单词 `gopher`，则 `dog` 与 `gopher` 可以相连成 `dog.gopher`。  另外还有一些例子： - `dog.gopher` - `gopher.rat` - `rat.tiger` - `aloha.aloha` - `arac

【题面样例】
 样例 1 输入：6 / aloha / arachnid / dog / gopher / rat / tiger
 样例 1 输出：aloha.arachnid.dog.gopher.rat.tiger

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1127 词链 · std（按字典序贪心 + 每步校验剩余图存在欧拉路径）：
// 每条单词是一条边（首字母→末字母）。每步按字典序试下一条边，临时移除后检查
// 剩余边的度条件与弱连通性；可行才真正采用。第一个完整方案即字典序最小词链。
#include <bits/stdc++.h>
using namespace std;
int n;
vector<string> w;
vector<char> used;
bool feasible(int start){
    vector<int> deg(26,0); int edges=0;
    vector<vector<int>> adj(26);
    for(int i=0;i<n;i++) if(!used[i]){
        edges++; int u=w[i][0]-'a', v=w[i].back()-'a';
        deg[u]++; deg[v]--; adj[u].push_back(v); adj[v].push_back(u);
    }
    if(edges==0) return true;
    int plus=0, minus=0, st=-1;
    for(int v=0;v<26;v++){
        if(deg[v]==1){ plus++; st=v; }
        else if(deg[v]==-1) minus++;
        else if(deg[v]!=0) return false;
    }
    if(plus==1 && minus==1){ if(st!=start) return false; }
    // 本轮全量对拍抓到：欧拉回路（所有点 deg=0）时若不检查 start，会把「下一条边
    // 根本不在 start 上」的情形误判为可行（case: 2 词 cc/cb → 误输出 ***）。
    else if(plus==0 && minus==0){ if(adj[start].empty()) return false; }
    else return false;
    // 弱连通（忽略孤立点）
    int s0=-1; for(int v=0;v<26;v++) if(!adj[v].empty()){ s0=v; break; }
    vector<int> vis(26,0); queue<int> q; q.push(s0); vis[s0]=1;
    while(!q.empty()){ int u=q.front(); q.pop(); for(int v:adj[u]) if(!vis[v]){ vis[v]=1; q.push(v); } }
    for(int v=0;v<26;v++) if(!adj[v].empty() && !vis[v]) return false;
    return true;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if(!(cin>>n)) return 0;
    w.resize(n); for(int i=0;i<n;i++) cin>>w[i];
    sort(w.begin(),w.end());
    used.assign(n,0);
    string chain; int cur=-1;
    for(int step=0;step<n;step++){
        bool picked=false;
        for(int i=0;i<n;i++) if(!used[i]){
            if(cur>=0 && w[i][0]-'a'!=cur) continue;
            used[i]=1;
            int nxt=w[i].back()-'a';
            if(feasible(nxt)){
                if(!chain.empty()) chain+=".";
                chain+=w[i]; cur=nxt; picked=true; break;
            }
            used[i]=0;
        }
        if(!picked){ cout<<"***\n"; return 0; }
    }
    cout<<chain<<"\n"; return 0;
}
