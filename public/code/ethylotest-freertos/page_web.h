// ============================================================================
//  Application smartphone (page web servie par l'ESP32)
//  Fonctionne dans le navigateur de n'importe quel téléphone (Android, iPhone)
// ============================================================================
#pragma once
#include <Arduino.h>

const char PAGE_WEB[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<meta name="theme-color" content="#0f172a">
<title>Éthylotest connecté</title>
<style>
:root{--bg:#0f172a;--carte:#1e293b;--bord:#334155;--txt:#e2e8f0;--doux:#94a3b8;
--vert:#22c55e;--rouge:#ef4444;--orange:#f59e0b;--bleu:#3b82f6}
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif;background:var(--bg);color:var(--txt);padding:16px;max-width:520px;margin:auto}
header{display:flex;justify-content:space-between;align-items:center;margin-bottom:14px}
h1{font-size:1.15rem}
.conn{font-size:.75rem;padding:4px 10px;border-radius:99px;background:var(--carte);border:1px solid var(--bord)}
.conn.ok{color:var(--vert)} .conn.ko{color:var(--rouge)}
.carte{background:var(--carte);border:1px solid var(--bord);border-radius:16px;padding:16px;margin-bottom:12px}
#statut{text-align:center;transition:background .3s}
#statut .titre{font-size:1.5rem;font-weight:700}
#statut .sous{color:var(--doux);margin-top:4px;font-size:.9rem}
#statut .cpt{font-size:2rem;font-weight:700;margin-top:6px;font-variant-numeric:tabular-nums}
.mesure{display:flex;justify-content:space-between;align-items:flex-end}
.val{font-size:2.6rem;font-weight:800;font-variant-numeric:tabular-nums}
.unite{color:var(--doux);font-size:.9rem}
.jauge{position:relative;height:14px;background:#0b1220;border-radius:99px;margin-top:12px;overflow:hidden}
.jauge i{position:absolute;left:0;top:0;bottom:0;background:var(--vert);border-radius:99px;transition:width .3s,background .3s}
.jauge b{position:absolute;top:-2px;bottom:-2px;width:2px;background:#fff}
.legende{display:flex;justify-content:space-between;color:var(--doux);font-size:.75rem;margin-top:6px}
button{width:100%;border:0;border-radius:12px;padding:15px;font-size:1rem;font-weight:700;color:#fff;cursor:pointer;margin-top:8px}
button:disabled{opacity:.35}
.b-test{background:var(--bleu)} .b-go{background:var(--vert)} .b-stop{background:var(--rouge)} .b-sec{background:#475569;font-size:.85rem;padding:10px}
.roue{display:flex;align-items:center;gap:16px}
.roue svg{width:84px;height:84px;flex-shrink:0}
#rotor{transform-origin:50px 50px}
.etiq{font-size:.8rem;color:var(--doux)}
input[type=range]{width:100%;margin-top:10px;accent-color:var(--bleu)}
.histo div{display:flex;justify-content:space-between;padding:8px 0;border-bottom:1px solid var(--bord);font-size:.9rem}
.histo div:last-child{border:0}
.p{color:var(--rouge);font-weight:700}.n{color:var(--vert);font-weight:700}
h2{font-size:.8rem;color:var(--doux);text-transform:uppercase;letter-spacing:.08em;margin-bottom:8px}
#alarme{position:fixed;inset:0;background:rgba(239,68,68,.92);display:none;flex-direction:column;justify-content:center;align-items:center;text-align:center;padding:24px;z-index:9;animation:clig .5s infinite alternate}
#alarme h3{font-size:2rem;margin:10px 0}
#alarme p{font-size:1.05rem}
@keyframes clig{from{background:rgba(239,68,68,.95)}to{background:rgba(127,29,29,.95)}}
#toast{position:fixed;left:50%;bottom:20px;transform:translateX(-50%);background:#020617;border:1px solid var(--bord);padding:10px 16px;border-radius:10px;font-size:.85rem;opacity:0;transition:opacity .3s;z-index:10}
footer{text-align:center;color:var(--doux);font-size:.7rem;margin-top:14px}
</style>
</head>
<body>
<header><h1>🍺 Éthylotest connecté</h1><span id="conn" class="conn ko">● Déconnecté</span></header>

<div id="statut" class="carte">
  <div class="titre" id="titre">Connexion…</div>
  <div class="sous" id="sous">Connectez-vous au Wi-Fi ETHYLO-CONNECT</div>
  <div class="cpt" id="cpt"></div>
</div>

<div class="carte">
  <h2>Taux d'alcool mesuré</h2>
  <div class="mesure">
    <div><span class="val" id="val">0.00</span> <span class="unite">mg/L d'air</span></div>
    <div class="unite">≈ <b id="gl">0.00</b> g/L sang</div>
  </div>
  <div class="jauge"><i id="barre"></i><b id="repere"></b></div>
  <div class="legende"><span>0</span><span id="txtSeuil">seuil</span><span>1.0 mg/L</span></div>
  <button class="b-test" id="btnTest">🌬️ Lancer le test (souffler 5 s)</button>
</div>

<div class="carte">
  <h2>Roue du véhicule</h2>
  <div class="roue">
    <svg viewBox="0 0 100 100">
      <g id="rotor">
        <circle cx="50" cy="50" r="44" fill="#111827" stroke="#64748b" stroke-width="6"/>
        <circle cx="50" cy="50" r="10" fill="#64748b"/>
        <g stroke="#64748b" stroke-width="5"><line x1="50" y1="12" x2="50" y2="88"/><line x1="12" y1="50" x2="88" y2="50"/><line x1="23" y1="23" x2="77" y2="77"/><line x1="77" y1="23" x2="23" y2="77"/></g>
      </g>
      <text id="cadenas" x="50" y="60" text-anchor="middle" font-size="30">🔒</text>
    </svg>
    <div style="flex:1">
      <div style="font-weight:700" id="etatRoue">Verrouillée</div>
      <div class="etiq" id="pwm">PWM 0 / 255</div>
      <input type="range" min="90" max="255" value="180" id="vitesse">
      <div class="etiq">Vitesse de consigne</div>
    </div>
  </div>
  <button class="b-go" id="btnMoteur">▶ Démarrer le véhicule</button>
</div>

<div class="carte histo">
  <h2>Historique des tests</h2>
  <div id="histo"><div><span class="etiq">Aucun test pour le moment</span></div></div>
</div>

<div class="carte">
  <h2>Maintenance</h2>
  <div class="etiq" id="diag">—</div>
  <button class="b-sec" id="btnCal">Recalibrer le capteur (en air propre)</button>
</div>

<footer>Prototype pédagogique – ne remplace pas un éthylomètre homologué</footer>

<div id="alarme">
  <div style="font-size:4rem">🚨</div>
  <h3>ALCOOL DÉTECTÉ</h3>
  <p id="alTxt">Démarrage bloqué</p>
  <p style="margin-top:12px;font-size:2.4rem;font-weight:800" id="alCpt"></p>
  <p style="margin-top:8px;opacity:.85">Ne prenez pas le volant.</p>
</div>
<div id="toast"></div>

<script>
const $=id=>document.getElementById(id);
let E=null, angle=0, audio=null, dernierEtat="", enLigne=false;

const TEXTES={
  PRECHAUFFE:["Préchauffage du capteur","Patientez, le MQ-3 chauffe","#78350f"],
  PRET:["Véhicule verrouillé","Lancez un test pour démarrer","#1e3a8a"],
  MESURE:["Soufflez maintenant !","Soufflez de façon continue dans le capteur","#1d4ed8"],
  AUTORISE:["Démarrage autorisé","Test négatif — bonne route","#14532d"],
  ALARME:["ALCOOL DÉTECTÉ","Véhicule bloqué","#7f1d1d"]
};

function toast(t){const e=$("toast");e.textContent=t;e.style.opacity=1;clearTimeout(e._t);e._t=setTimeout(()=>e.style.opacity=0,2500);}
function deverrouillerSon(){ if(!audio){ try{audio=new (window.AudioContext||window.webkitAudioContext)();}catch(e){} } if(audio&&audio.state==="suspended")audio.resume(); }
function bip(f,d){ if(!audio)return; const o=audio.createOscillator(),g=audio.createGain(); o.type="square";o.frequency.value=f; g.gain.value=.15; o.connect(g);g.connect(audio.destination); o.start(); o.stop(audio.currentTime+d); }
document.addEventListener("click",deverrouillerSon,{once:false});

async function post(url){
  try{ const r=await fetch(url,{method:"POST"}); const j=await r.json(); toast(j.message); }
  catch(e){ toast("Pas de connexion avec le boîtier"); }
  maj();
}

function mmss(s){ const m=Math.floor(s/60), r=s%60; return m? m+" min "+String(r).padStart(2,"0")+" s" : r+" s"; }

function afficher(e){
  const [t,s,c]=TEXTES[e.etat]||["?","",""];
  $("titre").textContent=t; $("sous").textContent=s; $("statut").style.background=c;
  $("cpt").textContent = e.reste ? (e.etat==="AUTORISE" ? "Valable encore "+mmss(e.reste) : mmss(e.reste)) : "";

  $("val").textContent=e.mgL.toFixed(2); $("gl").textContent=e.gL.toFixed(2);
  const max=1.0, pc=Math.min(100,e.mgL/max*100);
  $("barre").style.width=pc+"%";
  $("barre").style.background = e.mgL>=e.seuil ? "var(--rouge)" : (e.mgL>=e.seuil*.6 ? "var(--orange)" : "var(--vert)");
  $("repere").style.left=(e.seuil/max*100)+"%";
  $("txtSeuil").textContent="seuil "+e.seuil.toFixed(2);

  $("btnTest").disabled = !(e.etat==="PRET"||e.etat==="AUTORISE");
  $("btnTest").textContent = e.etat==="MESURE" ? "⏳ Mesure en cours…" : "🌬️ Lancer le test (souffler 5 s)";

  const b=$("btnMoteur");
  if(e.moteur){ b.className="b-stop"; b.textContent="■ Arrêter le véhicule"; b.disabled=false; }
  else{ b.className="b-go"; b.textContent="▶ Démarrer le véhicule"; b.disabled = e.etat!=="AUTORISE"; }

  $("etatRoue").textContent = e.verrou ? "Verrouillée (frein actif)" : (e.vitesse>0 ? (e.moteur?"En rotation":"Arrêt progressif…") : "Libre — prête à démarrer");
  $("cadenas").style.display = e.verrou ? "" : "none";
  $("pwm").textContent="PWM "+e.vitesse+" / 255";
  if(document.activeElement!==$("vitesse")) $("vitesse").value=e.consigne;

  const h=$("histo");
  h.innerHTML = e.histo.length ? e.histo.map(x=>{
    const ago=e.uptime-x.t; const quand= ago<60? "il y a "+ago+" s" : "il y a "+Math.floor(ago/60)+" min";
    return `<div><span>${quand}</span><span>${x.v.toFixed(2)} mg/L</span><span class="${x.p?"p":"n"}">${x.p?"POSITIF":"Négatif"}</span></div>`;
  }).join("") : '<div><span class="etiq">Aucun test pour le moment</span></div>';

  $("diag").textContent=`Tension capteur : ${e.tension.toFixed(2)} V · Calibré : ${e.calibre?"oui":"non"} · Tests positifs : ${e.positifs}`;
  $("btnCal").disabled = e.etat!=="PRET";

  // Alarme plein écran + son + vibration
  const al=e.etat==="ALARME";
  $("alarme").style.display = al ? "flex" : "none";
  if(al){ $("alCpt").textContent=mmss(e.reste); $("alTxt").textContent="Taux mesuré : "+e.dernier.toFixed(2)+" mg/L — démarrage bloqué"; }
  if(e.etat!==dernierEtat){
    if(e.etat==="AUTORISE" && dernierEtat==="MESURE"){ bip(880,.15); setTimeout(()=>bip(1320,.2),180); }
    if(al && navigator.vibrate) navigator.vibrate([400,200,400,200,400]);
    dernierEtat=e.etat;
  }
}

async function maj(){
  try{
    const r=await fetch("/api/etat",{cache:"no-store"}); E=await r.json();
    enLigne=true; $("conn").className="conn ok"; $("conn").textContent="● Connecté";
    afficher(E);
  }catch(err){
    enLigne=false; $("conn").className="conn ko"; $("conn").textContent="● Déconnecté";
  }
}

// sirène côté téléphone pendant l'alarme
setInterval(()=>{ if(E&&E.etat==="ALARME"){ bip(1000,.18); setTimeout(()=>bip(700,.18),220); } },600);

// animation de la roue proportionnelle au PWM
function anim(){ if(E&&E.vitesse>0){ angle=(angle+E.vitesse/18)%360; } $("rotor").setAttribute("transform","rotate("+angle+" 50 50)"); requestAnimationFrame(anim); }
anim();

$("btnTest").onclick=()=>{ deverrouillerSon(); post("/api/test"); };
$("btnMoteur").onclick=()=>post("/api/moteur?on="+(E&&E.moteur?"0":"1"));
$("vitesse").onchange=e=>post("/api/vitesse?v="+e.target.value);
$("btnCal").onclick=()=>{ if(confirm("Le capteur doit être en AIR PROPRE (personne ne souffle). Continuer ?")) post("/api/calibrer"); };

setInterval(maj,400); maj();
</script>
</body>
</html>)rawliteral";
