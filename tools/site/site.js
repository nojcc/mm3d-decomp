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

  // treemap: one rectangle per unit of the report, area by bytes of code (data.units:
  // [path, category, code, matched, first address, end address], largest first)
  var canvas = document.querySelector("canvas.treemap");
  if (canvas && data.units && data.units.length) {
    var twrap = canvas.parentNode;
    var units = data.units;
    var input = document.getElementById("tm-q");
    var rects = [], hover = -1, shown = null;

    // Squarified treemap (Bruls, Huizing and van Wijk): lay the values, largest first, in rows along the
    // shorter side, adding to a row while that improves its worst aspect ratio.
    function squarify(values, x, y, w, h) {
      var total = values.reduce(function (a, v) { return a + v; }, 0);
      var scale = (w * h) / total, out = new Array(values.length), i = 0;
      function worst(row, sum, side) {
        var mx = 0, mn = Infinity;
        row.forEach(function (k) { var a = values[k] * scale; if (a > mx) mx = a; if (a < mn) mn = a; });
        var s2 = sum * sum, side2 = side * side;
        return Math.max(side2 * mx / s2, s2 / (side2 * mn));
      }
      while (i < values.length) {
        var side = Math.min(w, h), row = [i], sum = values[i] * scale;
        var j = i + 1;
        while (j < values.length) {
          var next = sum + values[j] * scale;
          if (worst(row.concat([j]), next, side) > worst(row, sum, side)) break;
          row.push(j); sum = next; j++;
        }
        var thick = sum / side, pos = 0;
        row.forEach(function (k) {
          var len = values[k] * scale / thick;
          out[k] = w >= h ? [x, y + pos, thick, len] : [x + pos, y, len, thick];
          pos += len;
        });
        if (w >= h) { x += thick; w -= thick; } else { y += thick; h -= thick; }
        i = j;
      }
      return out;
    }

    function colour(u) {
      if (u[3] >= u[2]) return [45, 164, 78];        // fully decompiled: green
      if (u[3] > 0) {                                 // partly: blue, brighter with more decompiled
        var t = u[3] / u[2];
        return [30 + 40 * t, 80 + 90 * t, 150 + 90 * t];
      }
      return [58, 58, 62];                            // not yet: dark grey
    }

    function kb(n) { return (n / 1024).toFixed(2) + " kB"; }
    function share(u) { return (100 * u[3] / u[2]).toFixed(2) + "%"; }
    function hex(n) { return "0x" + n.toString(16).toUpperCase(); }
    function label(u) { return u[4] ? u[0] + " (" + hex(u[4]) + " to " + hex(u[5] - 1) + ")" : u[0]; }

    // "camera <70% >10kb": a name substring, a share threshold and a size threshold, in any order
    function parse(text) {
      var f = { words: [], pct: [], size: [] };
      text.toLowerCase().split(/\s+/).forEach(function (w) {
        var m;
        if (!w) return;
        if ((m = /^([<>]=?)(\d+(?:\.\d+)?)%$/.exec(w))) f.pct.push([m[1], +m[2]]);
        else if ((m = /^([<>]=?)(\d+(?:\.\d+)?)(b|kb|mb)$/.exec(w)))
          f.size.push([m[1], +m[2] * (m[3] === "mb" ? 1048576 : m[3] === "kb" ? 1024 : 1)]);
        else f.words.push(w);
      });
      return f;
    }
    function cmp(op, a, b) { return op === "<" ? a < b : op === ">" ? a > b : op === "<=" ? a <= b : a >= b; }
    function matches(u, f) {
      var name = u[0].toLowerCase(), p = 100 * u[3] / u[2];
      return f.words.every(function (w) { return name.indexOf(w) >= 0; }) &&
        f.pct.every(function (c) { return cmp(c[0], p, c[1]); }) &&
        f.size.every(function (c) { return cmp(c[0], u[2], c[1]); });
    }

    function draw() {
      var w = twrap.clientWidth, h = Math.round(Math.max(320, Math.min(720, w * 0.6)));
      var dpr = window.devicePixelRatio || 1;
      canvas.width = Math.round(w * dpr); canvas.height = Math.round(h * dpr);
      canvas.style.width = w + "px"; canvas.style.height = h + "px";
      var ctx = canvas.getContext("2d");
      ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
      rects = squarify(units.map(function (u) { return u[2]; }), 0, 0, w, h);
      ctx.fillStyle = "#16161a";
      ctx.fillRect(0, 0, w, h);
      units.forEach(function (u, k) {
        var r = rects[k], c = colour(u);
        var g = ctx.createLinearGradient(r[0], r[1], r[0] + r[2], r[1] + r[3]);
        g.addColorStop(0, "rgb(" + Math.min(255, c[0] + 28) + "," + Math.min(255, c[1] + 28) + "," + Math.min(255, c[2] + 28) + ")");
        g.addColorStop(1, "rgb(" + Math.max(0, c[0] - 22) + "," + Math.max(0, c[1] - 22) + "," + Math.max(0, c[2] - 22) + ")");
        ctx.globalAlpha = shown && !shown[k] ? 0.18 : 1;
        ctx.fillStyle = g;
        ctx.fillRect(r[0], r[1], r[2], r[3]);
        if (r[2] > 2 && r[3] > 2) {
          ctx.strokeStyle = "rgba(0,0,0,0.75)";
          ctx.lineWidth = 1;
          ctx.strokeRect(r[0] + 0.5, r[1] + 0.5, r[2] - 1, r[3] - 1);
        }
      });
      ctx.globalAlpha = 1;
      if (hover >= 0) {
        var r = rects[hover];
        ctx.strokeStyle = "#ffffff";
        ctx.lineWidth = 2;
        ctx.strokeRect(r[0] + 1, r[1] + 1, Math.max(1, r[2] - 2), Math.max(1, r[3] - 2));
      }
    }

    function at(ev) {
      var box = canvas.getBoundingClientRect(), x = ev.clientX - box.left, y = ev.clientY - box.top;
      for (var k = 0; k < rects.length; k++) {
        var r = rects[k];
        if (x >= r[0] && x < r[0] + r[2] && y >= r[1] && y < r[1] + r[3]) return [k, x, y];
      }
      return [-1, x, y];
    }

    canvas.addEventListener("pointermove", function (ev) {
      var hit = at(ev);
      if (hit[0] !== hover) { hover = hit[0]; draw(); }
      if (hover < 0) { twrap.querySelector(".tooltip").hidden = true; return; }
      var u = units[hover];
      var t = tip(twrap, [{ text: label(u) + " • " + kb(u[2]) + " • " + share(u) }]);
      place(twrap, t, hit[1], hit[2]);
      canvas.style.cursor = "pointer";
    });
    canvas.addEventListener("pointerleave", function () {
      hover = -1; draw();
      twrap.querySelector(".tooltip").hidden = true;
    });
    canvas.addEventListener("click", function (ev) {
      var k = at(ev)[0];
      if (k < 0) return;
      var u = units[k], p = new URLSearchParams();
      if (u[4]) { p.set("from", u[4].toString(16)); p.set("to", u[5].toString(16)); }
      else p.set("unit", "src/" + u[0]);
      location.href = "functions.html?" + p.toString();
    });

    var timer;
    input.addEventListener("input", function () {
      clearTimeout(timer);
      timer = setTimeout(function () {
        var f = parse(input.value);
        shown = input.value.trim() ? units.map(function (u) { return matches(u, f); }) : null;
        draw();
      }, 100);
    });
    var rt;
    window.addEventListener("resize", function () { clearTimeout(rt); rt = setTimeout(draw, 100); });
    draw();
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
