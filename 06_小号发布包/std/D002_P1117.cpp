/*
============================================================================
 P1117  [NOI2016] 优秀的拆分
 洛谷官方难度：7/7 NOI/NOI+/CTSC（黑）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D002 ｜ 主题：字符串与哈希 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1117
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1117 朴素（**枚举所有子串、所有 AABB 拆分，直接字符串切片比较**；不做哈希/差分）：
实现文件：`tools/std/brute/P1117.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：多组小写串；对拍限 T≤3、|S|≤10（枚举所有子串所有拆分）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1117 朴素（**枚举所有子串、所有 AABB 拆分，直接字符串切片比较**；不做哈希/差分）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1117 [NOI2016] 优秀的拆分 · std（字符串哈希 + 按长度分块 + 差分统计）： a[i] = 以 i 结尾的形如 AA 的串个数；b[i] = 以 i 开头的形如 AA 的串个数。 答案 = Σ a[i] * b[i+1]（每个 AABB 唯一对应一个分界点 i）。 对每个 l」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1117.py

【原题面摘要（逐字截取）】
 如果一个字符串可以被拆分为 $\text{AABB}$ 的形式，其中 $\text{A}$ 和 $\text{B}$ 是任意**非空**字符串，则我们称该字符串的这种拆分是优秀的。   例如，对于字符串 $ \texttt{aabaabaa} $ ，如果令 $\text{A}=\texttt{aab}$，$\text{B}=\texttt{a}$，我们就找到了这个字符串拆分成 $\text{AABB}$ 的一种方式。  一个字符串可能没

【本题实测记录】
 std 用字符串哈希 + 按长度分块 + 差分统计 a[i]（以 i 结尾的 AA）/b[i]（以 i 开头的 BB），ans=Σa[i]b[i+1]。本轮抓到并修掉「分块上界未夹到 i−1 导致相邻两块重复计数」的 bug（样例 8/14/9/13 → 3/5/4/7）；30 组 ab 串扩测零不一致

【题面样例】
 样例 1 输入：4 / aabbbb / cccccc / aabaabaabaa / bbaabaababaaba
 样例 1 输出：3 / 5 / 4 / 7

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1117 [NOI2016] 优秀的拆分 · std（字符串哈希 + 按长度分块 + 差分统计）：
// a[i] = 以 i 结尾的形如 AA 的串个数；b[i] = 以 i 开头的形如 AA 的串个数。
// 答案 = Σ a[i] * b[i+1]（每个 AABB 唯一对应一个分界点 i）。
// 对每个 len，枚举第二段起点 i（步长 len），用 LCS/LCP 求跨块边界能延伸的范围，
// 得到一整段合法起点 s，用差分数组批量给 a/b 加 1。O(n log n)。
#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
const ull BASE = 911382323ull;
string s; int n;
vector<ull> H, P;
ull sub(int l,int r){ // [l,r) 的哈希
    if(l>=r) return 0;
    return H[r]-H[l]*P[r-l];
}
int lcp(int i,int j,int lim){ // 最多 lim 个，且 j+lim<=n
    lim = min(lim, n-j);
    if(lim<=0) return 0;
    int lo=0,hi=lim;
    while(lo<hi){ int mid=(lo+hi+1)/2; if(sub(i,i+mid)==sub(j,j+mid)) lo=mid; else hi=mid-1; }
    return lo;
}
int lcs(int i,int j,int lim){ // 向前比较 s[i-k] 与 s[j-k]，最多 lim 个
    lim = min(lim, i+1);
    if(lim<=0) return 0;
    int lo=0,hi=lim;
    while(lo<hi){ int mid=(lo+hi+1)/2;
        if(sub(i-mid+1,i+1)==sub(j-mid+1,j+1)) lo=mid; else hi=mid-1; }
    return lo;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        cin>>s; n=(int)s.size();
        H.assign(n+1,0); P.assign(n+1,1);
        for(int i=0;i<n;i++){ H[i+1]=H[i]*BASE+(ull)(unsigned char)s[i]; P[i+1]=P[i]*BASE; }
        vector<long long> da(n+2,0), db(n+2,0);
        for(int len=1; len*2<=n; len++){
            for(int i=len; i+len<=n; i+=len){
                int l=lcs(i-1, i+len-1, len);
                int r=lcp(i, i+len, len);
                if(l+r < len) continue;
                // 每个 AA 只归给「边界 t=s+len 落在 [i, i+len)」的那一块：
                // 故 s < i，即 hi 必须夹到 i-1；否则相邻两块会重复计数同一个 AA。
                int lo=i-l, hi=min(i+r-len, i-1);
                if(lo>hi) continue;
                // s -> AA 结束于 s+2len-1，故 a 在 [lo+2len-1, hi+2len-1] 加 1
                da[lo+2*len-1] += 1; da[hi+2*len] -= 1;
                // b 在 [lo, hi] 加 1
                db[lo] += 1; db[hi+1] -= 1;
            }
        }
        long long ans=0, ca=0, cb=0;
        vector<long long> a(n,0), b(n,0);
        for(int i=0;i<n;i++){ ca+=da[i]; a[i]=ca; cb+=db[i]; b[i]=cb; }
        for(int i=0;i+1<n;i++) ans += a[i]*b[i+1];
        cout<<ans<<'\n';
    }
    return 0;
}
