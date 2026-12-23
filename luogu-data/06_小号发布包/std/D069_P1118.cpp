/*
============================================================================
 P1118  [USACO06FEB] Backward Digit Sums G/S
 洛谷官方难度：3/7 普及/提高−（黄）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D069 ｜ 主题：搜索与剪枝 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1118
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1118 朴素（枚举全部排列，**显式逐层构造加法三角**求和，不用二项式系数；按字典序取首个命中）：
实现文件：`tools/std/brute/P1118.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤N≤12、sum≤12345；对拍限 N≤7（枚举全部排列显式构造加法三角）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1118 朴素（枚举全部排列，**显式逐层构造加法三角**求和，不用二项式系数；按字典序取首个命中）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1118 · std（杨辉三角系数 + 按字典序升序 DFS，首个命中即最小答案）： 最终和 = Σ C(N-1,i) * a[i]；剪枝用「剩余位置填最小/最大可能值」的上下界。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1118.py

【原题面摘要（逐字截取）】
 FJ 和他的奶牛们喜欢玩一个心算游戏。他们将数字从 $1$ 到 $N(1 \le N \le 12)$ 按某种顺序写下来，然后将相邻的数字相加，得到一个数字更少的新列表。他们重复这个过程，直到只剩下一个数字。例如，游戏的一种情况（当 $N=4$ 时）可能是这样的：  ```cpp     3   1   2   4       4   3   6         7   9          16 ``` 在 FJ 背后，奶牛们开始玩一

【题面样例】
 样例 1 输入：4 16
 样例 1 输出：3 1 2 4

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1118 · std（杨辉三角系数 + 按字典序升序 DFS，首个命中即最小答案）：
// 最终和 = Σ C(N-1,i) * a[i]；剪枝用「剩余位置填最小/最大可能值」的上下界。
#include <bits/stdc++.h>
using namespace std;
int N, target;
long long C[13][13];
vector<int> a, ans;
bool used[13];
bool done=false;
bool dfs(int pos, long long cur){
    if(done) return true;
    if(pos==N){
        if(cur==target){ ans=a; done=true; return true; }
        return false;
    }
    // 剩余系数按降序配最小可用数字 → 下界；配最大 → 上界
    vector<long long> coef;
    for(int i=pos;i<N;i++) coef.push_back(C[N-1][i]);
    sort(coef.begin(),coef.end(),greater<long long>());
    vector<int> av;
    for(int v=1;v<=N;v++) if(!used[v]) av.push_back(v);
    long long lo=cur, hi=cur;
    for(size_t i=0;i<coef.size();i++){ lo+=coef[i]*av[i]; hi+=coef[i]*av[av.size()-1-i]; }
    if(lo>target || hi<target) return false;
    for(int v=1;v<=N;v++) if(!used[v]){
        used[v]=true; a.push_back(v);
        if(dfs(pos+1, cur+C[N-1][pos]*v)) return true;
        a.pop_back(); used[v]=false;
    }
    return false;
}
int main(){
    if(!(cin>>N>>target)) return 0;
    for(int i=0;i<=N;i++){ C[i][0]=C[i][i]=1; for(int j=1;j<i;j++) C[i][j]=C[i-1][j-1]+C[i-1][j]; }
    dfs(0,0);
    if(done){ for(int i=0;i<N;i++){ if(i) cout<<" "; cout<<ans[i]; } cout<<"\n"; }
    return 0;                                   // 题面逐字：无解时什么也不输出
}
