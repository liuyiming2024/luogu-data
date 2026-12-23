/*
 D139_P1163.cpp
 题号：P1163 银行贷款
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1163
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
int main(){double w0,w,m; if(!(cin>>w0>>w>>m)) return 0;
 double lo=0,hi=3.0; // 答案<=300% => 利率<=3.0
 for(int it=0;it<100;it++){ double mid=(lo+hi)/2; double s=0;
   for(int i=0;i<m;i++) s += w/pow(1+mid,i+1);
   if(s>w0) lo=mid; else hi=mid; }
 printf("%.1f\n", lo*100); return 0; }
