/*
============================================================================
 P1023  [NOIP 2000 普及组] 税收与补贴问题
 洛谷官方难度：3/7 普及/提高−（黄）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D045 ｜ 主题：字符串与哈希 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1023
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
题面直译的朴素实现（见仓库 tools/std/brute/）
实现文件：`tools/std/brute/P1023.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：见题面存档。

第 1 级 · 瓶颈在哪
朴素版慢在「题面直译的朴素实现（见仓库 tools/std/brute/）」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1023 std：volume() 按段线性插值 + 最高价外递减；枚举补贴按 |s| 取最小。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1023.py

【原题面摘要（逐字截取）】
 你是某家咨询公司的项目经理，现在你已经知道政府对某种商品的预期价格，以及在各种价位上的销售情况。要求你确定政府对此商品是应收税还是补贴的最少金额（也为整数），才能使商家在这样一种政府预期的价格上，获取相对其他价位上的最大总利润。  - 总利润 $=$ 单位商品利润 $\times$ 销量 - 单位商品利润 $=$ 单位商品价格 $-$ 单位商品成本（减去税金 或者 加上补贴） 

【题面样例】
 样例 1 输入：31 / 28 130 / 30 120 / 31 110 / -1  -1 / 15
 样例 1 输出：4

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1023 std：volume() 按段线性插值 + 最高价外递减；枚举补贴按 |s| 取最小。
#include <bits/stdc++.h>
using namespace std;int main(){int E;if(!(cin>>E))return 0;long long C,V0;cin>>C>>V0;
 vector<pair<long long,long long>>pt;pt.push_back({C,V0});long long u,v;
 while(cin>>u>>v){if(u==-1&&v==-1)break;pt.push_back({u,v});}long long d;cin>>d;sort(pt.begin(),pt.end());
 long long maxp=pt.back().first,maxv=pt.back().second;
 auto volume=[&](long long p)->long long{if(p<=maxp){
  for(size_t i=0;i+1<pt.size();i++)if(p>=pt[i].first&&p<=pt[i+1].first){long long dx=pt[i+1].first-pt[i].first;if(dx==0)return pt[i].second;
   long long dy=pt[i+1].second-pt[i].second,num=dy*(p-pt[i].first);
   return pt[i].second+(num>=0?num/dx:-((-num+dx-1)/dx));}return pt[0].second;}
  return maxv-d*(p-maxp);};
 long long hiP=maxp+(d>0?maxv/d+2:2),vE=volume(E);int ans=0;bool found=false;
 for(int mag=0;mag<=2000&&!found;mag++)for(int sgn=-1;sgn<=1;sgn+=2){
  if(mag==0&&sgn==1)continue;long long s=(long long)sgn*mag,profitE=(E-C+s)*max(0LL,vE);bool ok=true;
  for(long long p=C;p<=hiP;p++){long long vv=volume(p);if(vv<=0)continue;if((p-C+s)*vv>profitE){ok=false;break;}}
  if(ok){ans=(int)s;found=true;break;}}
 if(!found){cout<<"NO SOLUTION\n";return 0;}cout<<ans<<'\n';return 0;}
