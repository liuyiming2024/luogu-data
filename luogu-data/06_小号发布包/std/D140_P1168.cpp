/*
 D140_P1168.cpp
 题号：P1168 中位数
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1168
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
int main(){int N; if(!(cin>>N))return 0; vector<int>a(N); for(int i=0;i<N;i++)cin>>a[i];
 // 对每个奇数前缀 1..2i-1 求中位数：用两个堆
 priority_queue<int> low; priority_queue<int,vector<int>,greater<int>> high;
 for(int i=0;i<N;i++){
   if(low.empty()||a[i]<=low.top()) low.push(a[i]); else high.push(a[i]);
   // 平衡：low 比 high 多至多1
   while(low.size()>high.size()+1){high.push(low.top());low.pop();}
   while(high.size()>low.size()){low.push(high.top());high.pop();}
   if((i+1)%2==1) printf("%d\n", low.top());
 }
 return 0;}
