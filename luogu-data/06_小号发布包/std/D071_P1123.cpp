/*
============================================================================
 P1123  取数游戏
 洛谷官方难度：3/7 普及/提高−（黄）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D071 ｜ 主题：动态规划 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1123
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1123 朴素（**枚举全部 2^(N*M) 格子子集**，逐个检查任意两选中格是否 8 邻域冲突）：
实现文件：`tools/std/brute/P1123.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：N,M≤6、T≤20、a≤10^5；对拍限 N,M≤3、T≤2（枚举全部格子子集）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1123 朴素（**枚举全部 2^(N*M) 格子子集**，逐个检查任意两选中格是否 8 邻域冲突）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1123 取数游戏 · std（逐行状态压缩 DP）： 题面逐字：任意两选中格在 8 邻域内即非法 → 同行内列差 ≥2，相邻行间列差 ≥2。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1123.py

【原题面摘要（逐字截取）】
 一个 $N\times M$ 的由非负整数构成的数字矩阵，你需要在其中取出若干个数字，使得取出的任意两个数字不相邻（若一个数字在另外一个数字相邻 $8$ 个格子中的一个即认为这两个数字相邻），求取出数字和最大是多少。

【题面样例】
 样例 1 输入：3 / 4 4 / 67 75 63 10 / 29 29 92 14 / 21 68 71 56 / 8 67 91 25 / 2 3 / 87 70 85 / 10 3 17 / 3 3 / 1 1 1 / 1 99 1 / 1 1 1
 样例 1 输出：271 / 172 / 99

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1123 取数游戏 · std（逐行状态压缩 DP）：
// 题面逐字：任意两选中格在 8 邻域内即非法 → 同行内列差 ≥2，相邻行间列差 ≥2。
#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        int N,M; cin>>N>>M;
        vector<vector<int>> a(N, vector<int>(M));
        for(int i=0;i<N;i++) for(int j=0;j<M;j++) cin>>a[i][j];
        vector<int> masks;
        for(int m=0;m<(1<<M);m++) if((m&(m<<1))==0) masks.push_back(m);
        vector<int> val;
        for(int m:masks){ int s=0; for(int j=0;j<M;j++) if(m>>j&1) s+=0; val.push_back(s); }
        vector<vector<long long>> dp(N, vector<long long>(masks.size(),-1));
        for(size_t mi=0;mi<masks.size();mi++){
            int m=masks[mi]; long long s=0;
            for(int j=0;j<M;j++) if(m>>j&1) s+=a[0][j];
            dp[0][mi]=s;
        }
        for(int i=1;i<N;i++) for(size_t mi=0;mi<masks.size();mi++){
            int m=masks[mi]; long long s=0;
            for(int j=0;j<M;j++) if(m>>j&1) s+=a[i][j];
            for(size_t pj=0;pj<masks.size();pj++){
                int pm=masks[pj];
                if(((pm|(pm<<1)|(pm>>1))&m)!=0) continue;   // 8 邻域冲突
                if(dp[i-1][pj]<0) continue;
                dp[i][mi]=max(dp[i][mi], dp[i-1][pj]+s);
            }
        }
        cout<<*max_element(dp[N-1].begin(),dp[N-1].end())<<"\n";
    }
    return 0;
}
