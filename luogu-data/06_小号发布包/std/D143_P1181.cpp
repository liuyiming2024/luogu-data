/*
 D143_P1181.cpp
 题号：P1181 数列分段 Section I
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1181
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
int main(){int N; long long M; if(!(cin>>N>>M))return 0; int seg=1; long long sum=0;
 for(int i=0;i<N;i++){long long x;cin>>x; if(sum+x<=M) sum+=x; else {seg++;sum=x;}}
 printf("%d\n",seg); return 0;}
