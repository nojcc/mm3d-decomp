// Shared by the call graph pages. D is the data object in data/graph.js (tools/site/views.py).
const N = D.a.length;
const ST_COLORS = ['#338ced', '#e76624', '#00a888', '#7a7a7a', '#4a4a4a'];
const ST_LABELS = ['Matched', 'Near miss', 'Skipped or blocked', 'Not tried', 'Runtime / SDK'];
const LAYERS = ['Leaf (0)', '1', '2–3', '4–7', '8+'];
const GROUP_LABELS = {engine:'Engine files', actors:'Actors', effects:'Effects', grezzo:'Grezzo classes', unsorted:'Unsorted', unattributed:'Game, not attributed', runtime:'Runtime', sdk:'SDK'};
// raw status: 0 matched, 1 near miss, 2 untried, 3 skipped/blocked -> colour slot
const SLOT = [0, 1, 3, 2];
function slot(i){ return D.rt[i] ? 4 : SLOT[D.st[i]]; }
function realSlot(i){ return SLOT[D.st[i]]; }
function layer(h){ return h === 0 ? 0 : h === 1 ? 1 : h <= 3 ? 2 : h <= 7 ? 3 : 4; }
function hex(a){ return '0x' + a.toString(16).toUpperCase().padStart(8, '0'); }
function nameOf(i){ return D.n[i] || 'FUN_' + D.a[i].toString(16).padStart(8, '0'); }
function fileOf(i){ return D.files[D.k[i]][0]; }
function groupOf(i){ return D.groups[D.files[D.k[i]][1]]; }
function fmtB(b){ return b >= 1e6 ? (b/1e6).toFixed(2) + ' MB' : b >= 1e3 ? (b/1e3).toFixed(1) + ' kB' : b + ' B'; }
function fmtN(n){ return n.toLocaleString('en-US'); }
// callers, built once from the callee lists
const CALLERS = Array.from({length: N}, () => []);
for (let i = 0; i < N; i++) for (const j of D.e[i]) CALLERS[j].push(i);
const BYADDR = new Map(); for (let i = 0; i < N; i++) BYADDR.set(D.a[i], i);
const tip = document.createElement('div'); tip.id = 'tip'; document.body.appendChild(tip);
let tipPending = null;
function showTip(html, x, y){
  tipPending = [html, x, y];
  if (showTip.raf) return;
  showTip.raf = requestAnimationFrame(() => {
    showTip.raf = 0; if (!tipPending) return;
    const [h, cx, cy] = tipPending; tip.innerHTML = h; tip.style.display = 'block';
    const w = tip.offsetWidth, ht = tip.offsetHeight;
    tip.style.left = Math.min(cx + 14, innerWidth - w - 8) + 'px';
    tip.style.top = (cy + 14 + ht > innerHeight ? cy - ht - 10 : cy + 14) + 'px';
  });
}
function hideTip(){ tipPending = null; tip.style.display = 'none'; }
function fnTip(i){
  const s = slot(i), st = ['matched','near miss','not tried','skipped or blocked'][D.st[i]];
  return `<b>${nameOf(i)}</b><br>${hex(D.a[i])} • ${fmtN(D.s[i])} B of code<br>` +
    `<span class="k">called from</span> ${fmtN(D.f[i])} <span class="k">places · calls</span> ${D.e[i].length} <span class="k">· height</span> ${D.h[i]}<br>` +
    `<span class="k">status</span> ${st}${D.rt[i] ? ' (runtime / SDK)' : ''}${D.c[i] ? ' · <b>most called</b>' : ''}<br><span class="k">${fileOf(i)}</span>`;
}
function legendHTML(slots, counts){
  return slots.map(s => `<span><i style="background:${ST_COLORS[s]}"></i>${ST_LABELS[s]}${counts ? ' ' + counts[s] : ''}</span>`).join('');
}
function hidpi(cv, w, h){
  const r = devicePixelRatio || 1; cv.width = Math.round(w*r); cv.height = Math.round(h*r);
  cv.style.width = w + 'px'; cv.style.height = h + 'px';
  const x = cv.getContext('2d'); x.setTransform(r, 0, 0, r, 0, 0); return x;
}
