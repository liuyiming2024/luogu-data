/*
 D145_P1208.cpp
 题号：P1208 [USACO1.3] 混合牛奶 Mixing Milk
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1208
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
struct F{int p,a;};
int main(){int n,m; if(!(cin>>n>>m))return 0; vector<F> f(m); for(int i=0;i<m;i++)cin>>f[i].p>>f[i].a;
 sort(f.begin(),f.end(),[](const F&x,const F&y){return x.p<y.p;});
 long long cost=0; int need=n;
 for(int i=0;i<m&&need>0;i++){int take=min(need,f[i].a); cost+=1LL*take*f[i].p; need-=take;}
 printf("%lld\n",cost); return 0;}
