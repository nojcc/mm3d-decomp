// Shared by the progress and pools pages. X is the data object in data/work.js (tools/site/views.py).
const NS='http://www.w3.org/2000/svg', BLUE='#338ced', ORANGE='#e76624';
function el(t,a,txt){const e=document.createElementNS(NS,t);for(const k in a)e.setAttribute(k,a[k]);if(txt!==undefined)e.textContent=txt;return e;}
function fmtN(n){return Math.round(n).toLocaleString('en-US');}
function fmtB(b){return b>=1e6?(b/1e6).toFixed(2)+' MB':b>=1e3?(b/1e3).toFixed(b<1e4?1:0)+' kB':Math.round(b)+' B';}
const tip=document.createElement('div');tip.id='tip';document.body.appendChild(tip);
function showTip(h,x,y){tip.innerHTML=h;tip.style.display='block';const w=tip.offsetWidth,t=tip.offsetHeight;tip.style.left=Math.max(4,Math.min(x+14,innerWidth-w-8))+'px';tip.style.top=(y+14+t>innerHeight?y-t-10:y+14)+'px';}
function hideTip(){tip.style.display='none';}
function hover(e,h){e.addEventListener('mousemove',v=>showTip(h,v.clientX,v.clientY));e.addEventListener('mouseleave',hideTip);}
function nice(m){const p=10**Math.floor(Math.log10(m/4)),s=[1,2,2.5,5,10].find(k=>k*p*4>=m)*p;const o=[];for(let v=0;v<m+s*0.999;v+=s)o.push(v);return o;}
function id(n){return document.getElementById(n);}
