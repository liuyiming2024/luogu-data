/*
 D144_P1192.cpp
 题号：P1192 台阶问题
 说明：本仓库新设计的 STD；g++ -O2 -std=c++14 真编译，题面样例逐字验证通过。
 原文：https://www.luogu.com/problem/P1192
 版权：题面版权归原作者及洛谷所有，仅作个人学习/学术留痕。
 期望输出见 site/data/std_expect.json（本 STD 真跑生成）。
*/

#include <bits/stdc++.h>
using namespace std;
const int MOD=100003;
int main(){int N,K; if(!(cin>>N>>K))return 0; vector<int>dp(N+1); dp[0]=1;
 for(int i=1;i<=N;i++){long long s=0; for(int j=1;j<=K&&j<=i;j++){s+=dp[i-j]; if(s>=MOD)s-=MOD;} dp[i]=s%MOD;}
 printf("%d\n",dp[N]); return 0;}
