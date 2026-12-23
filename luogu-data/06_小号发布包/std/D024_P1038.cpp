/*
============================================================================
 P1038  [NOIP 2003 提高组] 神经网络
 洛谷官方难度：4/7 普及+/提高（绿）（取自 contentOnly 原文 difficulty，非本仓库自定）
 从难到易序：D024 ｜ 主题：搜索与剪枝 ｜ 证据：contentOnly 正文（队列取回）
 原文链接：https://www.luogu.com.cn/problem/P1038
 版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
       引用请保留原文链接；如权利人有异议可随时移除。
============================================================================

【题解 · 逐层递进】

第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
题面直译的朴素实现（见仓库 tools/std/brute/）
实现文件：`tools/std/brute/P1038.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：1≤n≤100，|W|≤10^9；对拍限 n≤8 的 DAG，输入层 U=0。

第 1 级 · 瓶颈在哪
朴素版慢在「题面直译的朴素实现（见仓库 tools/std/brute/）」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。

第 2 级 · 优化方向
改用「P1038 神经网络 · std（Kahn 拓扑序迭代传播）： 输入层保持给定初始 C（不减 U）；非输入层 C = Σ W·C_前驱(仅前驱>0) − U； 只有 C>0 才向下游传送；输出层 = 无出边且 C>0，按编号升序。 include <bits/stdc++.h>」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。

第 3 级 · 最终 STD
见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。

【复杂度与验证】
 对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
 台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
 朴素参照：tools/std/brute/P1038.py

【原题面摘要（逐字截取）】
 在兰兰的模型中，神经网络就是一张有向图，图中的节点称为神经元，而且两个神经元之间至多有一条边相连，下图是一个神经元的例子：  ![](https://cdn.luogu.com.cn/upload/image_hosting/61qm40kj.png)  神经元（编号为 $i$）   图中，$X_1 \sim X_3$ 是信息输入渠道，$Y_1 \sim Y_2$ 是信息输出渠道，$C_i$ 表示神经元目前的状态，$U_i$ 是阈值，可

【本题实测记录】
 输入层保持给定初始状态、非输入层按公式减 U；对拍用例输入层 U=0 以避免题面阈值歧义

【题面样例】
 样例 1 输入：5 6 / 1 0 / 1 0 / 0 1 / 0 1 / 0 1 / 1 3 1 / 1 4 1 / 1 5 1 / 2 3 1 / 2 4 1 / 2 5 1
 样例 1 输出：3 1 / 4 1 / 5 1

============================================================================
*/

/* ---- 以下为经验证的 STD 源码，逐字未改动 ---- */

// P1038 神经网络 · std（Kahn 拓扑序迭代传播）：
// 输入层保持给定初始 C（不减 U）；非输入层 C = Σ W·C_前驱(仅前驱>0) − U；
// 只有 C>0 才向下游传送；输出层 = 无出边且 C>0，按编号升序。
#include <bits/stdc++.h>
using namespace std;
struct E{int v; long long w;};
int main(){
    int n,p; if(!(cin>>n>>p)) return 0;
    vector<long long> C(n+1), U(n+1), acc(n+1,0);
    vector<int> indeg(n+1,0), outdeg(n+1,0), orig_indeg(n+1,0);
    vector<vector<E>> g(n+1);
    for(int i=1;i<=n;i++) cin>>C[i]>>U[i];
    for(int q=0;q<p;q++){
        int i,j; long long w; cin>>i>>j>>w;
        g[i].push_back({j,w}); indeg[j]++; outdeg[i]++;
    }
    orig_indeg = indeg;          // 拓扑会递减 indeg，输入层判定必须用原始入度
    queue<int> q;
    for(int i=1;i<=n;i++) if(indeg[i]==0) q.push(i);
    while(!q.empty()){
        int u=q.front(); q.pop();
        if(orig_indeg[u]>0) C[u]=acc[u]-U[u];
        if(C[u]>0) for(auto&e:g[u]) acc[e.v]+=e.w*C[u];
        for(auto&e:g[u]){ if(--indeg[e.v]==0) q.push(e.v); }
    }
    bool any=false;
    for(int i=1;i<=n;i++) if(outdeg[i]==0 && C[i]>0){ cout<<i<<" "<<C[i]<<"\n"; any=true; }
    if(!any) cout<<"NULL\n";
    return 0;
}
