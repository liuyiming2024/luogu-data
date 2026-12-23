/* duipai.js —— 浏览器内「用 STD 对拍」引擎
 *
 * 用户在本页写解（C++ / JavaScript），浏览器里真跑，与内置 STD 期望输出
 * 逐用例对照。C++ 由本地打包的 JSCPP（assets/JSCPP.es5.min.js）解释执行，
 * JavaScript 用受限 new Function 执行。期望输出来自 std_expect.json（语言无关）。
 *
 * 约束：零外网、纯静态、离线可用；每题有超时兜底，异常只影响当前用例。
 * Python / 完整 C++ STL：本页不支持真跑，请用 problems.html 的「粘贴输出对照」。
 */
(function () {
  "use strict";
  var DATA = window.LL_DUIPAI || { 题目: [] };
  var $ = function (s, r) { return (r || document).querySelector(s); };
  function esc(s) {
    return String(s == null ? "" : s).replace(/[&<>"']/g, function (c) {
      return { "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c];
    });
  }

  var state = { prob: null, running: false };

  function init() {
    var sel = $("#dp-problem");
    if (!sel) return;
    var opts = ['<option value="">— 选择题号 —</option>'];
    DATA.题目.forEach(function (p) {
      opts.push('<option value="' + esc(p.pid) + '">' + esc(p.pid) + " " + esc(p.title) +
        "（" + p.cases.length + " 组）" + "</option>");
    });
    sel.innerHTML = opts.join("");
    sel.onchange = function () { select(sel.value); };
    $("#dp-lang").onchange = function () { setTemplate(this.value); };
    $("#dp-run").onclick = run;
    $("#dp-stop").onclick = function () { state.running = false; };
    setTemplate($("#dp-lang").value);
    // URL ?pid=P1001 直达
    var m = location.search.match(/pid=(P\d+)/);
    if (m && DATA.题目.some(function (p) { return p.pid === m[1]; })) {
      sel.value = m[1]; select(m[1]);
    }
  }

  function select(pid) {
    var p = null;
    for (var i = 0; i < DATA.题目.length; i++) if (DATA.题目[i].pid === pid) { p = DATA.题目[i]; break; }
    state.prob = p;
    var info = $("#dp-info"), res = $("#dp-result");
    res.innerHTML = "";
    if (!p) { info.innerHTML = '<p class="ll-empty">选题后显示题面范围与用例数</p>'; return; }
    info.innerHTML = "<b>" + esc(p.pid) + " " + esc(p.title) + "</b>" +
      '<div class="ll-note">题面范围：' + esc(p.scope || "—") + "</div>" +
      '<div class="ll-note">对拍用例：<b>' + p.cases.length +
      "</b> 组（来自本地 STD 逐条跑出的期望输出，逐字比对，忽略行尾空白与末换行）</div>";
  }

  function template(lang) {
    if (lang === "C++") return '#include <iostream>\nusing namespace std;\nint main(){\n    long long a,b;\n    cin>>a>>b;\n    cout<<a+b<<"\\n";\n    return 0;\n}\n';
    if (lang === "JavaScript") return '// 从 stdin 读全部输入，return 你的答案（字符串）\nfunction solve(input){\n  var a=input.trim().split(/\\s+/).map(Number);\n  return String(a[0]+a[1]);\n}\n';
    return "";
  }
  function setTemplate(lang) {
    var ta = $("#dp-code");
    if (!ta) return;
    if (!ta.value.trim() || ta.dataset.templated === "1") {
      ta.value = template(lang); ta.dataset.templated = "1";
    }
    var hint = $("#dp-lang-hint");
    if (hint) hint.innerHTML = lang === "C++"
      ? "C++ 子集由本地 JSCPP 真跑：支持 iostream / cstdio / cmath / cctype / 数组 / 循环 / 函数递归；<b>不支持 string / vector / STL</b>。复杂题解请用 problems.html 的粘贴对照。"
      : lang === "JavaScript"
      ? "JavaScript 在本页沙箱内真跑，适合验证思路与算法。"
      : "Python 需 WASM 运行时（体积大），本页未内置。请用 problems.html 的「粘贴输出对照」，或与本页 C++/JS STD 结果交叉验证。";
    var runBtn = $("#dp-run");
    if (runBtn) { runBtn.disabled = (lang === "Python"); }
  }

  // 规范化输出：去行尾空白、去末尾换行，逐行 rstrip
  function norm(s) {
    return String(s == null ? "" : s).replace(/\r/g, "").split("\n")
      .map(function (l) { return l.replace(/[ \t]+$/, ""); })
      .join("\n").replace(/\n+$/, "").trim();
  }

  // 用 JSCPP 真跑 C++，返回 {out, err}
  function runCpp(code, input, timeout) {
    if (!window.JSCPP || !window.JSCPP.run) return { err: "C++ 引擎未加载（assets/JSCPP.es5.min.js）" };
    var out = "";
    try {
      window.JSCPP.run(code, input + "\n", {
        stdio: {
          write: function (s) { out += s; },
          drain: function () { return input + "\n"; }
        },
        maxTimeout: timeout || 3000
      });
      return { out: out };
    } catch (e) { return { err: (e && e.message ? e.message : String(e)).slice(0, 300) }; }
  }

  // 用受限 new Function 真跑 JavaScript solve(input)
  function runJs(code, input, timeout) {
    try {
      var solve = new Function("input", '"use strict";\n' + code + "\n; return solve(input);");
      var r = solve(input);
      return { out: String(r == null ? "" : r) };
    } catch (e) { return { err: (e && e.message ? e.message : String(e)).slice(0, 300) }; }
  }

  function run() {
    if (state.running) return;
    var p = state.prob;
    if (!p) { alert("请先选择题号"); return; }
    var lang = $("#dp-lang").value;
    var code = $("#dp-code").value;
    if (!code.trim()) { alert("请写解"); return; }
    var timeout = parseInt($("#dp-timeout").value, 10) || 3000;
    var limit = parseInt($("#dp-limit").value, 10) || 20;
    limit = Math.min(limit, p.cases.length);
    var cases = p.cases.slice(0, limit);

    state.running = true;
    $("#dp-run").disabled = true; $("#dp-stop").disabled = false;
    var res = $("#dp-result");
    res.innerHTML = '<div class="ll-note">正在对拍 ' + cases.length + " 组…</div>";
    var rows = [], pass = 0, fail = 0, i = 0;
    var started = Date.now();

    function step() {
      if (!state.running || i >= cases.length) { return finish(); }
      var c = cases[i];
      var r = lang === "C++" ? runCpp(code, c.in, timeout)
            : lang === "JavaScript" ? runJs(code, c.in, timeout)
            : { err: "不支持的语言" };
      var got = r.err != null ? null : norm(r.out);
      var exp = norm(c.out);
      var ok = (got !== null && got === exp);
      if (ok) pass++; else fail++;
      rows.push({ i: i + 1, input: c.in, exp: exp, got: got, err: r.err, ok: ok });
      i++;
      // 每跑一组让出主线程，避免长任务卡死 UI、保持可停止
      setTimeout(step, 0);
    }
    function finish() {
      state.running = false;
      $("#dp-run").disabled = ($("#dp-lang").value === "Python"); $("#dp-stop").disabled = true;
      var ms = Date.now() - started;
      var html = '<h2 style="margin-top:16px">对拍结果 · ' + esc(p.pid) +
        " · " + esc(lang) + "</h2>" +
        '<div class="ll-note ' + (fail === 0 ? "ok" : "no") + '"><b>' +
        (fail === 0 ? "全部一致 ✓" : "发现 " + fail + " 组不一致 ✗") + "</b>　通过 " +
        pass + " / " + (pass + fail) + "　耗时 " + ms + " ms</div>";
      if (fail || rows.length <= 20) {
        html += '<table class="ll-tb"><thead><tr><th>#</th><th>输入</th><th>期望（STD）</th><th>你的输出</th><th>结果</th></tr></thead><tbody>';
        rows.forEach(function (r) {
          html += "<tr><td>" + r.i + "</td><td><code>" + esc(r.input.replace(/\n/g, "⏎")) + "</code></td>" +
            "<td><code>" + esc(r.exp.replace(/\n/g, "⏎")) + "</code></td>" +
            "<td><code>" + esc(r.err != null ? ("ERR: " + r.err) : r.got.replace(/\n/g, "⏎")) + "</code></td>" +
            '<td><span class="ll-state ' + (r.ok ? "ok" : "no") + '">' + (r.ok ? "✓" : "✗") + "</span></td></tr>";
        });
        html += "</tbody></table>";
      }
      if (fail === 0) html += '<div class="ll-note">全部用例逐字一致。可到 <a href="submit.html">std 工单</a> 投稿，或到 <a href="problems.html">problems</a> 粘贴输出对照更多用例。</div>';
      res.innerHTML = html;
    }
    step();
  }

  document.addEventListener("DOMContentLoaded", init);
})();
