/*
============================================================================
 P1092  [NOIP 2004 提高组] 虫食算
 洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D014 ｜ 主题：数论与高精度 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1092
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1092 朴素（**枚举全部 n! 个字母→数字排列**，按题面 n 进制加法逐列带进位验证）：
实现文件：`tools/std/brute/P1092.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤26、三行 n 位大写串且 n 字母全出现、唯一解；对拍限 n≤5。

第 1 级 · 瓶颈在哪
朴素版慢在「P1092 朴素（**枚举全部 n! 个字母→数字排列**，按题面 n 进制加法逐列带进位验证）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1092 虫食算 · std（按列从低位到高位 DFS + 进位剪枝）： 对第 col 列，枚举尚未赋值的 A[col]/B[col] 的候选数字；C[col] 由 (a+b+carry)%n 唯一确定（若已赋值则必须相等），进位 (a+b+carry)/n 传给高一列； 最高列之后进位必须为 0」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1092.py

【原题面摘要（逐字截取）】
 所谓虫食算，就是原先的算式中有一部分被虫子啃掉了，需要我们根据剩下的数字来判定被啃掉的数字。来看一个简单的例子：  $$\begin{aligned}  \verb!43#9865#045! \\ +\qquad \verb!8468#6633! \\[-1em]\underline{\kern{8em}} \\  \verb!44445509678! \\ \end{aligned}$$  其中 `#` 号代表被虫子啃掉的数字。根据算

【本题实测记录】
 std 按列从低位到高位 DFS：A/B 未赋值时枚举候选，C 由 (a+b+carry)%n 唯一确定，进位传给高一列，最高列后进位必须为 0；题面保证有且仅有一组解。生成器显式验证唯一性

【题面样例】
 样例 1 输入：5 / ABCED / BDACE / EBBAA
 样例 1 输出：1 0 3 4 2

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1092 虫食算 · std（按列从低位到高位 DFS + 进位剪枝）：
// 对第 col 列，枚举尚未赋值的 A[col]/B[col] 的候选数字；C[col] 由
// (a+b+carry)%n 唯一确定（若已赋值则必须相等），进位 (a+b+carry)/n 传给高一列；
// 最高列之后进位必须为 0。题面保证有且仅有一组解。
#include <bits/stdc++.h>
using namespace std;
int n; string A,B,C;
int val[26]; bool used[26]; bool found=false;
vector<int> unused(){
    vector<int> r; for(int v=0;v<n;v++) if(!used[v]) r.push_back(v); return r;
}
void dfs(int col,int carry){
    if(found) return;
    if(col<0){ if(carry==0){ found=true;
        for(int i=0;i<n;i++){ if(i) cout<<" "; cout<<val[i]; } cout<<"\n"; } return; }
    int ia=A[col]-'A', ib=B[col]-'A', ic=C[col]-'A';
    int oldA=val[ia]; bool newA=(oldA<0);
    vector<int> ca = newA ? unused() : vector<int>{oldA};
    for(int va:ca){
        if(newA){ val[ia]=va; used[va]=true; }
        int oldB=val[ib]; bool newB=(oldB<0);
        vector<int> cb = newB ? unused() : vector<int>{oldB};
        for(int vb:cb){
            if(newB){ val[ib]=vb; used[vb]=true; }
            int sum=va+vb+carry, need=sum%n, nc=sum/n;
            if(val[ic]>=0){
                if(val[ic]==need) dfs(col-1,nc);
            } else if(!used[need]){
                val[ic]=need; used[need]=true;
                dfs(col-1,nc);
                used[need]=false; val[ic]=-1;
            }
            if(newB){ used[vb]=false; val[ib]=-1; }
            if(found) break;
        }
        if(newA){ used[va]=false; val[ia]=-1; }
        if(found) break;
    }
}
int main(){
    if(!(cin>>n)) return 0;
    cin>>A>>B>>C;
    memset(val,-1,sizeof(val)); memset(used,0,sizeof(used));
    dfs(n-1,0);
    return 0;
}
