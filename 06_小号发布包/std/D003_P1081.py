# ===== PACK 题解（发布包注入，不计入 STD 源码） =====
# ============================================================================
#  P1081  [NOIP 2012 提高组] 开车旅行
#  洛谷官方难度：6/7 省选/NOI−（紫）（取自 contentOnly 原文 difficulty，非本仓库自定）
#  从难到易序：D003 ｜ 主题：模拟与数学 ｜ 证据：contentOnly 正文（队列取回）
#  原文链接：https://www.luogu.com.cn/problem/P1081
#  版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
#        引用请保留原文链接；如权利人有异议可随时移除。
# ============================================================================
#
# 【题解 · 逐层递进】
#
# 第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
# P1081 朴素（**逐步模拟**：每步 O(n) 重扫全部东方城市求最近/第二近，不用倍增、不用有序集合）：
# 实现文件：`tools/std/brute/P1081.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：题面未给数值范围；对拍限 n≤11、x≤60、m≤4，海拔互异。
#
# 第 1 级 · 瓶颈在哪
# 朴素版慢在「P1081 朴素（**逐步模拟**：每步 O(n) 重扫全部东方城市求最近/第二近，不用倍增、不用有序集合）：」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。
#
# 第 2 级 · 优化方向
# 改用「P1081 开车旅行 · std（有序集合按海拔找近邻 + 倍增跳「A 一跳 + B 一跳」轮）： 题面逐字：向东（编号更大）；距离 = |海拔差|；距离相同视海拔低者更近； B 选最近、A 选第二近；第一天 A 开，之后轮流；总路程不超过 x。 第一问比值 A/B 最小（B=0 视为无穷，两个无穷」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。
#
# 第 3 级 · 最终 STD
# 见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。
#
# 【复杂度与验证】
#  对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
#  台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
#  朴素参照：tools/std/brute/P1081.py
#
# 【原题面摘要（逐字截取）】
#  小 $\text{A}$ 和小 $\text{B}$ 决定利用假期外出旅行，他们将想去的城市从 $1 $ 到 $n$ 编号，且编号较小的城市在编号较大的城市的西边，已知各个城市的海拔高度互不相同，记城市 $i$ 的海拔高度为 $h_i$，城市 $i$ 和城市 $j$ 之间的距离 $d_{i,j}$ 恰好是这两个城市海拔高度之差的绝对值，即 $d_{i,j}=|h_i-h_j|$。   旅行过程中，小 $\text{A}$ 和小 $\te
#
# 【本题实测记录】
#  std 用有序集合按海拔找近邻 + 倍增跳「A 一跳 + B 一跳」轮；平局取海拔最高、B=0 视为无穷；两个样例逐字一致；对拍限 n≤11、x≤60、m≤4
#
# 【题面样例】
#  样例 1 输入：4  / 2 3 1 4  / 3  / 4  / 1 3  / 2 3  / 3 3  / 4 3
#  样例 1 输出：1  / 1 1  / 2 0  / 0 0  / 0 0
#  样例 2 输入：10  / 4 5 6 1 2 3 7 8 9 10  / 7  / 10  / 1 7  / 2 7  / 3 7  / 4 7  / 5 7  / 6 7  / 7 7  / 8 7  / 9 7  / 10 7
#  样例 2 输出：2  / 3 2  / 2 4  / 2 1  / 2 4  / 5 1  / 5 1  / 2 1  / 2 0  / 0 0  / 0 0
#
# ============================================================================
# ---- 以下为经验证的 STD 源码，逐字未改动 ----
# ===== PACK 题解结束 =====
# P1081 开车旅行 · std（有序集合按海拔找近邻 + 倍增跳「A 一跳 + B 一跳」轮）：
# 题面逐字：向东（编号更大）；距离 = |海拔差|；距离相同视海拔低者更近；
# B 选最近、A 选第二近；第一天 A 开，之后轮流；总路程不超过 x。
# 第一问比值 A/B 最小（B=0 视为无穷，两个无穷相等），平局取海拔最高的城市。
import sys, bisect

def main():
    data = sys.stdin.read().split()
    n = int(data[0]); idx = 1
    h = [0] + [int(data[idx+i]) for i in range(n)]; idx += n
    x0 = int(data[idx]); idx += 1
    m = int(data[idx]); idx += 1
    queries = [(int(data[idx+2*i]), int(data[idx+2*i+1])) for i in range(m)]
    # --- 按海拔有序集合，从右往左插入，取左右各 2 个候选（经典结论：最近/第二近必在其中）---
    vals = []; city_of = {}
    ga = [None]*(n+1); gb = [None]*(n+1)      # A 的目的地 / B 的目的地
    for i in range(n, 0, -1):
        hv = h[i]
        pos = bisect.bisect_left(vals, hv)
        cands = vals[max(0,pos-2):pos+2]
        lst = sorted(cands, key=lambda hh: (abs(hh-hv), hh))
        if len(lst) >= 1: gb[i] = city_of[lst[0]]
        if len(lst) >= 2: ga[i] = city_of[lst[1]]
        vals.insert(pos, hv); city_of[hv] = i
    def dist(i,j): return abs(h[i]-h[j])
    # --- 一轮 = A 从 i 跳到 ga[i]，B 再从 ga[i] 跳到 gb[ga[i]] ---
    LOG = 20
    up = [[None]*(n+1) for _ in range(LOG)]
    da = [[0]*(n+1) for _ in range(LOG)]
    db = [[0]*(n+1) for _ in range(LOG)]
    for i in range(1, n+1):
        j = ga[i]
        if j is None or gb[j] is None: continue
        k = gb[j]
        up[0][i] = k; da[0][i] = dist(i,j); db[0][i] = dist(j,k)
    for k in range(1, LOG):
        for i in range(1, n+1):
            mid = up[k-1][i]
            if mid is not None and up[k-1][mid] is not None:
                up[k][i] = up[k-1][mid]
                da[k][i] = da[k-1][i] + da[k-1][mid]
                db[k][i] = db[k-1][i] + db[k-1][mid]
    def travel(s, x):
        cur = s; tot = aa = bb = 0
        for k in range(LOG-1, -1, -1):
            if up[k][cur] is not None:
                need = da[k][cur] + db[k][cur]
                if tot + need <= x:
                    aa += da[k][cur]; bb += db[k][cur]; tot += need; cur = up[k][cur]
        # 剩余距离只够 A 单独再走一跳（B 已无法完成整轮）
        j = ga[cur]
        if j is not None:
            dd = dist(cur, j)
            if tot + dd <= x: aa += dd
        return aa, bb
    # --- 第一问 ---
    best_s, best_a, best_b = None, 0, 0
    for s in range(1, n+1):
        a, b = travel(s, x0)
        if best_s is None:
            best_s, best_a, best_b = s, a, b; continue
        inf1, inf2 = (best_b == 0), (b == 0)
        if inf1 != inf2:
            take = inf1        # 非无穷更优：当前 best 是无穷 → 换
        elif inf1 and inf2:
            take = h[s] > h[best_s]
        else:
            lhs, rhs = a*best_b, best_a*b
            take = lhs < rhs or (lhs == rhs and h[s] > h[best_s])
        if take: best_s, best_a, best_b = s, a, b
    out = [str(best_s)]
    for s, x in queries:
        a, b = travel(s, x)
        out.append("%d %d" % (a, b))
    print("\n".join(out))

if __name__ == "__main__": main()
