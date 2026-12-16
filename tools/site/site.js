// Hover layer for the landing page: a crosshair and readout on the history chart, and a
// readout per square of the code map. Every value here is also in the page's table or on
// the functions page. Text goes in with textContent only.
(function () {
  var data = JSON.parse(document.getElementById("site-data").textContent);

  function tip(wrap, lines) {
    var t = wrap.querySelector(".tooltip");
    t.replaceChildren();
    lines.forEach(function (l, i) {
      var el = document.createElement(i === 0 ? "strong" : "div");
      if (l.key) {
        var k = document.createElement("i");
        k.className = "key";
        el.appendChild(k);
      }
      el.appendChild(document.createTextNode(l.text));
      if (l.note) {
        var s = document.createElement("span");
        s.textContent = " " + l.note;
        el.appendChild(s);
      }
      t.appendChild(el);
    });
    t.hidden = false;
    return t;
  }

  function place(wrap, t, x, y) {
    var w = wrap.clientWidth;
    var left = x + 14;
    if (left + t.offsetWidth > w) left = x - t.offsetWidth - 14;
    t.style.left = Math.max(0, left) + "px";
    t.style.top = Math.max(0, y - t.offsetHeight - 10) + "px";
  }

  // history chart
  var chart = document.querySelector("svg.chart");
  if (chart && data.history.length) {
    var wrap = chart.parentNode;
    var hit = chart.querySelector(".hit");
    var cross = chart.querySelector(".crosshair");
    var pts = chart.querySelector(".line").getAttribute("points").trim().split(" ").map(function (p) {
      var xy = p.split(",");
      return [parseFloat(xy[0]), parseFloat(xy[1])];
    });
    function onMove(ev) {
      var box = chart.getBoundingClientRect();
      var vb = chart.viewBox.baseVal;
      var sx = box.width / vb.width;
      var x = (ev.clientX - box.left) / sx;
      var best = 0;
      pts.forEach(function (p, i) { if (Math.abs(p[0] - x) < Math.abs(pts[best][0] - x)) best = i; });
      var h = data.history[best];
      cross.setAttribute("x1", pts[best][0]);
      cross.setAttribute("x2", pts[best][0]);
      cross.setAttribute("visibility", "visible");
      var t = tip(wrap, [
        { text: h.percent, key: true },
        { text: h.bytes + " bytes of code" },
        { text: h.functions + " functions" },
        { text: h.date, note: "UTC" }
      ]);
      place(wrap, t, pts[best][0] * sx, pts[best][1] * sx);
    }
    function onLeave() {
      cross.setAttribute("visibility", "hidden");
      wrap.querySelector(".tooltip").hidden = true;
    }
    hit.addEventListener("pointermove", onMove);
    hit.addEventListener("pointerleave", onLeave);
  }

  // Treemap of the code (data/treemap.json): leaves are source files and functions in none yet, nested by
  // their group's folders. Each level is laid out as a squarified treemap. The leaves are drawn once onto a
  // canvas (again only on resize or a filter change); the hover outline goes on an overlay canvas; the leaf
  // under the pointer is found through a grid of cells, and the tooltip updates at most once per frame.
  var canvas = document.querySelector("canvas.treemap");
  if (canvas) {
    var over = document.querySelector("canvas.treemap-over");
    var twrap = canvas.parentNode;
    var ttip = twrap.querySelector(".tooltip");
    var input = document.getElementById("tm-q");
    var T = null;                 // {groups, leaves}
    var rect = null;              // Float64Array, 4 per leaf
    var frames = [];              // group outlines: [x, y, w, h]
    var grid = null, GX = 0, GY = 0, CELL = 16;
    var dim = null;               // Uint8Array, 1 where the filter hides the leaf
    var W = 0, H = 0, hover = -1, px = 0, py = 0, pending = false;

    function squarify(items, x, y, w, h, place) {
      // items: [size, payload], largest first. Rows go along the shorter side while they improve its worst ratio.
      var total = 0, k;
      for (k = 0; k < items.length; k++) total += items[k][0];
      if (total <= 0) return;
      var scale = (w * h) / total, i = 0;
      while (i < items.length) {
        var side = Math.min(w, h), sum = 0, mx = 0, mn = Infinity, j = i, best = Infinity;
        while (j < items.length) {
          var a = items[j][0] * scale, s2 = sum + a, mx2 = Math.max(mx, a), mn2 = Math.min(mn, a);
          var r = Math.max(side * side * mx2 / (s2 * s2), (s2 * s2) / (side * side * mn2));
          if (j > i && r > best) break;
          best = r; sum = s2; mx = mx2; mn = mn2; j++;
        }
        var thick = sum / side, pos = 0;
        for (k = i; k < j; k++) {
          var len = items[k][0] * scale / thick;
          if (w >= h) place(items[k][1], x, y + pos, thick, len);
          else place(items[k][1], x + pos, y, len, thick);
          pos += len;
        }
        if (w >= h) { x += thick; w -= thick; } else { y += thick; h -= thick; }
        i = j;
      }
    }

    // the group tree: each node holds its child folders and its leaves
    var root = null;
    function tree() {
      root = { kids: {}, leaves: [], size: 0 };
      T.groups.forEach(function (g, gi) {
        var n = root;
        g.split("/").forEach(function (part) {
          if (!n.kids[part]) n.kids[part] = { kids: {}, leaves: [], size: 0 };
          n = n.kids[part];
        });
        T.groups[gi] = { path: g, node: n };
      });
      T.leaves.forEach(function (l, i) { T.groups[l[0]].node.leaves.push(i); });
      (function size(n) {
        var s = 0;
        Object.keys(n.kids).forEach(function (k) { s += size(n.kids[k]); });
        n.leaves.forEach(function (i) { s += T.leaves[i][2]; });
        n.size = s;
        return s;
      })(root);
    }

    function layout() {
      rect = new Float64Array(T.leaves.length * 4);
      frames = [];
      (function lay(n, x, y, w, h, depth) {
        if (depth > 0) frames.push([x, y, w, h]);
        var items = [];
        Object.keys(n.kids).forEach(function (k) { items.push([n.kids[k].size, { node: n.kids[k] }]); });
        n.leaves.forEach(function (i) { items.push([T.leaves[i][2], { leaf: i }]); });
        items.sort(function (a, b) { return b[0] - a[0]; });
        squarify(items, x, y, w, h, function (p, x2, y2, w2, h2) {
          if (p.node) lay(p.node, x2, y2, w2, h2, depth + 1);
          else { var o = p.leaf * 4; rect[o] = x2; rect[o + 1] = y2; rect[o + 2] = w2; rect[o + 3] = h2; }
        });
      })(root, 0, 0, W, H, 0);
      // hit index: the leaves overlapping each CELL x CELL square
      GX = Math.ceil(W / CELL); GY = Math.ceil(H / CELL);
      grid = new Array(GX * GY);
      for (var i = 0; i < T.leaves.length; i++) {
        var o = i * 4, x0 = Math.max(0, Math.floor(rect[o] / CELL)), y0 = Math.max(0, Math.floor(rect[o + 1] / CELL));
        var x1 = Math.min(GX - 1, Math.floor((rect[o] + rect[o + 2]) / CELL)), y1 = Math.min(GY - 1, Math.floor((rect[o + 1] + rect[o + 3]) / CELL));
        for (var gy = y0; gy <= y1; gy++) for (var gx = x0; gx <= x1; gx++) {
          var c = gy * GX + gx;
          (grid[c] || (grid[c] = [])).push(i);
        }
      }
    }

    function find(x, y) {
      if (!grid || x < 0 || y < 0 || x >= W || y >= H) return -1;
      var list = grid[Math.floor(y / CELL) * GX + Math.floor(x / CELL)] || [];
      for (var k = 0; k < list.length; k++) {
        var i = list[k], o = i * 4;
        if (!(dim && dim[i]) && x >= rect[o] && x < rect[o] + rect[o + 2] && y >= rect[o + 1] && y < rect[o + 1] + rect[o + 3]) return i;
      }
      return -1;
    }

    // decomp.dev's colours: green when matched; otherwise grey mixed toward blue by the share matched
    function mix(a, b, t) { return "rgb(" + Math.round(a[0] + (b[0] - a[0]) * t) + "," + Math.round(a[1] + (b[1] - a[1]) * t) + "," + Math.round(a[2] + (b[2] - a[2]) * t) + ")"; }
    var GREY_IN = [54, 54, 54], BLUE_IN = [0, 119, 179], GREY_OUT = [38, 38, 38], BLUE_OUT = [0, 51, 77];
    function fills(l) {
      if (l[3] >= l[2]) return ["rgb(0,199,0)", "rgb(0,87,0)"];
      var t = l[3] / l[2];
      return [mix(GREY_IN, BLUE_IN, t), mix(GREY_OUT, BLUE_OUT, t)];
    }

    function size(canvasEl, dpr) {
      canvasEl.width = Math.round(W * dpr); canvasEl.height = Math.round(H * dpr);
      canvasEl.style.width = W + "px"; canvasEl.style.height = H + "px";
      var ctx = canvasEl.getContext("2d");
      ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
      return ctx;
    }

    function draw() {
      var dpr = window.devicePixelRatio || 1, ctx = size(canvas, dpr);
      size(over, dpr);
      ctx.fillStyle = "#181c25";
      ctx.fillRect(0, 0, W, H);
      ctx.lineWidth = 1;
      ctx.strokeStyle = "#000";
      for (var i = 0; i < T.leaves.length; i++) {
        var o = i * 4, x = rect[o], y = rect[o + 1], w = rect[o + 2], h = rect[o + 3];
        if (w <= 0 || h <= 0) continue;
        var f = fills(T.leaves[i]), cx = x + 0.4 * w, cy = y + 0.4 * h;
        var g = ctx.createRadialGradient(cx, cy, 0.1 * (w + h), cx, cy, 0.5 * (w + h));
        g.addColorStop(0, f[0]);
        g.addColorStop(1, f[1]);
        var alpha = dim && dim[i] ? 0.1 : 1;
        ctx.beginPath();
        ctx.rect(x, y, w, h);
        // a 1 px border on every leaf, as decomp.dev draws it; faded on leaves only a few pixels across, which
        // would otherwise be all border and read as black
        ctx.globalAlpha = alpha * Math.min(1, Math.max(0.2, (Math.min(w, h) - 1) / 5));
        ctx.stroke();
        ctx.globalAlpha = alpha;
        ctx.fillStyle = g;
        ctx.fill();
      }
      ctx.globalAlpha = 1;
      ctx.lineWidth = 1.5;
      ctx.strokeStyle = "rgba(0,0,0,0.85)";
      frames.forEach(function (r) { ctx.strokeRect(r[0], r[1], r[2], r[3]); });
      hover = -1;
      overlay();
    }

    function overlay() {
      var ctx = over.getContext("2d");
      ctx.clearRect(0, 0, W, H);
      if (hover < 0) return;
      var o = hover * 4;
      ctx.lineWidth = 2;
      ctx.strokeStyle = "#fff";
      ctx.strokeRect(rect[o], rect[o + 1], rect[o + 2], rect[o + 3]);
    }

    function name(i) {
      var l = T.leaves[i];
      return T.groups[l[0]].path + "/" + (l[1] !== null ? l[1] : "FUN_" + l[4].toString(16).padStart(8, "0"));
    }
    function kb(n) { var u = ["B", "kB", "MB"], k = 0; while (n >= 1000 && k < 2) { n /= 1000; k++; } return n.toFixed(2) + " " + u[k]; }
    function percent(l) {
      var p = 100 * l[3] / l[2];
      if (p !== 0 && p !== 100) p = Math.min(Math.max(p, 0.01), 99.99);
      return p.toFixed(2) + "%";
    }

    function frame() {
      pending = false;
      var i = find(px, py);
      if (i !== hover) { hover = i; overlay(); canvas.style.cursor = i >= 0 ? "pointer" : "default"; }
      if (i < 0) { ttip.hidden = true; return; }
      var l = T.leaves[i], o = i * 4;
      ttip.textContent = name(i) + " • " + kb(l[2]) + " • " + percent(l);
      ttip.hidden = false;
      var tw = ttip.offsetWidth, th = ttip.offsetHeight;
      var left = Math.min(Math.max(0, rect[o] + rect[o + 2] / 2 - tw / 2), W - tw);
      var top = rect[o + 1] - th - 6;
      if (top < 0) top = Math.min(H - th, rect[o + 1] + rect[o + 3] + 6);
      ttip.style.left = left + "px";
      ttip.style.top = top + "px";
    }

    canvas.addEventListener("pointermove", function (ev) {
      var b = canvas.getBoundingClientRect();
      px = ev.clientX - b.left; py = ev.clientY - b.top;
      if (!pending) { pending = true; requestAnimationFrame(frame); }
    });
    canvas.addEventListener("pointerleave", function () {
      px = py = -1;
      if (!pending) { pending = true; requestAnimationFrame(frame); }
    });
    canvas.addEventListener("click", function (ev) {
      var b = canvas.getBoundingClientRect(), i = find(ev.clientX - b.left, ev.clientY - b.top);
      if (i < 0) return;
      var l = T.leaves[i], p = new URLSearchParams();
      if (l[4]) p.set("q", l[4].toString(16).padStart(8, "0"));
      else p.set("unit", "src/" + T.groups[l[0]].path + "/" + l[1]);
      location.href = "functions.html?" + p.toString();
    });

    // decomp.dev's filter: every word must hold; a word is a comparison (<, >, <=, >=, =, !=) of the share
    // matched (70%) or the size (10kb, 2MB, 500B; 1 kB = 1,000 bytes), or else a part of the name
    var UNITS = ["b", "kb", "mb", "gb"];
    var CMP = /^(>=|<=|!=|==|=|>|<)(\d+(?:\.\d+)?)(%|b|kb|mb|gb)$/;
    function holds(word, i) {
      var l = T.leaves[i], m = CMP.exec(word);
      if (!m) return name(i).toLowerCase().indexOf(word) >= 0;
      var v, n = parseFloat(m[2]);
      if (m[3] === "%") v = 100 * l[3] / l[2];
      else { v = l[2]; n *= Math.pow(1000, UNITS.indexOf(m[3])); }
      switch (m[1]) {
        case ">": return v > n; case "<": return v < n; case ">=": return v >= n; case "<=": return v <= n;
        case "!=": return v !== n; default: return v === n;
      }
    }
    function filter() {
      var words = input.value.toLowerCase().split(/\s+/).filter(Boolean);
      if (!words.length) { dim = null; return; }
      dim = new Uint8Array(T.leaves.length);
      for (var i = 0; i < T.leaves.length; i++) {
        for (var k = 0; k < words.length; k++) if (!holds(words[k], i)) { dim[i] = 1; break; }
      }
    }

    function resize() {
      var w = Math.floor(twrap.clientWidth);
      if (!T || !w || w === W) return;
      W = w; H = Math.round(w / 2);
      layout();
      draw();
    }
    var ftimer;
    input.addEventListener("input", function () {
      clearTimeout(ftimer);
      ftimer = setTimeout(function () {
        filter(); draw();
        var u = new URL(location.href);
        if (input.value) u.searchParams.set("filter", input.value); else u.searchParams.delete("filter");
        history.replaceState(null, "", u);
      }, 120);
    });

    fetch("data/treemap.json").then(function (r) { return r.json(); }).then(function (d) {
      T = d;
      tree();
      var f = new URL(location.href).searchParams.get("filter");
      if (f) input.value = f;
      filter();
      resize();
      new ResizeObserver(function () { requestAnimationFrame(resize); }).observe(twrap);
    });
  }

  // code map, by address
  var map = document.querySelector("svg.codemap");
  if (map) {
    var mwrap = map.parentNode;
    function hex(n) { return "0x" + n.toString(16).toUpperCase().padStart(6, "0"); }
    map.addEventListener("pointermove", function (ev) {
      var r = ev.target.closest("rect");
      if (!r) return;
      var c = data.cells[+r.dataset.i];
      var share = c[1] ? Math.round(100 * c[2] / c[1]) : 0;
      var lines = [
        { text: c[2] ? share + "% decompiled" : "Not decompiled yet" },
        { text: hex(c[0]) + " to " + hex(c[0] + 4096) },
        { text: c[1].toLocaleString("en-US") + " bytes of code", note: c[2] ? "(" + c[2].toLocaleString("en-US") + " decompiled)" : "" }
      ];
      var box = map.getBoundingClientRect();
      var rb = r.getBoundingClientRect();
      var t = tip(mwrap, lines);
      place(mwrap, t, rb.left - box.left + rb.width / 2, rb.top - box.top);
    });
    map.addEventListener("pointerleave", function () { mwrap.querySelector(".tooltip").hidden = true; });
  }
})();
