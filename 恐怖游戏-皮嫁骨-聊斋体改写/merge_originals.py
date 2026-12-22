#!/usr/bin/env python3
"""把 .tool_output 里自动落盘的章节全文，按页号 n 有序并入 全书原文_整章逐字.txt。
只保留小说正文（白话叙述/对白/天幕文字/打字机文言全部照录），去掉网页导航与版权。"""
import glob, re, os

OUT='全书原文_整章逐字.txt'
HEADER=('# 原书正文整章逐字库（按 /982939/{n}/2.html 读取，去网页导航/版权，保留全部小说正文：白话叙述、对白、天幕文字、打字机文言，一律照录不筛选）\n'
        '# 与「全书逐章全文_分页补读.txt」的区别：那个文件是成文文言选段，本文件才是原文全文。\n'
        '# 维护方式：每轮 web_fetch 读 /n/2.html 后运行本脚本自动并入，按 n 严格递增、去重、不重不漏。\n')

def blocks_from(path):
    s=open(path,encoding='utf-8',errors='ignore').read()
    return re.findall(r'===== n=(\d+)/2 \| (.*?) =====\n(.*?)(?=\n===== n=|\Z)', s, re.S)

def block_from_tool(path):
    s=open(path,encoding='utf-8',errors='ignore').read()
    m=re.search(r'(\d+)第2页_第(\d+)章', s[:600])
    if not m: return None
    n=int(m.group(1)); ch=int(m.group(2))
    # 章标题
    t=re.search(r'恐怖游戏：开局皮嫁骨吓哭全球！第\d+章\s+([^\n]+)', s[:1200])
    title=t.group(1).strip() if t else ''
    title=re.sub(r'阅读[_\\].*$','',title).strip()
    # 正文起点：跳过「相关:」行
    i=s.find('相关:')
    if i<0: i=s.find('更新时间：')
    nl=s.find('\n',i)
    body=s[nl+1:]
    # 正文终点
    j=body.find('\n目录\n')
    if j>=0: body=body[:j]
    body=body.strip()
    # 去掉首尾残留的导航行
    lines=[l for l in body.splitlines() if l.strip()]
    while lines and (lines[0].startswith('欢迎访问') or lines[0].startswith('登录') or lines[0].startswith('话本小说网 >')):
        lines.pop(0)
    return n, f'第{ch}章 {title}', '\n'.join(lines)

# 已有块
blocks={}
if os.path.exists(OUT):
    for n,title,body in blocks_from(OUT):
        blocks[int(n)]=(title,body.strip())
# 工具落盘块
for f in glob.glob('.tool_output/*.txt'):
    r=block_from_tool(f)
    if r:
        n,title,body=r
        blocks[n]=(title,body)

with open(OUT,'w',encoding='utf-8') as fo:
    fo.write(HEADER+'\n')
    for n in sorted(blocks):
        title,body=blocks[n]
        fo.write(f'===== n={n}/2 | {title} =====\n\n{body}\n\n')
print('merged chapters:',len(blocks),'order:',sorted(blocks))
