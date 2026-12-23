/*
 D142_P1179.cpp
 题号：P1179 [NOIP 2010 普及组] 数字统计
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1179
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
int cnt2(long long x){int c=0; if(x==0)return 0; while(x){if(x%10==2)c++; x/=10;} return c;}
int main(){long long L,R; if(!(cin>>L>>R))return 0; int ans=0; for(long long i=L;i<=R;i++)ans+=cnt2(i); printf("%d\n",ans); return 0;}
