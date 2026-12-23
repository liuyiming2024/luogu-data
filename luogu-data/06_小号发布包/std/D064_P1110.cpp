/*
============================================================================
 P1110  [ZJOI2007] 报表统计
 洛谷官方难度：3/7 普及/提高−（黄）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D064 ｜ 主题：贪心与排序 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1110
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1110 朴素（**每次操作后重建完整序列并暴力双扫描**求两个答案，不维护任何 multiset）：
实现文件：`tools/std/brute/P1110.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n,m≤5×10^5、值≤5×10^8；对拍限 n≤6、m≤10。

第 1 级 · 瓶颈在哪
朴素版慢在「P1110 朴素（**每次操作后重建完整序列并暴力双扫描**求两个答案，不维护任何 multiset）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1110 报表统计 · std（链表 + 两个 multiset 增量维护）： INSERT i k 挂在「原数列第 i 个元素及其已插入串」的末尾； gaps 维护当前序列相邻差绝对值，sv/sg 维护所有值的排序相邻差。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1110.py

【原题面摘要（逐字截取）】
 小 Q 的妈妈是一个出纳，经常需要做一些统计报表的工作。今天是妈妈的生日，小 Q 希望可以帮妈妈分担一些工作，作为她的生日礼物之一。  经过仔细观察，小 Q 发现统计一张报表实际上是维护一个非负整数数列，并且进行一些查询操作。  在最开始的时候，有一个长度为 $n$ 的整数序列 $a$，并且有以下三种操作：          - `INSERT i k`：在原数列的第 $i$ 个元素后面添加一个新元素 $k$；如果原数列的第 $i$ 个

【本题实测记录】
 std 用链表 + gaps multiset + 有序值 sv/sg multiset 增量维护 O(log n)/操作；INSERT 挂在原第 i 个元素及其已插入串的末尾

【题面样例】
 样例 1 输入：3 5 / 5 3 1 / INSERT 2 9 / MIN_SORT_GAP / INSERT 2 6 / MIN_GAP / MIN_SORT_GAP
 样例 1 输出：2 / 2 / 1

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1110 报表统计 · std（链表 + 两个 multiset 增量维护）：
// INSERT i k 挂在「原数列第 i 个元素及其已插入串」的末尾；
// gaps 维护当前序列相邻差绝对值，sv/sg 维护所有值的排序相邻差。
#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,m; if(!(cin>>n>>m)) return 0;
    vector<long long> val(1,0), a(n+1);
    vector<int> nxt(1,0), tail(n+1);
    for(int i=1;i<=n;i++){
        cin>>a[i]; val.push_back(a[i]);
        nxt.push_back(i<n?i+1:0); tail[i]=i;
    }
    int tot=n;
    multiset<long long> gaps, sv, sg;
    auto llabs2=[](long long x){ return x<0?-x:x; };
    for(int i=1;i<n;i++) gaps.insert(llabs2(val[i]-val[i+1]));
    auto add_sorted=[&](long long x){
        auto it=sv.lower_bound(x);
        bool hasPred=(it!=sv.begin()), hasSucc=(it!=sv.end());
        long long pred=hasPred?*prev(it):0, succ=hasSucc?*it:0;
        if(hasPred&&hasSucc){ auto g=sg.find(succ-pred); if(g!=sg.end()) sg.erase(g); }
        if(hasPred) sg.insert(x-pred);
        if(hasSucc) sg.insert(succ-x);
        sv.insert(x);
    };
    for(int i=1;i<=n;i++) add_sorted(a[i]);
    string op;
    for(int q=0;q<m;q++){
        cin>>op;
        if(op=="INSERT"){
            int i; long long k; cin>>i>>k;
            int u=tail[i], v=nxt[u];
            if(v){ auto g=gaps.find(llabs2(val[u]-val[v])); if(g!=gaps.end()) gaps.erase(g); }
            gaps.insert(llabs2(val[u]-k));
            if(v) gaps.insert(llabs2(k-val[v]));
            val.push_back(k); nxt.push_back(v); ++tot;
            nxt[u]=tot; tail[i]=tot;
            add_sorted(k);
        } else if(op=="MIN_GAP") cout<<*gaps.begin()<<"\n";
        else cout<<*sg.begin()<<"\n";
    }
    return 0;
}
