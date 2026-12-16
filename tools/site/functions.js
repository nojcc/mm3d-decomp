// The functions page: search, filter and sort data/functions.json in the browser.
// Text goes in with textContent only.
(function () {
  var PAGE = 250;
  var STATUS = ["Not yet named", "Named", "✓ Decompiled"];
  var repo = JSON.parse(document.getElementById("site-data").textContent).repo;
  var q = document.getElementById("q");
  var status = document.getElementById("status");
  var sort = document.getElementById("sort");
  var tbody = document.getElementById("rows");
  var count = document.getElementById("count");
  var more = document.getElementById("more");
  var rows = [], sources = [], shown = [], limit = PAGE;
  // from the treemap: one source file (?unit=src/<path>, without the extension) or an address range (?from=&to=)
  var params = new URLSearchParams(location.search);
  var unit = params.get("unit"), from = params.get("from"), to = params.get("to");
  var scope = document.getElementById("scope");
  function stem(p) { return p.replace(/\.[^./]*$/, ""); }

  function hex(n) { return n.toString(16).padStart(8, "0"); }

  function cell(tr, text, cls) {
    var td = document.createElement("td");
    if (cls) td.className = cls;
    td.textContent = text;
    tr.appendChild(td);
    return td;
  }

  function render() {
    tbody.replaceChildren();
    var frag = document.createDocumentFragment();
    shown.slice(0, limit).forEach(function (r) {
      var tr = document.createElement("tr");
      cell(tr, "0x" + hex(r[0]).toUpperCase(), "addr");
      var name = cell(tr, "", "name");
      if (r[5] >= 0) {
        var a = document.createElement("a");
        a.href = "https://github.com/" + repo + "/blob/main/" + sources[r[5]];
        a.textContent = r[1];
        name.appendChild(a);
      } else {
        name.textContent = r[1];
      }
      if (r[3]) {
        var s = document.createElement("span");
        s.className = "muted";
        s.textContent = " (Thumb)";
        name.appendChild(s);
      }
      cell(tr, r[2].toLocaleString("en-US"), "num");
      cell(tr, STATUS[r[4]], "status s" + r[4]);
      frag.appendChild(tr);
    });
    tbody.appendChild(frag);
    var n = shown.length;
    count.textContent = n === rows.length
      ? n.toLocaleString("en-US") + " functions"
      : n.toLocaleString("en-US") + " of " + rows.length.toLocaleString("en-US") + " functions match";
    if (n > limit) {
      more.hidden = false;
      more.textContent = "Show " + Math.min(PAGE, n - limit).toLocaleString("en-US") + " more";
    } else {
      more.hidden = true;
    }
  }

  function apply() {
    var term = q.value.trim().toLowerCase().replace(/^0x/, "");
    var st = status.value;
    var lo = from ? parseInt(from, 16) : -1, hi = to ? parseInt(to, 16) : -1;
    shown = rows.filter(function (r) {
      if (unit && (r[6] < 0 || stem(sources[r[6]]) !== unit)) return false;
      if (lo >= 0 && (r[0] < lo || r[0] >= hi || r[6] >= 0)) return false;
      if (st !== "" && r[4] !== +st) return false;
      if (!term) return true;
      return r[1].toLowerCase().indexOf(term) >= 0 || hex(r[0]).indexOf(term) >= 0;
    });
    var key = sort.value;
    if (key === "size") shown.sort(function (a, b) { return b[2] - a[2] || a[0] - b[0]; });
    else if (key === "name") shown.sort(function (a, b) { return a[1] < b[1] ? -1 : a[1] > b[1] ? 1 : 0; });
    limit = PAGE;
    render();
  }

  // keep the filters in the URL so a search can be shared
  function fromUrl() {
    var p = new URLSearchParams(location.search);
    q.value = p.get("q") || "";
    status.value = p.get("status") || "";
    sort.value = p.get("sort") || "address";
  }
  function toUrl() {
    var p = new URLSearchParams();
    if (unit) p.set("unit", unit);
    if (from && to) { p.set("from", from); p.set("to", to); }
    if (q.value) p.set("q", q.value);
    if (status.value) p.set("status", status.value);
    if (sort.value !== "address") p.set("sort", sort.value);
    var s = p.toString();
    history.replaceState(null, "", s ? "?" + s : location.pathname);
  }

  var timer;
  q.addEventListener("input", function () { clearTimeout(timer); timer = setTimeout(function () { apply(); toUrl(); }, 120); });
  status.addEventListener("change", function () { apply(); toUrl(); });
  sort.addEventListener("change", function () { apply(); toUrl(); });
  more.addEventListener("click", function () { limit += PAGE; render(); });

  fromUrl();
  fetch("data/functions.json").then(function (r) { return r.json(); }).then(function (d) {
    rows = d.rows;
    sources = d.sources;
    if (scope && (unit || (from && to))) {
      scope.hidden = false;
      scope.firstChild.textContent = unit
        ? "Showing the functions of " + unit + ". "
        : "Showing the functions from 0x" + from.toUpperCase() + " to 0x" + to.toUpperCase() + " not yet in a source file. ";
    }
    apply();
  }).catch(function () {
    count.textContent = "Could not load data/functions.json.";
  });
})();
