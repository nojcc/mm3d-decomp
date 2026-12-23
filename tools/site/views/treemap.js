const LCOL = ['#9dc8f7', '#6aabf1', '#338ced', '#2370cd', '#1757ac'];
const cv = document.getElementById('cv'), ov = document.getElementById('ov'); let W, H, ctx, octx, leaves = [], grid, hov = -1;
const U = []; for (let i = 0; i < N; i++) if (D.st[i] !== 0) U.push(i);
const total = U.reduce((a, i) => a + D.s[i], 0);
document.getElementById('total').textContent = fmtN(U.length) + ' functions, ' + fmtN(total) + ' bytes of code not matched';
const gIdx = i => D.files[D.k[i]][1], lIdx = i => layer(D.h[i]);
function squarify(items, x, y, w, h, out){ // items: [{v, ...}] sorted desc; out gets {x,y,w,h,item}
  const sum = items.reduce((a, b) => a + b.v, 0); if (!sum || w <= 0 || h <= 0) return;
  const scale = w * h / sum; let i = 0;
  while (i < items.length) {
    const short = Math.min(w, h); let row = [], rs = 0, worst = Infinity;
    while (i < items.length) { const v = items[i].v * scale, nrs = rs + v, mx = Math.max(row.length ? row[0].v*scale : v, v), mn = Math.min(row.length ? row[row.length-1].v*scale : v, v);
      const nw = Math.max(short*short*mx/(nrs*nrs), nrs*nrs/(short*short*mn)); if (row.length && nw > worst) break; row.push(items[i]); rs = nrs; worst = nw; i++; }
    const thick = rs / short;
    if (w >= h) { let yy = y; for (const it of row) { const hh = it.v*scale/thick; out.push({x, y: yy, w: thick, h: hh, item: it}); yy += hh; } x += thick; w -= thick; }
    else { let xx = x; for (const it of row) { const ww = it.v*scale/thick; out.push({x: xx, y, w: ww, h: thick, item: it}); xx += ww; } y += thick; h -= thick; }
  }
}
function build(){ hov = -1; if (octx) octx.clearRect(0, 0, W, H); hideTip();
  const nest = document.getElementById('nest').value;
  const k1 = nest === 'gl' ? gIdx : lIdx, k2 = nest === 'gl' ? lIdx : gIdx;
  const name1 = nest === 'gl' ? (k => GROUP_LABELS[D.groups[k]]) : (k => 'Layer ' + LAYERS[k]), name2 = nest === 'gl' ? (k => 'layer ' + LAYERS[k]) : (k => GROUP_LABELS[D.groups[k]]);
  const tree = new Map(); for (const i of U) { const a = k1(i), b = k2(i); if (!tree.has(a)) tree.set(a, new Map()); const t = tree.get(a); if (!t.has(b)) t.set(b, []); t.get(b).push(i); }
  const top = [...tree].map(([k, m]) => ({k, m, v: [...m.values()].flat().reduce((a, i) => a + D.s[i], 0)})).sort((a, b) => b.v - a.v);
  const r1 = []; squarify(top, 0, 0, W, H, r1);
  leaves = []; const boxes = [];
  for (const b1 of r1) { const subs = [...b1.item.m].map(([k, arr]) => ({k, arr, v: arr.reduce((a, i) => a + D.s[i], 0)})).sort((a, b) => b.v - a.v);
    const head = b1.h > 40 && b1.w > 80 ? 16 : 0; const r2 = []; squarify(subs, b1.x + 1, b1.y + 1 + head, b1.w - 2, b1.h - 2 - head, r2);
    boxes.push({r: b1, label: name1(b1.item.k), v: b1.item.v, lvl: 1});
    for (const b2 of r2) { const items = b2.item.arr.map(i => ({v: D.s[i], i})).sort((a, b) => b.v - a.v); const r3 = []; squarify(items, b2.x, b2.y, b2.w, b2.h, r3);
      for (const l of r3) leaves.push({x: l.x, y: l.y, w: l.w, h: l.h, i: l.item.i}); boxes.push({r: b2, label: name2(b2.item.k), v: b2.item.v, lvl: 2}); } }
  grid = new Map(); const C = 16;
  leaves.forEach((l, n) => { for (let gx = Math.floor(l.x/C); gx <= Math.floor((l.x + l.w)/C); gx++) for (let gy = Math.floor(l.y/C); gy <= Math.floor((l.y + l.h)/C); gy++) { const key = gx*4096 + gy; if (!grid.has(key)) grid.set(key, []); grid.get(key).push(n); } });
  draw(boxes); table(top, name1, name2);
}
function colour(i){ return document.getElementById('col').value === 'layer' ? LCOL[lIdx(i)] : ST_COLORS[slot(i)]; }
function draw(boxes){
  ctx.fillStyle = '#0b0b0b'; ctx.fillRect(0, 0, W, H);
  for (const l of leaves) { ctx.fillStyle = colour(l.i); ctx.fillRect(l.x, l.y, l.w, l.h);
    if (l.w > 3 && l.h > 3) { ctx.strokeStyle = 'rgba(11,11,11,0.7)'; ctx.lineWidth = 0.6; ctx.strokeRect(l.x + 0.3, l.y + 0.3, l.w - 0.6, l.h - 0.6); } }
  for (const b of boxes) { ctx.strokeStyle = '#0b0b0b'; ctx.lineWidth = b.lvl === 1 ? 3 : 1.5; ctx.strokeRect(b.r.x, b.r.y, b.r.w, b.r.h); }
  ctx.font = '600 12px -apple-system,sans-serif'; ctx.textBaseline = 'top';
  for (const b of boxes) { if (b.lvl === 1 && b.r.h > 40 && b.r.w > 80) { ctx.fillStyle = '#0b0b0b'; ctx.fillRect(b.r.x + 1, b.r.y + 1, b.r.w - 2, 16); ctx.fillStyle = '#efefef'; ctx.fillText(fit(b.label + ' · ' + fmtB(b.v), b.r.w - 8), b.r.x + 5, b.r.y + 3); } }
  ctx.font = '11px -apple-system,sans-serif';
  for (const b of boxes) { if (b.lvl === 2 && b.r.h > 30 && b.r.w > 70) { const t = fit(b.label + ' · ' + fmtB(b.v), b.r.w - 10), tw = ctx.measureText(t).width; ctx.fillStyle = 'rgba(11,11,11,0.78)'; ctx.fillRect(b.r.x + 3, b.r.y + 3, tw + 8, 15); ctx.fillStyle = '#efefef'; ctx.fillText(t, b.r.x + 7, b.r.y + 5); } }
}
function fit(t, w){ if (ctx.measureText(t).width <= w) return t; while (t.length > 3 && ctx.measureText(t + '…').width > w) t = t.slice(0, -1); return t + '…'; }
function table(top, name1, name2){
  let t = '<table><tr><th>Group</th><th>Functions</th><th>Bytes</th><th>Share</th></tr>';
  for (const b of top) { const subs = [...b.m].sort((x, y) => y[1].reduce((a, i) => a + D.s[i], 0) - x[1].reduce((a, i) => a + D.s[i], 0));
    t += `<tr><td><b>${name1(b.k)}</b></td><td>${fmtN([...b.m.values()].flat().length)}</td><td>${fmtN(b.v)}</td><td>${(100*b.v/total).toFixed(1)}%</td></tr>`;
    for (const [k, arr] of subs) { const v = arr.reduce((a, i) => a + D.s[i], 0); t += `<tr><td style="padding-left:22px">${name2(k)}</td><td>${fmtN(arr.length)}</td><td>${fmtN(v)}</td><td>${(100*v/total).toFixed(1)}%</td></tr>`; } }
  document.getElementById('tbl').innerHTML = t + '</table>';
}
function legend(){ document.getElementById('legend').innerHTML = document.getElementById('col').value === 'layer'
  ? LAYERS.map((l, k) => `<span><i style="background:${LCOL[k]}"></i>Layer ${l}</span>`).join('') + '<span>Lighter is lower in the pyramid</span>'
  : legendHTML([1, 2, 3, 4]); }
