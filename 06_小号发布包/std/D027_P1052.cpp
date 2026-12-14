/*
============================================================================
 P1052  [NOIP 2005 提高组] 过河
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D027 ｜ 主题：动态规划 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1052
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
题面直译的朴素实现（见仓库 tools/std/brute/）
实现文件：`tools/std/brute/P1052.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤L≤10^9，1≤S≤T≤10，1≤M≤100；对拍限 L≤300。

第 1 级 · 瓶颈在哪
朴素版慢在「题面直译的朴素实现（见仓库 tools/std/brute/）」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1052 过河 · std（石子坐标距离压缩 + DP）： 相邻石子间距 d > S*T 时压到 S*T + (d mod S)，保持 mod S 余数类即可达性等价； 压缩后 DP 长度约 M*S*T+T，可处理 L≤1e9。dp[i]=到达 i 的最少踩石子数。 include <bits/s」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1052.py

【原题面摘要（逐字截取）】
 在河上有一座独木桥，一只青蛙想沿着独木桥从河的一侧跳到另一侧。在桥上有一些石子，青蛙很讨厌踩在这些石子上。由于桥的长度和青蛙一次跳过的距离都是正整数，我们可以把独木桥上青蛙可能到达的点看成数轴上的一串整点：$0,1,\cdots,L$（其中 $L$ 是桥的长度）。坐标为 $0$ 的点表示桥的起点，坐标为 $L$ 的点表示桥的终点。青蛙从桥的起点开始，不停的向终点方向跳跃。一次跳跃的距离是 $S$ 到 $T$ 之间的任意正整数（包括 $S

【本题实测记录】
 压缩：相邻间距 d>S*T 时压到 S*T+(d mod S)，保持 mod S 余数类；对拍限 L≤300，不假装覆盖 L≤10^9

【题面样例】
 样例 1 输入：10 / 2 3 5 / 2 3 5 6 7
 样例 1 输出：2

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1052 过河 · std（石子坐标距离压缩 + DP）：
// 相邻石子间距 d > S*T 时压到 S*T + (d mod S)，保持 mod S 余数类即可达性等价；
// 压缩后 DP 长度约 M*S*T+T，可处理 L≤1e9。dp[i]=到达 i 的最少踩石子数。
#include <bits/stdc++.h>
using namespace std;
int main(){
    long long L; int S,T,M;
    if(!(cin>>L)) return 0;
    cin>>S>>T>>M;
    vector<long long> st(M);
    for(int i=0;i<M;i++) cin>>st[i];
    sort(st.begin(),st.end());
    const long long CAP=1LL*S*T;
    vector<long long> c(M);
    long long prev=0, acc=0;
    for(int i=0;i<M;i++){
        long long d=st[i]-prev;
        if(d>CAP) d=CAP+(d%S);
        acc+=d; c[i]=acc; prev=st[i];
    }
    long long d=L-prev;
    if(d>CAP) d=CAP+(d%S);
    long long CL=acc+d;                       // 压缩后的终点坐标
    const int INF=1e9;
    vector<int> dp(CL+T+1, INF), isStone(CL+T+1,0);
    for(int i=0;i<M;i++) if(c[i]<=CL) isStone[(int)c[i]]=1;
    dp[0]=0; int ans=INF;
    for(long long i=0;i<=CL;i++){
        if(dp[i]>=INF) continue;
        for(int j=S;j<=T;j++){
            long long nx=i+j;
            if(nx>=CL){ ans=min(ans,dp[i]); continue; }
            dp[nx]=min(dp[nx], dp[i]+isStone[nx]);
        }
    }
    ans=min(ans, dp[CL]);
    cout<<ans<<'\n'; return 0;
}
