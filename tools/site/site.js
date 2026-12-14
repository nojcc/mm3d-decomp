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

  // code map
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
