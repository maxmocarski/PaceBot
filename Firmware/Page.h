#pragma once
const char page[] PROGMEM=R"HTML(<!doctype html>
<html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>PaceBot • Track control</title>
<style>
*{box-sizing:border-box}body{margin:0 auto;max-width:540px;background:#10171b;color:#f4f6f6;font:16px system-ui;padding:20px 16px 50px}
header,.row,nav{display:flex;align-items:center;justify-content:space-between;gap:10px}
header{margin:4px 0 22px;font-size:23px;letter-spacing:-1px;font-weight:800}header i{color:#b6f680}
small,label,#link{color:#b2c1c8;font-size:13px;letter-spacing:.2px;font-weight:500}
section{padding:17px;background:#1d282e;border-radius:16px;margin:14px 0}
strong{display:block;font-size:24px;letter-spacing:-.7px;font-variant-numeric:tabular-nums}
#speed{font-size:52px;line-height:1.15;color:#b6f680}
button,input{border:0;border-radius:10px;background:#314047;color:white;font:600 16px system-ui;padding:14px 10px;min-height:48px;width:100%}
button{cursor:pointer}button:disabled{opacity:.42;cursor:default}
button.on,#go{background:#b6f680;color:#14221b}
#stop{background:#ff746c;color:#28110f;font-weight:800;margin-top:10px}
p{font-size:14px;color:#c4d0d5;line-height:1.55;margin:12px 0}#why{font-weight:650;color:white}
hr{border:0;border-top:1px solid #374349;margin:16px 0}
#lap{width:98px;text-align:center;font-size:23px}
table{width:100%;font-size:14px;text-align:right;border-collapse:collapse}td,th{padding:9px 3px;border-bottom:1px solid #344047}th:first-child,td:first-child{text-align:left}
</style>
<header><span><i>///</i> PaceBot</span><span id="link">Connecting…</span></header>
<section><div class="row"><div><label>Speed · m/s</label><strong id="speed">—</strong></div><div><label>Run · m</label><strong id="dist">—</strong></div></div>
<hr><div class="row"><div><label>Receiver</label><strong id="rx">—</strong></div><div><label>ESC output</label><strong id="out">—</strong></div></div>
<p id="checks"></p><div id="why" role="status">Waiting for car</div>
<button id="stop">STOP CONTROLLER</button><small id="warning">Monitor mode cannot stop a radio-controlled car.</small></section>
<nav><button class="on" id="runTab">Pace</button><button id="calTab">Calibration</button></nav>
<section id="run"><div class="row"><label for="lap">Seconds per 400 m</label><input type="number" id="lap" min="53" max="223" value="80"></div>
<p id="target"></p><div class="row"><button data-lap="60">60 s</button><button data-lap="80">80 s</button><button data-lap="100">100 s</button></div>
<hr><p id="range"></p><button id="go" disabled>Prepare one lap</button><p>Arm steering on the car first. Keep this page open. Once prepared, squeeze the radio trigger within 10 seconds and hold it to run. Release to request neutral.</p></section>
<section id="cal" hidden><label id="steady"></label>
<p>1. With the calibrated wheel stopped and the trigger released, record neutral.</p><button id="zero" disabled>Record neutral</button>
<p>2. Drive forward using the stock radio. Have a helper capture each steady speed, slowest first.</p><button id="point" disabled>Save steady speed</button>
<p id="saved"></p><table><thead><tr><th>Pulse</th><th>m/s</th><th>400 m</th></tr></thead><tbody id="rows"></tbody></table>
<p>Use at least two points. Only clear the table while stopped.</p><button id="clear" disabled>Clear calibration</button></section>
<script>
const el=id=>document.getElementById(id),demo=location.protocol==='file:';
let state, busy=false, owner=0, last=0;
function tabs(cal){
 el('cal').hidden=!cal;el('run').hidden=cal;
 el('calTab').classList.toggle('on',cal);el('runTab').classList.toggle('on',!cal)
}
el('calTab').onclick=()=>tabs(true);el('runTab').onclick=()=>tabs(false);
function pace(){
 const lap=Number(el('lap').value),v=400/lap,ok=Number.isInteger(lap)&&lap>=53&&lap<=223;
 el('target').textContent=ok?v.toFixed(2)+' m/s  ·  '+(v*2.23694).toFixed(2)+' mph':'Enter 53–223 whole seconds';
 const p=state?.points||[],inside=ok&&p.length>=2&&p[0][1]<=v&&v<=p[p.length-1][1];
 el('range').textContent=p.length<2?'Capture at least two speeds in Calibration.':inside?'Within measured range':'Outside measured range';
 el('go').disabled=demo||!inside||!state?.mode||!!state.phase||!state.armed||!state.wheel||!state.line||!state.steady||!state.rx||state.v>0
}
el('lap').oninput=pace;
document.querySelectorAll('[data-lap]').forEach(b=>b.onclick=()=>{if(!state?.phase){el('lap').value=b.dataset.lap;pace()}});
function render(s){
 state=s;last=Date.now();
 el('link').textContent=demo?'DEMO · simulated':s.mode?'Control mode':'Monitor only';
 el('warning').textContent=s.mode?'Neutral can coast. Release the trigger to stop drive.':'Monitor mode cannot stop a radio-controlled car.';
 el('speed').textContent=s.v.toFixed(2);el('dist').textContent=s.dist.toFixed(1);
 for(let k of ['rx','out'])el(k).textContent=s[k]?s[k]+' µs':'—';
 el('checks').textContent=[s.wheel?'Wheel calibrated':'Calibrate wheel',s.line?'Stripe visible':'No stripe',s.armed?'Armed':'Disarmed'].join(' · ');
 el('why').textContent=s.why;el('lap').disabled=!!s.phase;
 el('steady').textContent=s.steady?'Steady reading':'Waiting for steady signal';
 const locked=demo||s.mode||!s.wheel;
 el('zero').disabled=locked||!s.steady||s.v>0||!!s.points.length;
 el('point').disabled=locked||!s.steady||!s.zero||s.v<.3||s.points.length>=10;
 el('clear').disabled=locked||s.v>0||!s.zero;
 el('saved').textContent='Neutral '+(s.zero?s.zero+' µs':'unset')+' · '+s.points.length+'/10 points';
 el('rows').innerHTML=s.points.map(([u,v])=>'<tr><td>'+u+' µs</td><td>'+v.toFixed(2)+'</td><td>'+(400/v).toFixed(1)+' s</td></tr>').join('');
 pace()
}
async function send(op){
 if(demo)return;
 const response=await fetch('/do',{method:'POST',headers:{'X-PaceBot':'1'},body:new URLSearchParams({op,id:state?.id||0,lap:el('lap').value}),signal:AbortSignal.timeout(400)});
 if(!response.ok)throw Error()
}
function lost(){
 owner=0;state=null;el('link').textContent='Disconnected';el('why').textContent='Release radio trigger';
 for(let k of ['speed','rx','out','dist','checks','steady'])el(k).textContent='—';
 for(let k of ['go','point','zero','clear'])el(k).disabled=true
}
function stop(){owner=0;send('x').catch(lost)}
el('stop').onclick=stop;
el('go').onclick=()=>{owner=state.id;send('a').catch(lost)};
el('point').onclick=()=>send('p').catch(lost);
el('zero').onclick=()=>send('z').catch(lost);
el('clear').onclick=()=>{if(confirm('Erase all measured points and neutral?'))send('c').catch(lost)};
document.addEventListener('visibilitychange',()=>{if(document.hidden&&owner)stop()});
window.addEventListener('pagehide',()=>{if(owner)stop()});
async function poll(){
 if(busy||document.hidden)return;busy=true;
 try{
 const s=await (await fetch('/state',{cache:'no-store',signal:AbortSignal.timeout(400)})).json();
 render(s);if(s.id!==owner)owner=0;
 if(owner&&s.phase&&!document.hidden)await send('h')
 }catch(e){if(Date.now()-last>450)lost()}finally{busy=false}
}
if(demo){render({mode:0,phase:0,rx:1620,out:0,v:4.0,dist:0,wheel:1,line:1,armed:0,why:'Preview only • sample data',steady:1,zero:1500,points:[[1580,2.5],[1620,4],[1690,5.5]]});el('stop').disabled=true}
else{pace();poll();setInterval(poll,140)}
</script></html>)HTML";
