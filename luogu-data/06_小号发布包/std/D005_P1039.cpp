/*
============================================================================
 P1039  [NOIP 2003 提高组] 侦探推理
 洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D005 ｜ 主题：模拟与数学 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1039
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1039 朴素（显式枚举「谁说谎」的 2^M 标签组合，从说谎者侧出发，
实现文件：`tools/std/brute/P1039.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤M≤20，0≤N≤M，1≤P≤100；对拍限 M≤6。

第 1 级 · 瓶颈在哪
朴素版慢在「P1039 朴素（显式枚举「谁说谎」的 2^M 标签组合，从说谎者侧出发，」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1039 侦探推理 · std（枚举 罪犯×星期 → 统计确定说谎/真话/未定人数）： 每人若证词真值同时含真与假则矛盾；可行 ⟺ L ≤ N ≤ L+未定数。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1039.py

【原题面摘要（逐字截取）】
 明明同学最近迷上了侦探漫画《柯南》并沉醉于推理游戏之中，于是他召集了一群同学玩推理游戏。游戏的内容是这样的，明明的同学们先商量好由其中的一个人充当罪犯（在明明不知情的情况下），明明的任务就是找出这个罪犯。接着，明明逐个询问每一个同学，被询问者可能会说：  $$ \def\arraystretch{1.5} \begin{array}{|l|l|}\hline \textbf{\textsf{证词内容}} & \textbf{\texts

【题面样例】
 样例 1 输入：3 1 5 / MIKE / CHARLES / KATE / MIKE: I am guilty. / MIKE: Today is Sunday. / CHARLES: MIKE is guilty. / KATE: I am guilty. / KATE: How are you??
 样例 1 输出：MIKE

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1039 侦探推理 · std（枚举 罪犯×星期 → 统计确定说谎/真话/未定人数）：
// 每人若证词真值同时含真与假则矛盾；可行 ⟺ L ≤ N ≤ L+未定数。
#include <bits/stdc++.h>
using namespace std;
const vector<string> WEEK={"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
int M,N,P; vector<string> names; vector<pair<string,string>> stmt;
// 返回 -1=无关证词；0/1=真值
int truth(const string& speaker,const string& c,const string& culprit,const string& day){
    if(c=="I am guilty.") return speaker==culprit;
    if(c=="I am not guilty.") return speaker!=culprit;
    if(c.rfind("Today is ",0)==0 && c.size()>11 && c.back()=='.'){
        string d=c.substr(9,c.size()-10);
        if(find(WEEK.begin(),WEEK.end(),d)!=WEEK.end()) return d==day;
        return -1;
    }
    const string g=" is guilty.", ng=" is not guilty.";
    if(c.size()>g.size() && c.compare(c.size()-g.size(),g.size(),g)==0){
        string who=c.substr(0,c.size()-g.size());
        if(find(names.begin(),names.end(),who)!=names.end()) return who==culprit;
        return -1;
    }
    if(c.size()>ng.size() && c.compare(c.size()-ng.size(),ng.size(),ng)==0){
        string who=c.substr(0,c.size()-ng.size());
        if(find(names.begin(),names.end(),who)!=names.end()) return who!=culprit;
        return -1;
    }
    return -1;
}
int main(){
    if(!(cin>>M>>N>>P)) return 0;
    names.resize(M);
    for(int i=0;i<M;i++) cin>>names[i];
    string line; getline(cin,line);
    for(int i=0;i<P;i++){ getline(cin,line); size_t q=line.find(": ");
        stmt.push_back({line.substr(0,q), q==string::npos? "":line.substr(q+2)}); }
    set<string> feasible;
    for(auto&culprit:names) for(auto&day:WEEK){
        vector<int> st(M,0);   // 0 未定 / 1 全真 / 2 全假 / 3 矛盾
        bool bad=false;
        for(auto&sp:stmt){
            int t=truth(sp.first,sp.second,culprit,day);
            if(t<0) continue;
            auto it=find(names.begin(),names.end(),sp.first);
            if(it==names.end()) continue;
            int id=(int)(it-names.begin());
            int want=t?1:2;
            if(st[id]==0) st[id]=want;
            else if(st[id]!=want){ bad=true; break; }
        }
        if(bad) continue;
        int L=0,unk=0;
        for(int v:st){ if(v==2) L++; else if(v==0) unk++; }
        if(L<=N && N<=L+unk) feasible.insert(culprit);
    }
    if(feasible.empty()) cout<<"Impossible\n";
    else if(feasible.size()>1) cout<<"Cannot Determine\n";
    else cout<<*feasible.begin()<<"\n";
    return 0;
}
