/*
 D141_P1177.cpp
 题号：P1177 【模板】排序
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1177
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
int main(){int N; if(!(cin>>N))return 0; vector<long long>a(N); for(int i=0;i<N;i++)cin>>a[i];
 sort(a.begin(),a.end()); for(int i=0;i<N;i++){ if(i)putchar(' '); printf("%lld",a[i]); }
 return 0;}
