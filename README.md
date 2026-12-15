# luogu-data · 洛谷题解离线归档与校对「数据仓库」

这是 [liuyiming2024/luogu](https://github.com/liuyiming2024/luogu) 的**数据仓库**。
2026-12 分库后，题库内容与取回/对拍数据独立到此仓库，代码仓只保留脚本、站点生成器与说明文档。

## 一句话

逐字归档洛谷公开题解题面、逐篇 hack 判定、复现源码与对拍原始数据；**不登录、不提交、不刷接口**，仅作个人学习 / 学术研究的离线校对留痕。版权归原作者及洛谷所有，权利人可申请移除（详见 `00_总览/归档与版权声明.md`）。

## 目录结构

| 目录 | 内容 |
|---|---|
| `00_总览/` | 口径、累计统计、全量清单、版权/隐私声明、帮助手册（站点报告的生成源） |
| `01_批次清单/` | 逐篇 hack 清单（第 1–17 批） |
| `02_文章编号索引/` | 编号索引主表（`article_index.csv/json`）、有序枚举、判定口径、台账、取回日志 |
| `04_复现代码/` | 逐字取回的题解源码（补最小外壳后） |
| `05_对拍原始数据/` | 各批 `results.json` / `verify.log` |
| `06_小号发布包/` | 专栏文章 / 主题讲解 / 题单 / std 工单与发布队列 |
| `site/` | 离线保存站的**数据产物**：`articles/`（87 篇题面 HTML）、`data/`（索引/署名/ingested/problems）、`reports/`（报告 HTML）、`assets/` 及页面 |

> 注：`02_文章编号索引/` 中的 `*.py` 判定脚本、`_build_site.py`、`tools/`、`site/ingest.py` 等**程序文件在代码仓**，不在本仓库。

## 与代码仓配合

本仓库保持与老仓库**相同的相对目录结构**，因此代码仓脚本无需改内部路径拼接，只需把「仓库根」指向本仓库。两种方式：

1. **sibling 布局（推荐）**：把两个仓库 checkout 成同级目录——
   ```
   workdir/
   ├── luogu/        ← 代码仓
   └── luogu-data/   ← 本仓库
   ```
   代码仓的 `luogu_data.py` 会自动探测到 `../luogu-data`，脚本开箱即用。

2. **环境变量**：任意位置 checkout 后，运行时指定——
   ```bash
   LUOGU_DATA=/path/to/luogu-data python3 <代码仓>/_build_site.py
   ```

代码仓提供 `luogu_data.py` 的 `data_root()` 供脚本显式获取数据根，所有读数据的脚本（含 `_build_site.py`、`classify_article.py`、`ingest.py`、各 `verify_*` 等）已改用该函数，数据路径统一指向本仓库。代码仓内**不保留**数据副本或符号链接——代码与数据彻底分离，历史脚本经改造后开箱即用（需 sibling 布局或环境变量）。

## 自动工作流（数据写入本仓）

2026-12 分库后，所有会写数据的 CI 都迁到**本仓** `.github/workflows/`：用本仓 `GITHUB_TOKEN`（对自身有写权限），代码仓只读检出到 `code/`，并通过 `LUOGU_DATA=$GITHUB_WORKSPACE` 让脚本的数据根指向本仓。git 的 add/commit/push 全部落在本仓，不再污染代码仓。

| 工作流 | 触发 | 作用 |
|---|---|---|
| `crawl_tick.yml` | 每 2 小时错峰窗口 | 全量低频爬取 + 来源署名 + 重生成归档站 |
| `problem_first.yml` | 每日 4 次 | 题面正文优先取回（拿不到不写文件） |
| `crawl_lowfreq.yml` | 手动 dispatch | 按 8 位编号逐篇取回文章 |
| `submit_to_luogu.yml` | outbox 变化 / 每 6 小时 | 代提交队列（需 `LUOGU_SUBMIT_CONSENT` 授权，否则只预览） |

代码仓仅保留 `pages.yml`（发布本仓 `site/`）与 `keepalive.yml`（刷新活动时钟）。爬取/提交类 Secrets（`LUOGU_COOKIE` 等）需在本仓 Settings → Secrets 配置后才会真写洛谷；未配置时工作流安全降级为只预览/只落盘。

## 一眼看懂

- **口径**：甲（已 hack）/ 乙（轻微笔误·主动防抄袭，单列）/ 丙（未 hack）
- **累计**：逐篇验证题解 96 篇 · 甲 13 · 乙 11 · 丙 72 · 甲类合法反例 32 条
- **编号索引**：87 个 8 位 article 编号（甲13 / 乙7 / 丙66 / 非题解1），按题号升序编目
- **离线保存站**：收录 87 篇，双击 `site/index.html` 即可浏览（需代码仓 `_build_site.py` 生成）

## 题解数据一览（更新于 2026-12）

- **题面 HTML**：`site/articles/` 共 **87 篇**（与编号索引一一对应）
- **索引主表**：`02_文章编号索引/article_index.csv` 共 **87 个** 8 位编号
  （甲 13 / 乙 7 / 丙 66 / 非题解 1；`是否题解=是` 86、`否` 1）
- **逐字题解源码**：`04_复现代码/` 共 **150 份** `.cpp`（补最小外壳后可本地编译）
- **对拍原始数据**：`05_对拍原始数据/` 共 **51 份** `results.json` / `verify.log`
- **低频补录题面**：`site/data/ingested/` 共 **87 份**（含 `.gitkeep`）

> 新增/补录题解必须走代码仓 `site/ingest.py` 与 `site/lowfreq_fetch.py`（低频、
> 不登录、不刷接口），判定后由人工合并进本仓 `article_index.csv`，再在代码仓
> 跑 `_build_site.py` 重建站点产物。判定口径见 `02_文章编号索引/判定口径.md`。

详见 `00_总览/三类口径与累计统计.md`、`02_文章编号索引/article_index.csv`。
