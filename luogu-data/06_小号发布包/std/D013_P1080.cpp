/*
============================================================================
 P1080  [NOIP 2012 提高组] 国王游戏
 洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D013 ｜ 主题：数论与高精度 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1080
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1080 朴素（**枚举全部 n! 排列**，用 Python 原生大整数逐排列算最大奖赏，取最小）：
实现文件：`tools/std/brute/P1080.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤1000、0<a,b<10000；对拍限 n≤6、a,b≤20。

第 1 级 · 瓶颈在哪
朴素版慢在「P1080 朴素（**枚举全部 n! 排列**，用 Python 原生大整数逐排列算最大奖赏，取最小）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1080 国王游戏 · std（按 a*b 升序贪心 + 手写高精度乘/除/比较）： 经典交换论证：相邻两大臣 i,j 的最优次序由 a_i*b_i ≤ a_j*b_j 决定。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1080.py

【原题面摘要（逐字截取）】
 恰逢 H 国国庆，国王邀请 $n$ 位大臣来玩一个有奖游戏。首先，他让每个大臣在左、右手上面分别写下一个整数，国王自己也在左、右手上各写一个整数。然后，让这 $n$ 位大臣排成一排，国王站在队伍的最前面。排好队后，所有的大臣都会获得国王奖赏的若干金币，每位大臣获得的金币数分别是：排在该大臣前面的所有人的左手上的数的乘积除以他自己右手上的数，然后向下取整得到的结果。  国王不希望某一个大臣获得特别多的奖赏，所以他想请你帮他重新安排一下队伍

【本题实测记录】
 题面逐字「排在该大臣**前面**的所有人的左手乘积」除以自己右手 —— 不含自己（本轮抓到并修掉）；std 按 a·b 升序贪心 + 手写高精度，对拍限 n≤6

【题面样例】
 样例 1 输入：3  / 1 1  / 2 3  / 7 4  / 4 6
 样例 1 输出：2

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1080 国王游戏 · std（按 a*b 升序贪心 + 手写高精度乘/除/比较）：
// 经典交换论证：相邻两大臣 i,j 的最优次序由 a_i*b_i ≤ a_j*b_j 决定。
#include <bits/stdc++.h>
using namespace std;
struct Big{
    vector<int> d;                 // 低位在前，十进制
    Big(long long v=0){ if(v==0)d={0}; while(v){ d.push_back((int)(v%10)); v/=10; } }
};
Big mul(const Big&x,int m){
    Big r; r.d.assign(x.d.size()+6,0); long long carry=0;
    for(size_t i=0;i<r.d.size();i++){
        long long v=carry+(i<x.d.size()?x.d[i]:0LL)*m;
        r.d[i]=(int)(v%10); carry=v/10;
    }
    while(r.d.size()>1 && r.d.back()==0) r.d.pop_back();
    return r;
}
Big divi(const Big&x,int m){      // 返回 x / m 的商
    Big q; q.d.assign(x.d.size(),0); long long rem=0;
    for(int i=(int)x.d.size()-1;i>=0;i--){
        long long cur=rem*10+x.d[i];
        q.d[i]=(int)(cur/m); rem=cur%m;
    }
    while(q.d.size()>1 && q.d.back()==0) q.d.pop_back();
    return q;
}
bool lessBig(const Big&a,const Big&b){
    if(a.d.size()!=b.d.size()) return a.d.size()<b.d.size();
    for(int i=(int)a.d.size()-1;i>=0;i--) if(a.d[i]!=b.d[i]) return a.d[i]<b.d[i];
    return false;
}
void printBig(const Big&x){ for(int i=(int)x.d.size()-1;i>=0;i--) cout<<x.d[i]; cout<<"\n"; }
int main(){
    int n; if(!(cin>>n)) return 0;
    long long a0,b0; cin>>a0>>b0;
    vector<pair<long long,long long>> v(n);   // (a,b)
    for(int i=0;i<n;i++) cin>>v[i].first>>v[i].second;
    sort(v.begin(),v.end(),[](auto&x,auto&y){ return x.first*x.second < y.first*y.second; });
    Big prod(a0), best(0);
    for(auto&p:v){
        // 题面逐字：「排在该大臣**前面**的所有人的左手上的数的乘积」除以自己右手 —— 不含自己
        Big q=divi(prod,(int)p.second);
        if(lessBig(best,q)) best=q;
        prod=mul(prod,(int)p.first);
    }
    printBig(best); return 0;
}
