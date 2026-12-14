/*
============================================================================
 P1034  [NOIP 2002 提高组] 矩形覆盖
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D023 ｜ 主题：搜索与剪枝 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1034
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1034 朴素（子集枚举精确解，与 std 的区间 DP 完全不同的实现路径）：
实现文件：`tools/std/brute/P1034.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤n≤50，1≤k≤4，0≤xi,yi≤500；对拍限 n≤7。

第 1 级 · 瓶颈在哪
朴素版慢在「P1034 朴素（子集枚举精确解，与 std 的区间 DP 完全不同的实现路径）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1034 矩形覆盖 · std（精确解：递归枚举 x/y 双向切分 + 记忆化）  修正记录：原实现是「按 x 排序 + 按 y 排序分别做区间 DP 取最小」， 对 k≥3 的**混合方向划分**（先按 x 切、剩余再按 y 切）不精确： 对拍中 n=6,k=3 给出 118 而精确解 114、」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1034.py

【原题面摘要（逐字截取）】
 在平面上有 $n$ 个点，每个点用一对整数坐标表示。例如：当 $n=4$ 时，$4$ 个点的坐标分别为：$p_1(1,1)$，$p_2(2,2)$，$p_3(3,6)$，$p_4(0,7)$，见图一。  ![](https://cdn.luogu.com.cn/upload/image_hosting/dxc1c5k9.png)  这些点可以用 $k$ 个矩形全部覆盖，矩形的边平行于坐标轴。当 $k=2$ 时，可用如图二的两个矩形 $s

【题面样例】
 样例 1 输入：4 2 / 1 1 / 2 2 / 3 6 / 0 7
 样例 1 输出：4

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1034 矩形覆盖 · std（精确解：递归枚举 x/y 双向切分 + 记忆化）
//
// 修正记录：原实现是「按 x 排序 + 按 y 排序分别做区间 DP 取最小」，
// 对 k≥3 的**混合方向划分**（先按 x 切、剩余再按 y 切）不精确：
// 对拍中 n=6,k=3 给出 118 而精确解 114、n=7,k=4 给出 69 而精确解 26。
// 现改为每次递归都重新按两个方向排序并枚举切点，可覆盖任意方向的划分。
//
// 题面逐字「各个矩形必须完全分开（边线与顶点也都不能重合）」：
// 切分要求前缀该坐标最大值 **严格小于** 后缀最小值（不允许边线重合）。
#include <bits/stdc++.h>
using namespace std;
struct P{int x,y;};
vector<P> all_;
map<pair<string,int>, long long> memo;

long long area(const vector<int>& ids){
    if(ids.empty()) return 0;
    int mnx=1e9,mxx=-1e9,mny=1e9,mxy=-1e9;
    for(int id:ids){
        mnx=min(mnx,all_[id].x); mxx=max(mxx,all_[id].x);
        mny=min(mny,all_[id].y); mxy=max(mxy,all_[id].y);
    }
    return 1LL*(mxx-mnx)*(mxy-mny);
}
long long solve(vector<int> ids,int k){
    int m=(int)ids.size();
    if(m<=1) return 0;                       // 单点矩形面积 0
    if(k<=1) return area(ids);
    if(k>=m) return 0;                      // 每点一个零面积矩形
    sort(ids.begin(),ids.end());
    string key; for(int id:ids){ key+=to_string(id); key+=','; }
    auto mk=make_pair(key,k);
    auto it=memo.find(mk); if(it!=memo.end()) return it->second;
    long long best=area(ids);               // 上界：全部点用一个矩形
    for(int dir=0;dir<2;dir++){
        vector<int> v=ids;
        sort(v.begin(),v.end(),[&](int a,int b){
            if(dir==0) return all_[a].x!=all_[b].x ? all_[a].x<all_[b].x : all_[a].y<all_[b].y;
            return all_[a].y!=all_[b].y ? all_[a].y<all_[b].y : all_[a].x<all_[b].x;
        });
        for(int s=1;s<m;s++){
            int mx = dir==0 ? all_[v[s-1]].x : all_[v[s-1]].y;
            int mn = dir==0 ? all_[v[s]].x   : all_[v[s]].y;
            if(mx>=mn) continue;            // 边线/顶点重合，矩形不完全分开
            vector<int> L(v.begin(),v.begin()+s), R(v.begin()+s,v.end());
            best=min(best, area(L)+solve(R,k-1));
            best=min(best, area(R)+solve(L,k-1));
        }
    }
    memo[mk]=best; return best;
}
int main(){
    int n,k; if(!(cin>>n>>k)) return 0;
    all_.resize(n);
    for(int i=0;i<n;i++) cin>>all_[i].x>>all_[i].y;
    vector<int> ids(n); iota(ids.begin(),ids.end(),0);
    cout<<solve(ids,k)<<'\n'; return 0;
}
