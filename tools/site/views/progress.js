const PT=X.pts.map(p=>[new Date(p[0]).getTime(),p[1],p[2],p[0]]);
const DAY=864e5,dayName=d=>new Date(d.slice(0,10)+'T00:00:00Z').toLocaleDateString('en-GB',{day:'numeric',month:'short',timeZone:'UTC'});
// The axis starts at midnight of the first day, in that commit's time zone.
const D0=X.pts[0][0].slice(0,10),START=new Date(D0+'T00:00:00'+X.pts[0][0].slice(19)).getTime();
function line(svg,k,unit){
  svg.innerHTML='';const W=svg.parentElement.clientWidth-28,H=260,L=64,R=96,T=14,B=28;svg.setAttribute('height',H);
  const t0=START,t1=Math.max(PT[PT.length-1][0],t0+DAY),tk=nice(Math.max(...PT.map(p=>p[k]))),m=tk[tk.length-1];
  const x=t=>L+(W-L-R)*(t-t0)/(t1-t0),y=v=>H-B-(H-T-B)*v/m;
  for(const v of tk){svg.appendChild(el('line',{x1:L,x2:W-R,y1:y(v),y2:y(v),stroke:v?'#303030':'#474747'}));svg.appendChild(el('text',{x:L-8,y:y(v)+4,fill:'#9c9c9c','font-size':11,'text-anchor':'end'},unit(v)));}
  const step=Math.ceil(70*(t1-t0)/(DAY*(W-L-R)));for(let t=t0,i=0;t<=t1;t+=step*DAY,i++)svg.appendChild(el('text',{x:x(t),y:H-8,fill:'#9c9c9c','font-size':11,'text-anchor':i?'middle':'start'},dayName(new Date(Date.parse(D0+'T00:00:00Z')+i*step*DAY).toISOString())));
  let p=`M${x(PT[0][0])},${y(PT[0][k])}`;for(let i=1;i<PT.length;i++)p+=`H${x(PT[i][0])}V${y(PT[i][k])}`;
  svg.appendChild(el('path',{d:p,fill:'none',stroke:BLUE,'stroke-width':2,'stroke-linejoin':'round'}));
  const e=PT[PT.length-1];svg.appendChild(el('circle',{cx:x(e[0]),cy:y(e[k]),r:4,fill:BLUE,stroke:'#191919','stroke-width':2}));svg.appendChild(el('text',{x:x(e[0])+9,y:y(e[k])+4,fill:'#efefef','font-size':12,'font-weight':600},fmtN(e[k])));
  const c=el('line',{y1:T,y2:H-B,stroke:'#9c9c9c',visibility:'hidden'}),o=el('circle',{r:4,fill:BLUE,stroke:'#efefef','stroke-width':1.5,visibility:'hidden'});svg.append(c,o);
  const h=el('rect',{x:L,y:T,width:W-L-R+20,height:H-T-B,fill:'transparent'});svg.appendChild(h);
  h.addEventListener('mousemove',v=>{const px=v.clientX-svg.getBoundingClientRect().left;let b=PT[0];for(const q of PT)if(Math.abs(x(q[0])-px)<=Math.abs(x(b[0])-px))b=q;
    for(const q of[c,o])q.setAttribute('visibility','visible');c.setAttribute('x1',x(b[0]));c.setAttribute('x2',x(b[0]));o.setAttribute('cx',x(b[0]));o.setAttribute('cy',y(b[k]));
    showTip(`<b>${b[3].replace('T',' ').slice(0,16)}</b><br>${fmtN(b[1])} bytes (${(100*b[1]/X.total).toFixed(2)}%)<br>${fmtN(b[2])} functions`,v.clientX,v.clientY);});
  h.addEventListener('mouseleave',()=>{hideTip();c.setAttribute('visibility','hidden');o.setAttribute('visibility','hidden');});
}
function tipDay(r){return `<b>${r[0]}</b><br>${fmtN(r[1])} bytes, ${fmtN(r[2])} functions<br><span class="k">${fmtN(r[3])} bytes in all</span>`;}
function bars(svg,k,unit){
  svg.innerHTML='';const W=svg.parentElement.clientWidth-28,H=220,L=64,R=12,T=20,B=28;svg.setAttribute('height',H);
  const A=X.days,tk=nice(Math.max(1,...A.map(r=>r[k]))),m=tk[tk.length-1],sw=(W-L-R)/A.length,bw=Math.min(34,sw*0.62),y=v=>H-B-(H-T-B)*v/m,every=Math.ceil(52/sw);
  for(const v of tk){svg.appendChild(el('line',{x1:L,x2:W-R,y1:y(v),y2:y(v),stroke:v?'#303030':'#474747'}));svg.appendChild(el('text',{x:L-8,y:y(v)+4,fill:'#9c9c9c','font-size':11,'text-anchor':'end'},unit(v)));}
  A.forEach((r,i)=>{const cx=L+sw*(i+.5),v=r[k];if((A.length-1-i)%every===0)svg.appendChild(el('text',{x:cx,y:H-9,fill:'#9c9c9c','font-size':11,'text-anchor':'middle'},dayName(r[0])));
    if(v>0){const h=Math.max(1.5,H-B-y(v)),q=Math.min(3,h,bw/2);svg.appendChild(el('path',{d:`M${cx-bw/2},${H-B}v${-(h-q)}q0,${-q} ${q},${-q}h${bw-2*q}q${q},0 ${q},${q}v${h-q}z`,fill:BLUE}));
      if(sw>44)svg.appendChild(el('text',{x:cx,y:y(v)-5,fill:'#efefef','font-size':11,'text-anchor':'middle'},fmtN(v)));}
    const z=el('rect',{x:L+sw*i,y:T,width:sw,height:H-T-B,fill:'transparent'});hover(z,tipDay(r));svg.appendChild(z);});
}
function draw(){line(id('cb'),1,fmtB);line(id('cf'),2,fmtN);bars(id('db'),1,fmtB);bars(id('df'),2,fmtN);}
id('t').innerHTML='<table><tr><th>Day</th><th>Bytes</th><th>Functions</th><th>Bytes in all</th><th>Functions in all</th><th>Of the game\'s code</th></tr>'+X.days.filter(r=>r[1]||r[2]).reverse().map(r=>`<tr><td>${r[0]}</td><td>${fmtN(r[1])}</td><td>${fmtN(r[2])}</td><td>${fmtN(r[3])}</td><td>${fmtN(r[4])}</td><td>${(100*r[3]/X.total).toFixed(2)}%</td></tr>`).join('')+'</table>';
draw();let rt;addEventListener('resize',()=>{clearTimeout(rt);rt=setTimeout(draw,120);});
