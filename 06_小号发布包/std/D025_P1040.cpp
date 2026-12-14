/*
============================================================================
 P1040  [NOIP 2003 提高组] 加分二叉树
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D025 ｜ 主题：图论与树上问题 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1040
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1040 朴素（递归枚举全部二叉树形态，Catalan 指数级；n≤8 如实标注）：
实现文件：`tools/std/brute/P1040.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤n<30，分数<100；对拍限 n≤8。

第 1 级 · 瓶颈在哪
朴素版慢在「P1040 朴素（递归枚举全部二叉树形态，Catalan 指数级；n≤8 如实标注）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1040 加分二叉树 · std（区间 DP 迭代填表 + root 记录）： f[l][r]=max_k f[l][k-1]*f[k+1][r]+d[k]，空区间=1；相等时取较小 k（遍历顺序保证）。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1040.py

【原题面摘要（逐字截取）】
 设一个 $n$ 个节点的二叉树 $\text{tree}$ 的中序遍历为$(1,2,3,\ldots,n)$，其中数字 $1,2,3,\ldots,n$ 为节点编号。每个节点都有一个分数（均为正整数），记第 $i$ 个节点的分数为 $d_i$，$\text{tree}$ 及它的每个子树都有一个加分，任一棵子树 $\text{subtree}$（也包含 $\text{tree}$ 本身）的加分计算方法如下：   $\text{subtre

【本题实测记录】
 题面逐字「叶子的加分就是叶节点本身的分数，不考虑它的空子树」；朴素枚举必须特判叶子

【题面样例】
 样例 1 输入：5 / 5 7 1 2 10
 样例 1 输出：145 / 3 1 2 4 5

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1040 加分二叉树 · std（区间 DP 迭代填表 + root 记录）：
// f[l][r]=max_k f[l][k-1]*f[k+1][r]+d[k]，空区间=1；相等时取较小 k（遍历顺序保证）。
#include <bits/stdc++.h>
using namespace std;
int n; vector<long long> d;
vector<vector<__int128>> f;
vector<vector<int>> root;
string out128(__int128 v){ if(v==0)return "0"; string s; while(v>0){s+=char('0'+v%10);v/=10;} reverse(s.begin(),s.end()); return s; }
void pre(int l,int r,vector<int>&o){
    if(l>r) return;
    int k=root[l][r]; o.push_back(k);
    pre(l,k-1,o); pre(k+1,r,o);
}
int main(){
    if(!(cin>>n)) return 0; d.assign(n+1,0);
    for(int i=1;i<=n;i++) cin>>d[i];
    f.assign(n+2, vector<__int128>(n+2,1));
    root.assign(n+2, vector<int>(n+2,0));
    for(int i=1;i<=n;i++){ f[i][i]=d[i]; root[i][i]=i; }
    for(int len=2;len<=n;len++)
        for(int l=1;l+len-1<=n;l++){
            int r=l+len-1; __int128 best=-1; int bk=l;
            for(int k=l;k<=r;k++){
                __int128 v=f[l][k-1]*f[k+1][r]+d[k];
                if(v>best){ best=v; bk=k; }
            }
            f[l][r]=best; root[l][r]=bk;
        }
    cout<<out128(f[1][n])<<"\n";
    vector<int> o; pre(1,n,o);
    for(size_t i=0;i<o.size();i++){ if(i) cout<<" "; cout<<o[i]; }
    cout<<"\n"; return 0;
}
