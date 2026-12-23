const GCOL = ['#338ced', '#e76624', '#00a888', '#d28e05', '#e24d8b', '#0aac23', '#9887ef', '#eb6263'];
const G = D.groups.length, F = D.files.length;
document.getElementById('legend').innerHTML = D.groups.map((g, i) => `<span><i style="background:${GCOL[i]};border-radius:5px"></i>${GROUP_LABELS[g]}</span>`).join('') + '<span>Circle area: bytes of code</span>';
// file-level weights and sizes
const fBytes = new Float64Array(F), fMatched = new Float64Array(F), fCount = new Int32Array(F);
for (let i = 0; i < N; i++) { fBytes[D.k[i]] += D.s[i]; fCount[D.k[i]]++; if (D.st[i] === 0) fMatched[D.k[i]] += D.s[i]; }
const fw = new Map();
for (let i = 0; i < N; i++) { const a = D.k[i]; for (const j of D.e[i]) { const b = D.k[j]; if (a !== b) { const key = a * F + b; fw.set(key, (fw.get(key) || 0) + 1); } } }
const fEdges = [...fw].map(([k, w]) => [Math.floor(k / F), k % F, w]);
const gw = Array.from({length: G}, () => new Array(G).fill(0));
for (let i = 0; i < N; i++) { const a = D.files[D.k[i]][1]; for (const j of D.e[i]) gw[a][D.files[D.k[j]][1]]++; }
const gBytes = new Array(G).fill(0), gMatched = new Array(G).fill(0), gCount = new Array(G).fill(0);
for (let i = 0; i < N; i++) { const g = D.files[D.k[i]][1]; gBytes[g] += D.s[i]; gCount[g]++; if (D.st[i] === 0) gMatched[g] += D.s[i]; }
// matrix
(function(){
  const max = Math.max(...gw.flat()); let t = '<table><tr><th>from \\ into</th>' + D.groups.map(g => `<th>${GROUP_LABELS[g]}</th>`).join('') + '</tr>';
  gw.forEach((r, a) => { t += `<tr><td>${GROUP_LABELS[D.groups[a]]}</td>` + r.map(v => { const k = v ? Math.log(v) / Math.log(max) : 0; return `<td style="background:rgba(51,140,237,${(0.08 + 0.7*k).toFixed(2)})">${fmtN(v)}</td>`; }).join('') + '</tr>'; });
  document.getElementById('mat').innerHTML = t + '</table>';
})();
const cv = document.getElementById('cv'); let W = 0, H = 0, ctx, mode = 'files', nodes = [], edges = [], hover = -1;
function build(){
  if (mode === 'groups') {
    nodes = D.groups.map((g, i) => ({id: i, g: i, bytes: gBytes[i], matched: gMatched[i], count: gCount[i], label: GROUP_LABELS[g]}));
    edges = []; gw.forEach((r, a) => r.forEach((w, b) => { if (a !== b && w) edges.push([a, b, w]); }));
  } else {
    nodes = D.files.map((f, i) => ({id: i, g: f[1], bytes: fBytes[i], matched: fMatched[i], count: fCount[i], label: f[0]}));
    edges = fEdges;
  }
  layout();
}
function baseR(n){ return mode === 'groups' ? 14 + Math.sqrt(n.bytes) / 16 : 1.5 + Math.sqrt(n.bytes) / 30; }
function rad(n){ return n.r; }
function layout(){
  W = cv.parentElement.clientWidth - 28; H = Math.round(W * 0.68); ctx = hidpi(cv, W, H);
  // pack each group's nodes in a spiral, largest first, then set the clusters on a ring
  const clusters = [];
  for (let g = 0; g < G; g++) {
    const mem = nodes.filter(n => n.g === g).sort((a, b) => b.bytes - a.bytes), placed = [];
    for (const n of mem) { n.r = baseR(n); let t = 0;
      while (true) { const rr = 1.2 * Math.sqrt(t) * 2.2, x = rr * Math.cos(t * 2.39996), y = rr * Math.sin(t * 2.39996);
        if (placed.every(m => (m.lx - x) ** 2 + (m.ly - y) ** 2 >= (m.r + n.r + 1.5) ** 2)) { n.lx = x; n.ly = y; break; } t += 1; }
      placed.push(n); }
    const R = Math.max(10, ...mem.map(n => Math.hypot(n.lx, n.ly) + n.r)); clusters.push({g, mem, R});
  }
  const gap = mode === 'groups' ? 60 : 26, circ = clusters.reduce((a, c) => a + 2 * c.R + gap, 0), RING = circ / (2 * Math.PI);
  let ang = -Math.PI / 2, minx = 1e9, maxx = -1e9, miny = 1e9, maxy = -1e9;
  for (const c of clusters) { const half = (c.R + gap / 2) / RING; ang += half; c.cx = RING * Math.cos(ang); c.cy = RING * Math.sin(ang); ang += half;
    minx = Math.min(minx, c.cx - c.R); maxx = Math.max(maxx, c.cx + c.R); miny = Math.min(miny, c.cy - c.R - 18); maxy = Math.max(maxy, c.cy + c.R + 18); }
  const sc = Math.min((W - 40) / (maxx - minx), (H - 40) / (maxy - miny)), ox = W / 2 - sc * (minx + maxx) / 2, oy = H / 2 - sc * (miny + maxy) / 2;
  for (const c of clusters) { c.X = ox + sc * c.cx; c.Y = oy + sc * c.cy; c.RR = sc * c.R;
    for (const n of c.mem) { n.x = c.X + sc * n.lx; n.y = c.Y + sc * n.ly; n.r *= sc; } }
  layout.clusters = clusters;
  draw();
}
function draw(){
  ctx.clearRect(0, 0, W, H);
  const thr = +document.getElementById('thr').value, cross = document.getElementById('cross').checked;
  const maxW = Math.max(1, ...edges.map(e => e[2]));
  for (const [a, b, w] of edges) {
    const on = hover >= 0 && (a === hover || b === hover);
    if (!on && (w < thr || (cross && nodes[a].g === nodes[b].g))) continue;
    if (hover >= 0 && !on) continue;
    const A = nodes[a], B = nodes[b], k = Math.log(1 + w) / Math.log(1 + maxW);
    ctx.strokeStyle = on ? (a === hover ? 'rgba(239,239,239,0.85)' : 'rgba(231,102,36,0.85)') : `rgba(156,156,156,${0.05 + 0.35*k})`;
    ctx.lineWidth = mode === 'groups' ? 1 + 12*k : 0.4 + 2.5*k;
    const mx = (A.x + B.x)/2 - (B.y - A.y)*0.12 + (W/2 - (A.x + B.x)/2)*0.35, my = (A.y + B.y)/2 + (B.x - A.x)*0.12 + (H/2 - (A.y + B.y)/2)*0.35;
    ctx.beginPath(); ctx.moveTo(A.x, A.y); ctx.quadraticCurveTo(mx, my, B.x, B.y); ctx.stroke();
  }
  if (mode === 'files') for (const c of layout.clusters) { ctx.strokeStyle = '#303030'; ctx.lineWidth = 1; ctx.beginPath(); ctx.arc(c.X, c.Y, c.RR + 4, 0, 7); ctx.stroke();
    ctx.font = '600 12px -apple-system,sans-serif'; ctx.fillStyle = '#efefef'; ctx.textAlign = 'center'; const up = c.Y < H / 2; ctx.fillText(GROUP_LABELS[D.groups[c.g]], c.X, up ? c.Y - c.RR - 10 : c.Y + c.RR + 20); }
  const big = mode === 'groups' ? nodes : [];
  for (const n of nodes) { const r = rad(n); ctx.beginPath(); ctx.arc(n.x, n.y, r, 0, 7); ctx.fillStyle = GCOL[n.g]; ctx.globalAlpha = hover >= 0 && n.id !== hover ? 0.55 : 1; ctx.fill(); ctx.globalAlpha = 1;
    ctx.lineWidth = n.id === hover ? 2.5 : 1; ctx.strokeStyle = n.id === hover ? '#efefef' : '#191919'; ctx.stroke(); }
  ctx.font = (mode === 'groups' ? '13px' : '11px') + ' -apple-system,sans-serif'; ctx.fillStyle = '#efefef'; ctx.textAlign = 'center';
  for (const n of big) { const short = n.label.split('/').slice(-1)[0]; ctx.fillText(mode === 'groups' ? n.label : short, n.x, n.y + rad(n) + 13); }
}
function side(i){
  const n = nodes[i], out = edges.filter(e => e[0] === i).sort((a, b) => b[2] - a[2]), inn = edges.filter(e => e[1] === i).sort((a, b) => b[2] - a[2]);
  const li = (arr, k) => arr.slice(0, 12).map(e => `<tr><td>${nodes[e[k]].label}</td><td>${fmtN(e[2])}</td></tr>`).join('') || '<tr><td class="note">none</td><td></td></tr>';
  document.getElementById('side').innerHTML = `<b>${n.label}</b><div class="note">${GROUP_LABELS[D.groups[n.g]]} · ${fmtN(n.count)} functions · ${fmtB(n.bytes)} · ${(100*n.matched/n.bytes || 0).toFixed(1)}% matched by bytes</div>` +
   `<div class="note" style="margin-top:10px"><span style="color:#efefef">━</span> Calls into (${out.length})</div><table>${li(out, 1)}</table>` +
   `<div class="note" style="margin-top:10px"><span style="color:#e76624">━</span> Called from (${inn.length})</div><table>${li(inn, 0)}</table>`;
}
let raf = 0, last = null;
cv.addEventListener('mousemove', e => { last = e; if (raf) return; raf = requestAnimationFrame(() => { raf = 0; const r = cv.getBoundingClientRect(), x = last.clientX - r.left, y = last.clientY - r.top;
  let best = -1, bd = 1e9; for (const n of nodes) { const d = Math.hypot(n.x - x, n.y - y) - rad(n); if (d < 4 && d < bd) { bd = d; best = n.id; } }
  if (best !== hover) { hover = best; draw(); if (best >= 0) side(best); }
  if (best >= 0) { const n = nodes[best]; showTip(`<b>${n.label}</b><br>${fmtN(n.count)} functions • ${fmtB(n.bytes)} • ${(100*n.matched/n.bytes || 0).toFixed(1)}% matched`, last.clientX, last.clientY); } else hideTip(); }); });
cv.addEventListener('mouseleave', () => { hover = -1; hideTip(); draw(); });
const setMode = m => { mode = m; document.getElementById('mFiles').classList.toggle('on', m === 'files'); document.getElementById('mGroups').classList.toggle('on', m === 'groups'); hover = -1; build(); };
document.getElementById('mFiles').onclick = () => setMode('files'); document.getElementById('mGroups').onclick = () => setMode('groups');
document.getElementById('thr').onchange = document.getElementById('cross').onchange = draw;
build(); let rt; addEventListener('resize', () => { clearTimeout(rt); rt = setTimeout(layout, 200); });
