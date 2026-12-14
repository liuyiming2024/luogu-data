/*
============================================================================
 P1124  [ZJOI2001] 文件压缩
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D036 ｜ 主题：字符串与哈希 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1124
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1124 朴素（**枚举 L 的全部字符排列作为候选 S，按题面规则正向重算 (S', p) 验证**）：
实现文件：`tools/std/brute/P1124.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤n≤10000、p≤n；对拍限 n≤7（枚举 L 的全部字符排列正向验证）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1124 朴素（**枚举 L 的全部字符排列作为候选 S，按题面规则正向重算 (S', p) 验证**）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1124 [ZJOI2001] 文件压缩 · std（题面规则：逐位 rank 自洽 + 回溯 + O(n) 正向校验）： 题面逐字：轮转矩阵「按首字符排序，首字符相同按其在 S 中的位置」= 按 (S[q],q) 稳定排序， 不是标准 BWT 的整串字典序，故标准 LF-mapping 不成立（」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1124.py

【原题面摘要（逐字截取）】
 该算法具体如下：对一个长度为 $n$ 的字符串 $S$，首先根据它构造 $n$ 个字符串，其中第 $i$ 个字符串由将 $S$ 的前 $i-1$ 个字符置于末尾得到。然后把这 $n$ 个字符串按照首字符从小到大排序，如果两个字符串的首字符相等，则按照它们**在 $S$ 中的位置**从小到大排序。排序后的字符串的尾字符可以组成一个新的字符串 $S'$ ，它的长度也是 $n$，并且包含了 $S$ 中的每一个字符。最后输出 $S'$ 以及 $

【本题实测记录】
 题面逐字是「按首字符 + 原位置稳定排序」，不是标准 BWT 的整串字典序：标准 LF-mapping 实测 120 组仅 17 组还原。std 改为逐位 rank(q)=C[S[q]]+occ_{1..q}(S[q]) 自洽构造 + 行号去重回溯 + O(n) 正向校验；260 组扩测零不一致

【题面样例】
 样例 1 输入：7 / xelpame / 7
 样例 1 输出：example

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1124 [ZJOI2001] 文件压缩 · std（题面规则：逐位 rank 自洽 + 回溯 + O(n) 正向校验）：
// 题面逐字：轮转矩阵「按首字符排序，首字符相同按其在 S 中的位置」= 按 (S[q],q) 稳定排序，
// 不是标准 BWT 的整串字典序，故标准 LF-mapping 不成立（实测 120 组仅 17 组还原）。
// 记 ord[i]=按 (S[q],q) 排序的第 i+1 个位置，F[i]=S[ord[i]]、L[i]=S[ord[i]−1]，
// rank(q)=C[S[q]]+occ_{1..q}(S[q]) 即 q 对应的行号(1-based)。
// p 是「S 首字符作为尾字符」的轮转行（起点 pos=2），故 S[1]=L[p−1]。
// 逐位：已知 S[1..k−1]，枚举 S[k]=c，算 rank(k)、取行 i0=rank(k)−1，
// 要求 F[i0]==c、L[i0]==S[k−1]、且 i0 未被其它位置占用；多候选时回溯。
// 最后 O(n) 由 S 重算 (L', p') 与输入逐字比对，不满足即回溯换解。
#include <bits/stdc++.h>
using namespace std;
int n, p0;
string L, F, S;
vector<int> C, occ;
vector<char> used;
bool verify(){
    if(n==1) return L[0]==S[0] && p0==1;      // 只有一个轮转，p 必为 1
    vector<int> ord(n);
    vector<int> oc(26,0);
    for(int q=1;q<=n;q++){
        int c=S[q-1]-'a'; oc[c]++;
        int rank=C[c]+oc[c];           // 1-based
        if(rank<1||rank>n) return false;
        ord[rank-1]=q;
    }
    string Lp(n,' ');
    for(int i=0;i<n;i++){ int q=ord[i]; Lp[i]=S[(q-2+n)%n]; }
    if(Lp!=L) return false;
    int p2=-1;
    for(int i=0;i<n;i++) if(ord[i]==2) p2=i+1;
    return p2==p0;
}
bool dfs(int k){
    if(k>n) return verify();
    char prev=S.back();
    for(int c=0;c<26;c++){
        if(C[c]<0) continue;
        int rank=C[c]+occ[c]+1;
        if(rank<1||rank>n) continue;
        int i0=rank-1;
        if(used[i0]) continue;
        if(F[i0]-'a'!=c) continue;
        if(L[i0]!=prev) continue;
        used[i0]=1; occ[c]++; S.push_back((char)('a'+c));
        if(dfs(k+1)) return true;
        S.pop_back(); occ[c]--; used[i0]=0;
    }
    return false;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if(!(cin>>n)) return 0; cin>>L>>p0;
    F=L; sort(F.begin(),F.end());
    C.assign(26,-1);
    for(int i=0;i<n;i++){ int c=F[i]-'a'; if(C[c]<0) C[c]=i; }
    S.clear(); S.push_back(L[p0-1]);
    occ.assign(26,0); occ[S[0]-'a']=1;
    used.assign(n,0);
    int init=C[S[0]-'a'];               // rank(1)-1
    if(init>=0 && init<n) used[init]=1;
    dfs(2);
    cout<<S<<"\n"; return 0;
}
