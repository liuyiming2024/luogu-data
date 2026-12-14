/*
============================================================================
 P1027  [NOIP 2001 提高组] Car 的旅行路线
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D021 ｜ 主题：图论与树上问题 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1027
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
题面直译的朴素实现（见仓库 tools/std/brute/）
实现文件：`tools/std/brute/P1027.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：见题面存档。

第 1 级 · 瓶颈在哪
朴素版慢在「题面直译的朴素实现（见仓库 tools/std/brute/）」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1027 std：找直角点定第 4 点；4S 点图 Dijkstra（超级源 = A 城 4 机场）。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1027.py

【原题面摘要（逐字截取）】
 又到暑假了，住在城市 A 的 Car 想和朋友一起去城市旅游。   她知道每个城市都有 $4$ 个飞机场，分别位于一个矩形的 $4$ 个顶点上，同一个城市中两个机场之间有一条笔直的高速铁路，第 $i$ 个城市中高速铁路的单位里程价格为 $T_i$，任意两个不同城市的机场之间均有航线，所有航线单位里程的价格均为 $t$。   ![](https://cdn.luogu.com.cn/upload/image_hosting/odqxn9s

【题面样例】
 样例 1 输入：1 / 3 10 1 3 / 1 1 1 3 3 1 30 / 2 5 7 4 5 2 1 / 8 6 8 8 11 6 3
 样例 1 输出：47.5

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1027 std：找直角点定第 4 点；4S 点图 Dijkstra（超级源 = A 城 4 机场）。
#include <bits/stdc++.h>
using namespace std;struct Pt{double x,y;};double dis(Pt a,Pt b){return hypot(a.x-b.x,a.y-b.y);}
int main(){int n;if(!(cin>>n))return 0;cout<<fixed<<setprecision(1);
 while(n--){int S,A,B;double t;cin>>S>>t>>A>>B;vector<vector<Pt>>c(S+1,vector<Pt>(4));vector<double>T(S+1);
  for(int i=1;i<=S;i++){Pt p[3];for(int j=0;j<3;j++)cin>>p[j].x>>p[j].y;cin>>T[i];Pt four=p[0];
   for(int k=0;k<3;k++){Pt o=p[k],a=p[(k+1)%3],b=p[(k+2)%3];double dot=(a.x-o.x)*(b.x-o.x)+(a.y-o.y)*(b.y-o.y);
    if(fabs(dot)<1e-9){four={a.x+b.x-o.x,a.y+b.y-o.y};break;}}
   c[i][0]=p[0];c[i][1]=p[1];c[i][2]=p[2];c[i][3]=four;}
  int V=4*S;const double INF=1e100;vector<double>d(V+1,INF);
  priority_queue<pair<double,int>,vector<pair<double,int>>,greater<pair<double,int>>>pq;
  for(int a=0;a<4;a++){int u=4*(A-1)+a+1;d[u]=0;pq.push({0,u});}
  while(!pq.empty()){auto[du,u]=pq.top();pq.pop();if(du>d[u]+1e-10)continue;int ci=(u-1)/4+1;
   for(int v=1;v<=V;v++){if(u==v)continue;int cj=(v-1)/4+1;double rate=(ci==cj?T[ci]:t);
    double nd=du+dis(c[ci][(u-1)%4],c[cj][(v-1)%4])*rate;if(nd<d[v]-1e-10){d[v]=nd;pq.push({nd,v});}}}
  double ans=INF;for(int a=0;a<4;a++)ans=min(ans,d[4*(B-1)+a+1]);cout<<ans<<"\n";}
 return 0;}
