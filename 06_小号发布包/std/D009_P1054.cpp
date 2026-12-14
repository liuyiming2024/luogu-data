/*
============================================================================
 P1054  [NOIP 2005 提高组] 等价表达式
 洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D009 ｜ 主题：数论与高精度 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1054
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
P1054 朴素（**栈式优先级求值 + 精确大整数**，与 std 的递归下降 + 模素数指纹完全不同）：
实现文件：`tools/std/brute/P1054.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：表达式≤50 字符、2≤n≤26；含非法括号选项（题面逐字忽略）。

第 1 级 · 瓶颈在哪
朴素版慢在「P1054 朴素（**栈式优先级求值 + 精确大整数**，与 std 的递归下降 + 模素数指纹完全不同）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1054 等价表达式 · std（递归下降解析 + 多 a 值 mod 2^61-1 指纹）： 题面逐字：括号 > ^ > * > + -；+ - 同优先级且**包含 ^ 在内**同级从左到右； 幂指数只可能是 1..10 的正整数；多余空格任意位置；非法选项忽略。 对每个表达式在 a=1..30」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1054.py

【原题面摘要（逐字截取）】
 明明进了中学之后，学到了代数表达式。有一天，他碰到一个很麻烦的选择题。这个题目的题干中首先给出了一个代数表达式，然后列出了若干选项，每个选项也是一个代数表达式，题目的要求是判断选项中哪些代数表达式是和题干中的表达式等价的。  这个题目手算很麻烦，因为明明对计算机编程很感兴趣，所以他想是不是可以用计算机来解决这个问题。假设你是明明，能完成这个任务吗？  这个选择题中的每个表达式都满足下面的性质：  1. 表达式只可能包含一个变量 $\tt

【本题实测记录】
 题面逐字：^ 与 +- 同级一律左结合；幂指数 1..10；多余空格任意位置；非法表达式忽略。std 用递归下降 + mod 2^61-1 多 a 值指纹，朴素用两个栈 + Python 精确大整数，两条独立路径

【题面样例】
 样例 1 输入：( a + 1) ^2 / 3 / (a-1)^2+4*a / a + 1+ a / a^2 + 2 * a * 1 + 1^2 + 10 -10 +a -a
 样例 1 输出：AC

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1054 等价表达式 · std（递归下降解析 + 多 a 值 mod 2^61-1 指纹）：
// 题面逐字：括号 > ^ > * > + -；+ - 同优先级且**包含 ^ 在内**同级从左到右；
// 幂指数只可能是 1..10 的正整数；多余空格任意位置；非法选项忽略。
// 对每个表达式在 a=1..30 下用快速幂求值，指纹相同即等价。
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const ull MOD = 2305843009213693951ULL;          // 2^61 - 1（梅森素数）
ull mul_mod(ull a, ull b){ return (ull)((__uint128_t)a*b % MOD); }
ull pow_mod(ull b, ull e){
    ull r=1; b%=MOD;
    while(e){ if(e&1) r=mul_mod(r,b); b=mul_mod(b,b); e>>=1; }
    return r;
}
struct Parser {
    string s; size_t p=0; ull aval=0; bool valid=true;
    void ws(){ while(p<s.size() && isspace((unsigned char)s[p])) p++; }
    ull primary(){
        ws();
        if(p>=s.size()){ valid=false; return 0; }
        if(s[p]=='('){
            p++; ull v=expr(); ws();
            if(p>=s.size()||s[p]!=')'){ valid=false; return v; }
            p++; return v;
        }
        if(s[p]=='a'){ p++; return aval; }
        if(isdigit((unsigned char)s[p])){
            ull v=0;
            while(p<s.size() && isdigit((unsigned char)s[p])){
                v=v*10+(ull)(s[p]-'0'); p++;
            }
            return v%MOD;
        }
        valid=false; return 0;
    }
    ull power(){                                  // ^ 左结合
        ull v=primary(); ws();
        while(valid && p<s.size() && s[p]=='^'){
            p++; ull e=primary(); v=pow_mod(v,e);
        }
        return v;
    }
    ull term(){
        ull v=power(); ws();
        while(valid && p<s.size() && s[p]=='*'){
            p++; ull r=power(); v=mul_mod(v,r);
        }
        return v;
    }
    ull expr(){
        ull v=term(); ws();
        while(valid && p<s.size() && (s[p]=='+'||s[p]=='-')){
            char op=s[p++]; ull r=term();
            v = op=='+' ? (v+r)%MOD : (v+MOD-r%MOD)%MOD;
        }
        return v;
    }
    ull run(ull a){
        p=0; valid=true; aval=a;
        ull v=expr(); ws();
        if(p!=s.size()) valid=false;
        return v;
    }
};
vector<ull> fingerprint(const string& s){
    Parser P; P.s=s; vector<ull> r;
    for(ull a=1;a<=30;a++){
        ull v=P.run(a);
        if(!P.valid) return {};
        r.push_back(v);
    }
    return r;
}
int main(){
    string line;
    if(!getline(cin,line)) return 0;
    int n; if(!(cin>>n)) return 0;
    string eol; getline(cin,eol);
    vector<ull> target=fingerprint(line);
    string ans;
    for(int i=0;i<n;i++){
        if(!getline(cin,line)) break;
        vector<ull> f=fingerprint(line);
        if(!f.empty() && !target.empty() && f==target) ans+=char('A'+i);
    }
    cout<<ans<<"\n"; return 0;
}
