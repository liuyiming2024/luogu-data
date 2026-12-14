/*
============================================================================
 P1121  环状最大两段子段和
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D035 ｜ 主题：字符串与哈希 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1121
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1121 朴素（**枚举环上两段的所有起止位置**：把环复制成 2n，枚举第一段 [l1,r1]、
实现文件：`tools/std/brute/P1121.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：2≤n≤2×10^5、|a_i|≤10^4；对拍限 n≤9（枚举环上两段全部起止）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1121 朴素（**枚举环上两段的所有起止位置**：把环复制成 2n，枚举第一段 [l1,r1]、」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1121 环状最大两段子段和 · std（O(n)）： 环上两段要么不跨 a_n→a_1（链上最大两段），要么有一段跨边界； 后者等价于「补集是链内部 a[2..n-1] 的两段」，故 = 总和 − 内部最小两段和。 链上最大/最小两段用「前缀最优单段 + 后缀最优单段」在分割点处组合。 incl」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1121.py

【原题面摘要（逐字截取）】
 给出一段长度为 $n$ 的环状序列 $a$，即认为 $a_1$ 和 $a_n$ 是相邻的，选出其中连续不重叠且非空的两段使得这两段和最大。 

【本题实测记录】
 std 用 O(n) 公式：环上两段 = max(链上最大两段, 总和 − 内部 a[2..n−1] 最小两段)；brute 枚举环上两段全部起止，样例 9 逐字一致

【题面样例】
 样例 1 输入：7 / 2 -4 3 -1 2 -4 3
 样例 1 输出：9

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1121 环状最大两段子段和 · std（O(n)）：
// 环上两段要么不跨 a_n→a_1（链上最大两段），要么有一段跨边界；
// 后者等价于「补集是链内部 a[2..n-1] 的两段」，故 = 总和 − 内部最小两段和。
// 链上最大/最小两段用「前缀最优单段 + 后缀最优单段」在分割点处组合。
#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; if(!(cin>>n)) return 0;
    vector<long long> a(n+1); long long total=0;
    for(int i=1;i<=n;i++){ cin>>a[i]; total+=a[i]; }
    const long long INF=4e18;
    auto two=[&](bool mx){                 // 链上「最大/最小两段」：返回 (值, 是否存在合法两段)
        vector<long long> pre(n+2, mx?-INF:INF), suf(n+3, mx?-INF:INF);
        vector<long long> f(n+2), g(n+3);
        // 前缀：f[i] = 以 i 结尾的最优单段，pre[i] = [1..i] 内最优单段
        for(int i=1;i<=n;i++){
            f[i] = mx ? max(a[i], f[i-1]+a[i]) : min(a[i], f[i-1]+a[i]);
            pre[i] = mx ? max(pre[i-1],f[i]) : min(pre[i-1],f[i]);
        }
        // 后缀：g[i] = 以 i 开始的最优单段，suf[i] = [i..n] 内最优单段
        g[n+1] = mx ? -INF : INF; suf[n+1] = mx ? -INF : INF;
        for(int i=n;i>=1;i--){
            g[i] = mx ? max(a[i], g[i+1]+a[i]) : min(a[i], g[i+1]+a[i]);
            suf[i] = mx ? max(suf[i+1],g[i]) : min(suf[i+1],g[i]);
        }
        pair<long long,bool> best = {mx?-INF:INF, false};
        for(int i=1;i<n;i++){
            long long v = pre[i] + suf[i+1];
            if(mx ? v>best.first : v<best.first){ best={v,true}; }
        }
        return best;
    };
    auto pmax = two(true), pmin = two(false);
    long long ans = pmax.first;
    // 跨边界情形：内部区间 [2, n-1] 至少要有 2 个元素才能取到两段
    if(n>=4){
        int m=n-2;
        vector<long long> b(m+1);
        for(int i=2;i<=n-1;i++) b[i-1]=a[i];
        long long innerTotal=0; for(int i=1;i<=m;i++) innerTotal+=b[i];
        // 内部最小两段
        vector<long long> f(m+2), pre(m+2,INF), g(m+3), suf(m+3,INF);
        for(int i=1;i<=m;i++){ f[i]=min(b[i],f[i-1]+b[i]); pre[i]=min(pre[i-1],f[i]); }
        g[m+1]=INF; suf[m+1]=INF;
        for(int i=m;i>=1;i--){ g[i]=min(b[i],g[i+1]+b[i]); suf[i]=min(suf[i+1],g[i]); }
        for(int i=1;i<m;i++) ans=max(ans, total-(pre[i]+suf[i+1]));
    }
    cout<<max(ans,pmax.first)<<'\n'; return 0;
}
