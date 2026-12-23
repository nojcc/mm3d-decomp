document.getElementById('legend').innerHTML = legendHTML([0,1,2,3,4]) + '<span>Circle area: code bytes. Columns: callers ← centre → callees.</span>';
const svg = document.getElementById('g'), NS = 'http://www.w3.org/2000/svg';
const q = document.getElementById('q'), sug = document.getElementById('sug');
let centre = null, history = [];
const lower = Array.from({length: N}, (_, i) => nameOf(i).toLowerCase());
q.addEventListener('input', () => {
  const t = q.value.trim().toLowerCase().replace(/^0x/, '');
  if (!t) { sug.style.display = 'none'; return; }
  const hits = [];
  for (let i = 0; i < N; i++) if (lower[i].includes(t) || D.a[i].toString(16).padStart(8,'0').includes(t)) hits.push(i);
  hits.sort((x, y) => D.f[y] - D.f[x]);
  sug.innerHTML = hits.slice(0, 25).map(i => `<div data-i="${i}" style="padding:4px 9px;cursor:pointer;display:flex;gap:10px"><i style="width:9px;height:9px;border-radius:5px;background:${ST_COLORS[slot(i)]};margin-top:5px"></i><span style="flex:1">${nameOf(i)}</span><span class="note">${hex(D.a[i])} · ${D.f[i]} callers</span></div>`).join('') || '<div class="note" style="padding:6px 9px">No match</div>';
  sug.style.display = 'block';
});
sug.addEventListener('mousedown', e => { const d = e.target.closest('[data-i]'); if (d) { go(+d.dataset.i); sug.style.display = 'none'; } });
q.addEventListener('keydown', e => { if (e.key === 'Enter') { const d = sug.querySelector('[data-i]'); if (d) { go(+d.dataset.i); sug.style.display = 'none'; } } });
q.addEventListener('blur', () => setTimeout(() => sug.style.display = 'none', 150));
document.getElementById('depth').onchange = document.getElementById('cap').onchange = () => draw();
document.getElementById('back').onclick = () => { if (history.length > 1) { history.pop(); centre = history[history.length-1]; draw(); } };
function go(i){ centre = i; history.push(i); location.hash = 'f=' + D.a[i].toString(16); q.value = nameOf(i); draw(); }
function el(t, a){ const e = document.createElementNS(NS, t); for (const k in a) e.setAttribute(k, a[k]); return e; }
function radius(i){ return Math.max(3, Math.min(20, Math.sqrt(D.s[i]) / 2.2)); }
function draw(){
  svg.innerHTML = ''; if (centre === null) return;
  const depth = +document.getElementById('depth').value, cap = +document.getElementById('cap').value;
  const cols = {0: [centre]}, more = {}, seen = new Set([centre]);
  for (const dir of [-1, 1]) {
    let prev = [centre];
    for (let d = 1; d <= depth; d++) {
      const cand = new Set();
      for (const p of prev) for (const n of (dir < 0 ? CALLERS[p] : D.e[p])) if (!seen.has(n)) cand.add(n);
      const arr = [...cand].sort((x, y) => D.f[y] - D.f[x] || D.s[y] - D.s[x]);
      cols[dir*d] = arr.slice(0, cap); more[dir*d] = arr.length - cols[dir*d].length;
      cols[dir*d].forEach(n => seen.add(n)); prev = cols[dir*d];
    }
  }
  const W = svg.clientWidth, maxRows = Math.max(...Object.values(cols).map(c => c.length + 1));
  const H = Math.max(400, Math.min(2400, maxRows * 22 + 60)); svg.setAttribute('height', H);
  const pos = new Map(), colW = W / (2*depth + 1);
  for (const k in cols) {
    const c = cols[k], x = (+k + depth + 0.5) * colW, step = Math.min(40, (H - 60) / (c.length + (more[k] ? 1 : 0) || 1));
    const top = H/2 - step * (c.length - 1) / 2 - (more[k] ? step/2 : 0);
    c.forEach((n, r) => pos.set(n, [x, top + r*step]));
    if (more[k]) { const t = el('text', {x: x, y: top + c.length*step + 4, fill: '#9c9c9c', 'font-size': 11, 'text-anchor': 'middle'}); t.textContent = '+' + more[k] + ' more'; svg.appendChild(t); }
  }
  const head = el('g', {}); svg.appendChild(head);
  for (let k = -depth; k <= depth; k++) { const t = el('text', {x: (k + depth + 0.5)*colW, y: 16, fill: '#9c9c9c', 'font-size': 12, 'text-anchor': 'middle'}); t.textContent = k < 0 ? (k === -1 ? 'callers' : 'callers ×' + (-k)) : k > 0 ? (k === 1 ? 'callees' : 'callees ×' + k) : 'centre'; head.appendChild(t); }
  const eg = el('g', {fill: 'none'}); svg.appendChild(eg);
  const edges = [];
  for (const [a, pa] of pos) for (const b of D.e[a]) { const pb = pos.get(b); if (pb && pb[0] > pa[0]) {
    const mx = (pa[0] + pb[0]) / 2, p = el('path', {d: `M${pa[0]},${pa[1]} C${mx},${pa[1]} ${mx},${pb[1]} ${pb[0]},${pb[1]}`, stroke: '#474747', 'stroke-width': 1});
    p.dataset.a = a; p.dataset.b = b; eg.appendChild(p); edges.push(p); } }
  const ng = el('g', {}); svg.appendChild(ng);
  for (const [n, [x, y]] of pos) {
    const g = el('g', {transform: `translate(${x},${y})`, style: 'cursor:pointer'});
    g.appendChild(el('circle', {r: radius(n), fill: ST_COLORS[slot(n)], stroke: n === centre ? '#efefef' : '#191919', 'stroke-width': n === centre ? 2.5 : 1.5}));
    const lab = el('text', {x: radius(n) + 5, y: 4, fill: n === centre ? '#efefef' : '#c8c8c8', 'font-size': n === centre ? 13 : 11, 'font-weight': n === centre ? 600 : 400});
    let s = nameOf(n); if (s.length > 30) s = s.slice(0, 29) + '…'; lab.textContent = s; g.appendChild(lab);
    g.addEventListener('mousemove', e => { showTip(fnTip(n), e.clientX, e.clientY); for (const p of edges) { const on = +p.dataset.a === n || +p.dataset.b === n; p.setAttribute('stroke', on ? '#efefef' : '#303030'); p.setAttribute('stroke-width', on ? 1.6 : 1); } });
    g.addEventListener('mouseleave', () => { hideTip(); for (const p of edges) { p.setAttribute('stroke', '#474747'); p.setAttribute('stroke-width', 1); } });
    g.addEventListener('click', () => { hideTip(); go(n); });
    ng.appendChild(g);
  }
  const c = centre;
  document.getElementById('title').innerHTML = `<b style="color:#efefef">${nameOf(c)}</b> · ${hex(D.a[c])} · ${fmtN(D.s[c])} B · called from ${fmtN(D.f[c])} places · calls ${D.e[c].length} · height ${D.h[c]} · ${fileOf(c)}`;
}
const h0 = location.hash.match(/f=([0-9a-f]+)/i);
go(h0 && BYADDR.has(parseInt(h0[1], 16)) ? BYADDR.get(parseInt(h0[1], 16)) : BYADDR.get(0x229298));
addEventListener('resize', draw);
