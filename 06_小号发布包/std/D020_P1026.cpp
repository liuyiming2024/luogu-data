/*
============================================================================
 P1026  [NOIP 2001 提高组] 统计单词个数
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D020 ｜ 主题：搜索与剪枝 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1026
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1026 朴素：枚举全部 k-1 个切点组合逐段计数（k≤3，如实标注）。
实现文件：`tools/std/brute/P1026.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：见题面存档。

第 1 级 · 瓶颈在哪
朴素版慢在「P1026 朴素：枚举全部 k-1 个切点组合逐段计数（k≤3，如实标注）。」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1026 std：从右往左算 num[l][r]，再 dp[t][i]=max dp[t-1][j]+num[j+1][i]。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1026.py

【原题面摘要（逐字截取）】
 给出一个长度不超过 $200$ 的由小写英文字母组成的字母串（该字串以每行 $20$ 个字母的方式输入，且保证每行一定为 $20$ 个）。要求将此字母串分成  $k$ 份，且每份中包含的单词个数加起来总数最大。    每份中包含的单词可以部分重叠。当选用一个单词之后，其第一个字母不能再用。例如字符串 `this` 中可包含 `this` 和 `is`，选用 `this` 之后就不能包含  `th`。  单词在给出的一个不超过 $6$ 个

【题面样例】
 样例 1 输入：1 3 / thisisabookyouareaoh / 4 / is / a / ok / sab
 样例 1 输出：7

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1026 std：从右往左算 num[l][r]，再 dp[t][i]=max dp[t-1][j]+num[j+1][i]。
#include <bits/stdc++.h>
using namespace std;int main(){int p,k;if(!(cin>>p>>k))return 0;string s,tmp;
 for(int i=0;i<p;i++){cin>>tmp;s+=tmp;}int L=(int)s.size();s=" "+s;int sd;cin>>sd;vector<string>w(sd);
 for(int i=0;i<sd;i++)cin>>w[i];vector<int>mend(L+2,1000000000);
 for(int i=1;i<=L;i++)for(string&x:w)if(i+(int)x.size()-1<=L&&s.substr(i,x.size())==x)mend[i]=min(mend[i],i+(int)x.size()-1);
 vector<vector<int>>num(L+2,vector<int>(L+2,0));
 for(int r=1;r<=L;r++)for(int l=r;l>=1;l--)num[l][r]=num[l+1][r]+(mend[l]<=r?1:0);
 const int NEG=-1000000000;vector<vector<int>>dp(k+1,vector<int>(L+1,NEG));dp[0][0]=0;
 for(int t=1;t<=k;t++)for(int i=t;i<=L;i++)for(int j=t-1;j<i;j++)dp[t][i]=max(dp[t][i],dp[t-1][j]+num[j+1][i]);
 cout<<dp[k][L]<<'\n';return 0;}
