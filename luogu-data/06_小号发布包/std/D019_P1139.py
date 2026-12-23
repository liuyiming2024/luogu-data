# ===== PACK 题解（发布包注入，不计入 STD 源码） =====
# ============================================================================
#  P1139  单向双轨道
#  洛谷官方难度：5/7 提高+/省选−（蓝）（取自 contentOnly 原文 difficulty，非本仓库自定）
#  从难到易序：D019 ｜ 主题：模拟与数学 ｜ 证据：contentOnly 正文（队列取回）
#  原文链接：https://www.luogu.com.cn/problem/P1139
#  版权：题面与题解版权归原作者及洛谷所有，此处仅作个人学习/学术留痕，
#        引用请保留原文链接；如权利人有异议可随时移除。
# ============================================================================
#
# 【题解 · 逐层递进】
#
# 第 0 级 · 题面直译的朴素做法（拿部分分 / 做对拍基准）
# P1139 朴素：迭代加深 DFS 枚举操作序列（不用队列），逐深度找首个可行序列即最短且字典序最小。
# 实现文件：`tools/std/brute/P1139.py`。它不做任何优化，只按题面定义枚举或模拟，所以能覆盖小规模全量输入，用来给上面的优化版做独立参照。适用规模：见 gen21.check 逐字校验。
#
# 第 1 级 · 瓶颈在哪
# 朴素版慢在「P1139 朴素：迭代加深 DFS 枚举操作序列（不用队列），逐深度找首个可行序列即最短且字典序最小。」——把同一批状态反复重算 / 把所有方案都枚举了一遍。本仓库用 40 组题面内用例把朴素版与最终版逐字比对，先确认两者在小规模上完全一致，再讨论优化，避免把错误一起优化掉。
#
# 第 2 级 · 优化方向
# 改用「P1139 单向双轨道 · std：BFS（A 降序进站、B/C 为栈、到达序列为 D 从左到右的逆序），按 (L,R) 字典序扩展得最短且字典序最小操作序列。」。这一步只改数据结构与转移方式，不改题面语义；题面范围逐字引用已写进台账，生成器只产合法输入。
#
# 第 3 级 · 最终 STD
# 见下方完整代码。它已通过：题面样例逐字实测、40 组题面内对拍、变异版敏感性检查（故意改坏一处必须被抓到）、题面范围引用逐字核对。本文件顶部的注释就是这道题的题解，可直接贴到洛谷小号。
#
# 【复杂度与验证】
#  对拍：40 组题面内用例 + 题面样例；变异版必须被抓到；范围引用逐字核对。
#  台账：site/data/std_brute_check.json ｜ site/data/std_expect.json
#  朴素参照：tools/std/brute/P1139.py
#
# 【原题面摘要（逐字截取）】
#  如图所示，某火车站有 B、C 两个调度站，左边入口 A 处有$n$ 辆火车等待进站(从左到右以 $a,b,c,d$ 编号)，右边是出口 D，规定在这一段，火车从 A 进入经过 B、C 只能从左向右单向开，并且 B、C 调度站不限定所能停放的车辆数。  ![](https://cdn.luogu.com.cn/upload/image_hosting/m1n53d63.png)  从文件输入 $n$ 及 $n$ 个小写字母的一个排列，该排
#
# 【本题实测记录】
#  STD 与朴素算法为不同实现；对拍规模见 std_brute_check.json 的规模说明，不假装覆盖题面全范围。
#
# 【题面样例】
#  样例 1 输入：3 / cba
#  样例 1 输出：c A B / b A B / a A D / b B D / c B D
#
# ============================================================================
# ---- 以下为经验证的 STD 源码，逐字未改动 ----
# ===== PACK 题解结束 =====
# P1139 单向双轨道 · std：BFS（A 降序进站、B/C 为栈、到达序列为 D 从左到右的逆序），按 (L,R) 字典序扩展得最短且字典序最小操作序列。
import sys
from collections import deque
def main():
    L=sys.stdin.read().split(); n=int(L[0]); target=L[1].strip()
    A="".join(chr(97+i) for i in range(n))[::-1]; need=tuple(reversed(target))
    ops=[("A","B"),("A","C"),("A","D"),("B","D"),("C","D")]
    start=(0,(),(),()); q=deque([(start,[])]); seen={start}
    while q:
        (i,B,C,arr),path=q.popleft()
        if i==n and not B and not C and arr==need:
            sys.stdout.write("\n".join(path)+"\n"); return
        for l,r in ops:
            ni,nB,nC,na=i,B,C,arr
            if l=="A":
                if i>=n: continue
                h=A[i]; ni=i+1
                if r=="B": nB=B+(h,)
                elif r=="C": nC=C+(h,)
                else: na=arr+(h,)
                if len(na)>len(need) or need[:len(na)]!=na: continue
            elif l=="B":
                if not B: continue
                h=B[-1]; nB=B[:-1]; na=arr+(h,)
                if len(na)>len(need) or need[:len(na)]!=na: continue
            else:
                if not C: continue
                h=C[-1]; nC=C[:-1]; na=arr+(h,)
                if len(na)>len(need) or need[:len(na)]!=na: continue
            st=(ni,nB,nC,na)
            if st in seen: continue
            seen.add(st); q.append((st,path+["%s %s %s"%(h,l,r)]))
    print("NO")
main()
