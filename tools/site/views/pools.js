id('sub').textContent=`${fmtN(X.left)} bytes of code in ${fmtN(X.pools.reduce((a,p)=>a+p.n,0))} functions are not matched. Each function is in exactly one pool. A logged function goes by its latest row in the attempts log.`;
// rows: [label, bytes, functions, bytes in functions of 1 KB or more]
function hbars(svg,rows,left){
  svg.innerHTML='';const W=svg.parentElement.clientWidth-28,L=Math.min(left||300,W*.45),R=150,rh=26,T=6,H=T+rows.length*rh+24;svg.setAttribute('height',H);
  const tk=nice(Math.max(...rows.map(r=>r[1]))),m=tk[tk.length-1],w=v=>(W-L-R)*v/m;
  const gap=w(tk[1]);for(const[i,v]of tk.entries()){svg.appendChild(el('line',{x1:L+w(v),x2:L+w(v),y1:T,y2:H-20,stroke:v?'#303030':'#474747'}));if(gap>48||(i===tk.length-1&&w(v)>48)||!i)svg.appendChild(el('text',{x:L+w(v),y:H-6,fill:'#9c9c9c','font-size':11,'text-anchor':'middle'},fmtB(v)));}
  rows.forEach((r,i)=>{const y=T+i*rh,s=r[1]-(r[3]||0);const t=el('text',{x:L-8,y:y+17,fill:'#efefef','font-size':12,'text-anchor':'end'},r[0]);svg.appendChild(t);while(t.getComputedTextLength()>L-12&&t.textContent.length>6)t.textContent=t.textContent.replace(/…$/,'').slice(0,-1)+'…';
    if(s)svg.appendChild(el('rect',{x:L,y:y+6,width:Math.max(1,w(s)-(r[3]?2:0)),height:14,fill:BLUE,rx:2}));
    if(r[3])svg.appendChild(el('rect',{x:L+w(s),y:y+6,width:Math.max(1,w(r[3])),height:14,fill:ORANGE,rx:2}));
    svg.appendChild(el('text',{x:L+w(r[1])+7,y:y+17,fill:'#9c9c9c','font-size':11},`${fmtB(r[1])} · ${fmtN(r[2])}`));
    const z=el('rect',{x:0,y,width:W,height:rh,fill:'transparent'});hover(z,`<b>${r[0]}</b><br>${fmtN(r[1])} bytes in ${fmtN(r[2])} functions<br><span class="k">${(100*r[1]/X.left).toFixed(2)}% of the unmatched code`+(r[3]?`; ${fmtN(r[3])} bytes in functions of 1 KB or more`:'')+'</span>');svg.appendChild(z);});
}
const P=X.pools.map(p=>[p.pool,p.b,p.n,p.bigb]),by=n=>X.pools.find(p=>p.pool===n).subs.map(s=>[s[0][0].toUpperCase()+s[0].slice(1),s[2],s[1]]);
function draw(){hbars(id('a'),P);hbars(id('b'),P.filter(p=>p[0]!=='Not tried, no counterpart'));hbars(id('n'),by('Open near misses').slice(0,14),360);hbars(id('g'),by('Blocked by a compiler gap'),400);hbars(id('z'),X.sz.map(s=>[s[0],s[2],s[1],s[0]==='1 KB or more'?s[2]:0]),140);}
id('s').innerHTML='<table><tr><th>Function size</th><th>Functions matched</th><th>Bytes matched</th><th>Functions left</th><th>Bytes left</th><th>Matched by bytes</th></tr>'+X.sz.map(s=>`<tr><td>${s[0]}</td><td>${fmtN(s[3])}</td><td>${fmtN(s[4])}</td><td>${fmtN(s[5])}</td><td>${fmtN(s[6])}</td><td>${(100*s[4]/(s[4]+s[6])).toFixed(1)}%</td></tr>`).join('')+'</table>';
id('t').innerHTML='<table><tr><th>Pool</th><th>Bytes</th><th>Share</th><th>Functions</th><th>Of 1 KB or more</th></tr>'+X.pools.map(p=>`<tr><td><b>${p.pool}</b></td><td>${fmtN(p.b)}</td><td>${(100*p.b/X.left).toFixed(2)}%</td><td>${fmtN(p.n)}</td><td>${p.big}</td></tr>`+p.subs.map(s=>`<tr><td style="padding-left:22px">${s[0]}</td><td>${fmtN(s[2])}</td><td>${(100*s[2]/X.left).toFixed(2)}%</td><td>${fmtN(s[1])}</td><td></td></tr>`).join('')).join('')+'</table>';
draw();let rt;addEventListener('resize',()=>{clearTimeout(rt);rt=setTimeout(draw,120);});
