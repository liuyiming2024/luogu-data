/*
============================================================================
 P1032  [NOIP 2002 提高组] 字串变换（疑似错题）
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D022 ｜ 主题：搜索与剪枝 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1032
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
题面直译的朴素实现（见仓库 tools/std/brute/）
实现文件：`tools/std/brute/P1032.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：见题面存档。

第 1 级 · 瓶颈在哪
朴素版慢在「题面直译的朴素实现（见仓库 tools/std/brute/）」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1032 std：BFS，规则在所有出现位置替换，深度≤10，串长≤20。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1032.py

【原题面摘要（逐字截取）】
 已知有两个字串 $A,B$ 及一组字串变换的规则（至多 $6$ 个规则），形如：  - $A_1\to B_1$。 - $A_2\to B_2$。  规则的含义为：在 $A$ 中的子串 $A_1$ 可以变换为 $ B_1$，$A_2$ 可以变换为 $B_2\cdots$。  例如：$A=\texttt{abcd}$，$B＝\texttt{xyz}$，  变换规则为：  - $\texttt{abc}\rightarrow\texttt{

【本题实测记录】
 题目标注「疑似错题」；对拍只在构造的合法短串上做，不声称覆盖全站数据

【题面样例】
 样例 1 输入：abcd xyz / abc xu / ud y / y yz
 样例 1 输出：3

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1032 std：BFS，规则在所有出现位置替换，深度≤10，串长≤20。
#include <bits/stdc++.h>
using namespace std;int main(){string A,B;if(!(cin>>A>>B))return 0;vector<pair<string,string>>rules;string x,y;
 while(cin>>x>>y)rules.push_back({x,y});if(A==B){cout<<0<<'\n';return 0;}
 map<string,int>seen;queue<pair<string,int>>q;seen[A]=0;q.push({A,0});
 while(!q.empty()){auto[s,d]=q.front();q.pop();if(d>=10)continue;
  for(auto&r:rules){size_t pos=0;while((pos=s.find(r.first,pos))!=string::npos){
   string ns=s.substr(0,pos)+r.second+s.substr(pos+r.first.size());
   if(ns.size()<=20){if(ns==B){int ans=d+1;cout<<ans<<'\n';return 0;}
    if(!seen.count(ns)){seen[ns]=d+1;q.push({ns,d+1});}}pos++;}}}
 cout<<"NO ANSWER!\n";return 0;}
