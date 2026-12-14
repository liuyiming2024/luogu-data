/*
============================================================================
 P1128  [HNOI2001] 求正整数
 洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D017 ｜ 主题：数论与高精度 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1128
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1128 朴素（**逐个枚举正整数 m，用试除法数它的因子个数**，找第一个恰有 n 个因子的）：
实现文件：`tools/std/brute/P1128.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤5×10^4；对拍限 n≤8（逐个枚举 m 试除数因子）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1128 朴素（**逐个枚举正整数 m，用试除法数它的因子个数**，找第一个恰有 n 个因子的）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1128 [HNOI2001] 求正整数 · std（DFS 分解约数个数 + 指数降序配小质数 + 手写高精度）： 若 m = ∏ p_i^{e_i}，约数个数 = ∏(e_i+1) = n；为使 m 最小，指数非增地配给 2,3,5,… 手写十进制大整数（沙盒无 boost 头文件），只做乘小」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1128.py

【原题面摘要（逐字截取）】
 对于任意输入的正整数 $n$，请求出具有 $n$ 个不同因子的最小正整数 $m$。  例如：$n=4$，则 $m=6$，因为 $6$ 有 $4$ 个不同整数因子 $1,2,3,6$；而且是最小的有 $4$ 个因子的整数。

【题面样例】
 样例 1 输入：4
 样例 1 输出：6

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1128 [HNOI2001] 求正整数 · std（DFS 分解约数个数 + 指数降序配小质数 + 手写高精度）：
// 若 m = ∏ p_i^{e_i}，约数个数 = ∏(e_i+1) = n；为使 m 最小，指数非增地配给 2,3,5,…
// 手写十进制大整数（沙盒无 boost 头文件），只做乘小整数与比较。
#include <bits/stdc++.h>
using namespace std;
struct Big {
    vector<int> d;                     // 低位在前，空 = 0
    Big(long long v=0){ while(v){ d.push_back((int)(v%10)); v/=10; } }
    bool empty() const { return d.empty(); }
    void mul(int m){
        long long carry=0;
        for(size_t i=0;i<d.size();i++){ long long x=(long long)d[i]*m+carry; d[i]=(int)(x%10); carry=x/10; }
        while(carry){ d.push_back((int)(carry%10)); carry/=10; }
    }
    bool less(const Big& o) const {
        if(d.size()!=o.d.size()) return d.size()<o.d.size();
        for(int i=(int)d.size()-1;i>=0;i--) if(d[i]!=o.d[i]) return d[i]<o.d[i];
        return false;
    }
    string str() const {
        if(d.empty()) return "0";
        string s; for(int i=(int)d.size()-1;i>=0;i--) s+=(char)('0'+d[i]); return s;
    }
};
int n;
vector<int> primes;
Big best;
bool have=false;
void dfs(int rest, int maxExp, int pi, Big cur){
    if(rest==1){ if(!have || cur.less(best)){ best=cur; have=true; } return; }
    if(pi>=(int)primes.size()) return;
    for(int d=2; d<=rest; d++) if(rest%d==0){
        int e=d-1;
        if(e>maxExp) continue;
        Big v=cur;
        for(int k=0;k<e;k++) v.mul(primes[pi]);
        if(have && !v.less(best)) continue;
        dfs(rest/d, e, pi+1, v);
    }
}
int main(){
    if(!(cin>>n)) return 0;
    for(int x=2; (int)primes.size()<20; x++){
        bool ok=true; for(int q=2;q*q<=x;q++) if(x%q==0){ ok=false; break; }
        if(ok) primes.push_back(x);
    }
    Big one(1);
    dfs(n, n, 0, one);
    cout<<best.str()<<"\n"; return 0;
}
