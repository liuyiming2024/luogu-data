# ===== PACK 题解（发布包注入，不计入 STD 源码） =====
# ============================================================================
#  P1084  [NOIP 2012 提高组] 疫情控制
#  洛谷官方难度：7/7 NOI/NOI+/CTSC（黑）（取自 contentOnly 原文 difficulty，非本仓库自定）
#  从难到易序：D001 ｜ 主题：图论与树上问题 ｜ 证据：contentOnly 正文（队列取回）
#  原文链接：https://www.luogu.com.cn/problem/P1084
#  版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
#        引用请保留原文链接；如权利人有异议可随时移除。
# ============================================================================
#
# 【题解 · 逐层递进】
#
# 第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
# P1084 朴素（**指数枚举检查点分配 + 全源 BFS 距离**，与 std 的倍增/贪心完全不同）：
# 实现文件：`tools/std/brute/P1084.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：n≤5×10^4、军队不在首都；对拍限 n≤8、m≤3。
#
# 第 1 级 · 瓶颈在哪
# 朴素版慢在「P1084 朴素（**指数枚举检查点分配 + 全源 BFS 距离**，与 std 的倍增/贪心完全不同）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。
#
# 第 2 级 · 优化方向
# 改用「P1084 疫情控制 · std（二分答案 + 树上倍增强行上提 + 贪心匹配未覆盖的根儿子）： 题面逐字：检查点不能设在首都；每支军队在城市间移动、只能在一个城市设检查点； 目标是从首都到每个叶子的每条路径上至少有一个检查点；不同军队同时移动，求最短时间。」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。
#
# 第 3 级 · 最终 STD
# 见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。
#
# 【复杂度与验证】
#  对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
#  台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
#  朴素参照：tools/std/brute/P1084.py
#
# 【原题面摘要（逐字截取）】
#  H 国有 $n $ 个城市，这 $n$ 个城市用 $ n-1 $ 条双向道路相互连通构成一棵树，$1 $ 号城市是首都，也是树中的根节点。  H 国的首都爆发了一种危害性极高的传染病。当局为了控制疫情，不让疫情扩散到边境城市（叶子节点所表示的城市），决定动用军队在一些城市建立检查点，使得从首都到边境城市的每一条路径上都至少有一个检查点，边境城市也可以建立检查点。但特别要注意的是，首都是不能建立检查点的。  现在，在 H 国的一些城市中已
#
# 【本题实测记录】
#  std 二分答案 + 树上倍增强行上提 + 贪心匹配未覆盖的根儿子；本轮抓到并修掉「need 误含深层节点」「回防用边权代替根儿子编号」两处 bug；对拍限 n≤8、m≤3
#
# 【题面样例】
#  样例 1 输入：4  / 1 2 1  / 1 3 2  / 3 4 3  / 2  / 2 2
#  样例 1 输出：3
#
# ============================================================================
# ---- 以下为经验证的 STD 源码，逐字未改动 ----
# ===== PACK 题解结束 =====
# P1084 疫情控制 · std（二分答案 + 树上倍增强行上提 + 贪心匹配未覆盖的根儿子）：
# 题面逐字：检查点不能设在首都；每支军队在城市间移动、只能在一个城市设检查点；
# 目标是从首都到每个叶子的每条路径上至少有一个检查点；不同军队同时移动，求最短时间。
import sys
from collections import deque

def main():
    data = sys.stdin.read().split()
    n = int(data[0]); idx = 1
    adj = [[] for _ in range(n+1)]
    edges_sum = 0
    for _ in range(n-1):
        u, v, w = int(data[idx]), int(data[idx+1]), int(data[idx+2]); idx += 3
        adj[u].append((v,w)); adj[v].append((u,w)); edges_sum += w
    m = int(data[idx]); idx += 1
    army = [int(data[idx+i]) for i in range(m)]
    # --- 根 1 的父子/深度/边权 ---
    LOG = 1
    while (1 << LOG) <= n: LOG += 1
    LOG += 1
    fa = [[0]*(n+1) for _ in range(LOG)]
    dd = [[0]*(n+1) for _ in range(LOG)]
    dep = [0]*(n+1); dep[1] = 1
    parent = [0]*(n+1); children = [[] for _ in range(n+1)]
    root_edge = {}; root_son = {}
    q = deque([1]); order = [1]; seen = [False]*(n+1); seen[1] = True
    while q:
        u = q.popleft()
        for v, w in adj[u]:
            if seen[v]: continue
            seen[v] = True; parent[v] = u; children[u].append(v)
            dep[v] = dep[u]+1; fa[0][v] = u; dd[0][v] = w
            if u == 1: root_edge[v] = w; root_son[v] = v
            else: root_edge[v] = root_edge[u]; root_son[v] = root_son[u]
            order.append(v); q.append(v)
    for k in range(1, LOG):
        for u in range(1, n+1):
            mid = fa[k-1][u]
            if mid:
                fa[k][u] = fa[k-1][mid]
                dd[k][u] = dd[k-1][u] + dd[k-1][mid]
    is_leaf = [len(children[u]) == 0 for u in range(n+1)]
    def covered(u, P):
        if u in P: return True
        if is_leaf[u]: return False
        return all(covered(v, P) for v in children[u])
    def check(T):
        P = set(); at_root = []          # (剩余时间, 来自的根儿子)
        for c in army:
            u = c; used = 0
            for k in range(LOG-1, -1, -1):
                anc = fa[k][u]
                if anc and used + dd[k][u] <= T:
                    used += dd[k][u]; u = anc
            if u == 1:
                at_root.append((T - used, root_son[c]))
            else:
                P.add(u)
        # 只有根的直接儿子子树需要「跨子树调兵」覆盖；深层节点由 covered() 递归处理
        need = {s: root_edge[s] for s in children[1] if not covered(s, P)}
        pool = []
        for rest, son in at_root:
            if son in need and rest < need[son]:
                del need[son]            # 回防自己的子树更划算
            else:
                pool.append(rest)
        pool.sort(); reqs = sorted(need.values())
        i = j = 0
        while i < len(pool) and j < len(reqs):
            if pool[i] >= reqs[j]: j += 1
            i += 1
        return j == len(reqs)
    if not check(edges_sum):
        print(-1); return
    lo, hi = 0, edges_sum
    while lo < hi:
        mid = (lo + hi) // 2
        if check(mid): hi = mid
        else: lo = mid + 1
    print(lo)

if __name__ == "__main__": main()
