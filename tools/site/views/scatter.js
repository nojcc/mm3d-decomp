const cv = document.getElementById('cv'); let W, H, ctx, pts = [], grid, show = [true, true, true, true, true];
const counts = [0,0,0,0,0]; for (let i = 0; i < N; i++) counts[slot(i)]++;
const tg = document.getElementById('toggles');
tg.innerHTML = [0,1,2,3,4].map(s => `<label style="color:#9c9c9c"><input type="checkbox" data-s="${s}" checked><i style="background:${ST_COLORS[s]}"></i>${ST_LABELS[s]} ${fmtN(counts[s])}</label>`).join('') + '<span><i style="background:transparent;border:2px solid #efefef;border-radius:6px"></i>Most called, not tried</span>';
tg.onchange = e => { show[+e.target.dataset.s] = e.target.checked; draw(); };
document.getElementById('only').onchange = () => draw();
const PAD = {l: 56, r: 16, t: 12, b: 40}, XMAX = Math.max(...D.s), YMAX = Math.max(...D.f);
const lx = v => Math.log10(Math.max(4, v)), ly = v => Math.log10(1 + v);
// deterministic jitter so integer caller counts don't stack into lines
const jit = i => (((D.a[i] * 2654435761) >>> 0) / 4294967296 - 0.5);
function sx(i){ return PAD.l + (W - PAD.l - PAD.r) * (lx(D.s[i]) - lx(4)) / (lx(XMAX) - lx(4)) + jit(i) * 3; }
function sy(i){ return H - PAD.b - (H - PAD.t - PAD.b) * (ly(D.f[i]) + (D.f[i] < 20 ? jit(i ^ 7) * 0.035 : 0)) / ly(YMAX); }
function resize(){ W = cv.parentElement.clientWidth - 28; H = Math.round(Math.min(760, W * 0.6)); ctx = hidpi(cv, W, H);
  pts = new Float32Array(N * 2); for (let i = 0; i < N; i++) { pts[2*i] = sx(i); pts[2*i+1] = sy(i); }
  grid = new Map(); for (let i = 0; i < N; i++) { const k = Math.floor(pts[2*i]/8) * 4096 + Math.floor(pts[2*i+1]/8); if (!grid.has(k)) grid.set(k, []); grid.get(k).push(i); }
  draw(); }
function axes(){
  ctx.font = '11px -apple-system,sans-serif'; ctx.fillStyle = '#9c9c9c'; ctx.strokeStyle = '#303030'; ctx.lineWidth = 1;
  for (const v of [4, 16, 64, 256, 1024, 4096, 16384]) { if (v > XMAX * 1.5) break; const x = PAD.l + (W - PAD.l - PAD.r) * (lx(v) - lx(4)) / (lx(XMAX) - lx(4));
    ctx.beginPath(); ctx.moveTo(x, PAD.t); ctx.lineTo(x, H - PAD.b); ctx.stroke(); ctx.textAlign = 'center'; ctx.fillText(v >= 1024 ? v/1024 + ' KB' : v + ' B', x, H - PAD.b + 16); }
  for (const v of [0, 1, 3, 10, 30, 100, 300, 1000]) { const y = H - PAD.b - (H - PAD.t - PAD.b) * ly(v) / ly(YMAX);
    ctx.beginPath(); ctx.moveTo(PAD.l, y); ctx.lineTo(W - PAD.r, y); ctx.stroke(); ctx.textAlign = 'right'; ctx.fillText(v, PAD.l - 8, y + 4); }
  ctx.textAlign = 'center'; ctx.fillText('bytes of code', (W + PAD.l)/2, H - 6);
  ctx.save(); ctx.translate(14, (H - PAD.b + PAD.t)/2); ctx.rotate(-Math.PI/2); ctx.fillText('callers', 0, 0); ctx.restore();
  // the ringed functions' region
  const x1 = PAD.l + (W - PAD.l - PAD.r) * (lx(1024) - lx(4)) / (lx(XMAX) - lx(4)), y1 = H - PAD.b - (H - PAD.t - PAD.b) * ly(10) / ly(YMAX);
  ctx.setLineDash([4, 4]); ctx.strokeStyle = '#9c9c9c'; ctx.strokeRect(PAD.l, PAD.t, x1 - PAD.l, y1 - PAD.t); ctx.setLineDash([]);
  ctx.textAlign = 'left'; ctx.fillStyle = '#c8c8c8'; ctx.fillText('Under 1 KB, 10+ callers, not tried', PAD.l + 6, PAD.t + 14);
}
function draw(){
  ctx.clearRect(0, 0, W, H); axes();
  const only = document.getElementById('only').checked;
  for (const s of [4, 3, 2, 1, 0]) { if (!show[s]) continue; ctx.fillStyle = ST_COLORS[s]; ctx.globalAlpha = only ? 0.12 : 0.75;
    for (let i = 0; i < N; i++) if (slot(i) === s && !D.c[i]) { ctx.fillRect(pts[2*i] - 1.75, pts[2*i+1] - 1.75, 3.5, 3.5); } }
  ctx.globalAlpha = 1;
  for (let i = 0; i < N; i++) if (D.c[i] && show[slot(i)]) { ctx.beginPath(); ctx.arc(pts[2*i], pts[2*i+1], 2.6, 0, 7); ctx.fillStyle = ST_COLORS[slot(i)]; ctx.fill(); ctx.lineWidth = 1; ctx.strokeStyle = 'rgba(239,239,239,0.8)'; ctx.stroke(); }
}
function pick(x, y){ let best = -1, bd = 49; const gx = Math.floor(x/8), gy = Math.floor(y/8);
  for (let dx = -1; dx <= 1; dx++) for (let dy = -1; dy <= 1; dy++) for (const i of (grid.get((gx+dx)*4096 + gy+dy) || [])) { if (!show[slot(i)]) continue;
    const d = (pts[2*i]-x)**2 + (pts[2*i+1]-y)**2; if (d < bd) { bd = d; best = i; } } return best; }
let raf = 0, ev = null, hov = -1;
cv.addEventListener('mousemove', e => { ev = e; if (raf) return; raf = requestAnimationFrame(() => { raf = 0; const r = cv.getBoundingClientRect(); hov = pick(ev.clientX - r.left, ev.clientY - r.top);
  cv.style.cursor = hov >= 0 ? 'pointer' : 'default'; if (hov >= 0) showTip(fnTip(hov), ev.clientX, ev.clientY); else hideTip(); }); });
cv.addEventListener('mouseleave', hideTip);
cv.addEventListener('click', () => { if (hov >= 0) window.open('explorer.html#f=' + D.a[hov].toString(16), '_blank'); });
const ringed = []; for (let i = 0; i < N; i++) if (D.c[i]) ringed.push(i); ringed.sort((a, b) => D.f[b] - D.f[a]);
document.getElementById('lcn').textContent = ringed.length + ' functions, ' + fmtN(ringed.reduce((a, i) => a + D.s[i], 0)) + ' bytes';
document.getElementById('lc').innerHTML = '<table><tr><th>Function</th><th>Address</th><th>Bytes</th><th>Callers</th><th>Height</th><th>File</th></tr>' + ringed.map(i => `<tr><td><a style="color:#efefef" href="explorer.html#f=${D.a[i].toString(16)}" target="_blank">${nameOf(i)}</a></td><td>${hex(D.a[i])}</td><td>${D.s[i]}</td><td>${D.f[i]}</td><td>${D.h[i]}</td><td style="text-align:left">${fileOf(i)}</td></tr>`).join('') + '</table>';
resize(); addEventListener('resize', resize);