function resize(){ W = cv.parentElement.clientWidth - 28; H = Math.round(W * 0.6); ctx = hidpi(cv, W, H); octx = hidpi(ov, W, H);
  const r = cv.getBoundingClientRect(), p = cv.parentElement.getBoundingClientRect(); ov.style.left = (r.left - p.left) + 'px'; ov.style.top = (r.top - p.top) + 'px'; cv.parentElement.style.position = 'relative'; legend(); build(); }
let raf = 0, ev = null;
cv.addEventListener('mousemove', e => { ev = e; if (raf) return; raf = requestAnimationFrame(() => { raf = 0; const r = cv.getBoundingClientRect(), x = ev.clientX - r.left, y = ev.clientY - r.top;
  let n = -1; for (const k of (grid.get(Math.floor(x/16)*4096 + Math.floor(y/16)) || [])) { const l = leaves[k]; if (x >= l.x && x < l.x + l.w && y >= l.y && y < l.y + l.h) { n = k; break; } }
  if (n !== hov) { hov = n; octx.clearRect(0, 0, W, H); if (n >= 0) { const l = leaves[n]; octx.strokeStyle = '#fff'; octx.lineWidth = 2; octx.strokeRect(l.x + 1, l.y + 1, Math.max(1, l.w - 2), Math.max(1, l.h - 2)); } }
  cv.style.cursor = n >= 0 ? 'pointer' : 'default';
  if (n >= 0) { const i = leaves[n].i; showTip(`<b>${nameOf(i)}</b> • ${(D.s[i]/1000).toFixed(2)} kB • layer ${D.h[i]}<br>` + fnTip(i).split('<br>').slice(2).join('<br>'), ev.clientX, ev.clientY); } else hideTip(); }); });
cv.addEventListener('mouseleave', () => { hideTip(); octx.clearRect(0, 0, W, H); hov = -1; });
cv.addEventListener('click', () => { if (hov >= 0) window.open('explorer.html#f=' + D.a[leaves[hov].i].toString(16), '_blank'); });
document.getElementById('nest').onchange = build; document.getElementById('col').onchange = () => { legend(); build(); };
resize(); let rt; addEventListener('resize', () => { clearTimeout(rt); rt = setTimeout(resize, 150); });
