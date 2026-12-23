const NS = 'http://www.w3.org/2000/svg', ORDER = [0, 1, 2, 3, 4];
function el(t, a){ const e = document.createElementNS(NS, t); for (const k in a) e.setAttribute(k, a[k]); return e; }
function rows(withRt){
  const H = Math.max(...D.h), R = Array.from({length: H + 1}, () => ({b: [0,0,0,0,0], c: [0,0,0,0,0]}));
  for (let i = 0; i < N; i++) { if (D.rt[i] && !withRt) continue; const s = slot(i); R[D.h[i]].b[s] += D.s[i]; R[D.h[i]].c[s]++; }
  return R;
}
function chart(svg, R, key, unit){
  svg.innerHTML = '';
  const W = svg.parentElement.clientWidth, rowH = 20, top = 22, left = 34, right = 84, H = top + R.length * rowH + 26;
  svg.setAttribute('height', H);
  const max = Math.max(...R.map(r => r[key].reduce((a, b) => a + b, 0)));
  const x = v => (W - left - right) * v / max;
  const ticks = 4;
  for (let t = 0; t <= ticks; t++) {
    const v = max * t / ticks, X = left + x(v);
    svg.appendChild(el('line', {x1: X, x2: X, y1: top, y2: H - 22, stroke: t ? '#303030' : '#474747'}));
    const tx = el('text', {x: X, y: H - 8, fill: '#9c9c9c', 'font-size': 11, 'text-anchor': t ? 'middle' : 'start'}); tx.textContent = unit(v); svg.appendChild(tx);
  }
  R.forEach((r, h) => {
    const y = top + (R.length - 1 - h) * rowH;
    const lab = el('text', {x: left - 6, y: y + 14, fill: '#9c9c9c', 'font-size': 11, 'text-anchor': 'end'}); lab.textContent = h; svg.appendChild(lab);
    let acc = 0; const total = r[key].reduce((a, b) => a + b, 0);
    ORDER.forEach(s => {
      const v = r[key][s]; if (!v) return;
      const w = x(v); const X = left + x(acc); acc += v;
      const rect = el('rect', {x: X, y: y + 3, width: Math.max(1, w - 2), height: rowH - 6, fill: ST_COLORS[s], rx: 1});
      rect.addEventListener('mousemove', e => showTip(`<b>Height ${h}</b> · ${ST_LABELS[s]}<br>${fmtN(r.c[s])} functions · ${fmtB(r.b[s])}<br><span class="k">${(100*v/total).toFixed(1)}% of this row's ${key === 'b' ? 'bytes' : 'functions'}</span>`, e.clientX, e.clientY));
      rect.addEventListener('mouseleave', hideTip);
      svg.appendChild(rect);
    });
    const pct = el('text', {x: left + x(total) + 6, y: y + 14, fill: '#9c9c9c', 'font-size': 11}); pct.textContent = total ? (100 * r[key][0] / total).toFixed(0) + '% matched' : ''; svg.appendChild(pct);
  });
  const yl = el('text', {x: 2, y: 12, fill: '#9c9c9c', 'font-size': 11}); yl.textContent = 'height'; svg.appendChild(yl);
}
function draw(){
  const withRt = document.getElementById('rt').checked, R = rows(withRt), sl = withRt ? [0,1,2,3,4] : [0,1,2,3];
  document.getElementById('legend').innerHTML = legendHTML(sl);
  chart(document.getElementById('b'), R, 'b', v => fmtB(Math.round(v)));
  chart(document.getElementById('c'), R, 'c', v => fmtN(Math.round(v)));
  let t = '<table><tr><th>Height</th><th>Functions</th><th>Bytes</th>' + sl.map(s => `<th>${ST_LABELS[s]} (bytes)</th>`).join('') + '<th>Matched by bytes</th></tr>';
  R.forEach((r, h) => { const tb = r.b.reduce((a, b) => a + b, 0), tc = r.c.reduce((a, b) => a + b, 0); if (!tc) return;
    t += `<tr><td>${h}</td><td>${fmtN(tc)}</td><td>${fmtN(tb)}</td>` + sl.map(s => `<td>${fmtN(r.b[s])}</td>`).join('') + `<td>${(100*r.b[0]/tb).toFixed(1)}%</td></tr>`; });
  document.getElementById('tbl').innerHTML = t + '</table>';
}
document.getElementById('rt').onchange = draw; draw(); addEventListener('resize', draw);
