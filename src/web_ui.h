#pragma once
#include <Arduino.h>

static const char WEB_PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="cs">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#e4e8e6" media="(prefers-color-scheme:light)">
<meta name="theme-color" content="#15191a" media="(prefers-color-scheme:dark)">
<title>Digitronové hodiny</title>
<link rel="icon" href="/favicon.svg" type="image/svg+xml">
<link rel="icon" href="/favicon.ico" sizes="180x180" type="image/png">
<link rel="apple-touch-icon" href="/apple-touch-icon.png">
<link rel="manifest" href="/manifest.json">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="Hodiny">
<style>
/* Přístrojový panel: šedý lak, tmavé okno. Oranžová jen tam, kde něco svítí nebo je zapnuté. */
:root{color-scheme:light dark;
  --bg:#e4e8e6;--pan:#f1f4f2;--ink:#1b2120;--mut:#56625f;--line:#c6cecb;--fld:#fff;--glow:#c9480f;--ok:#1d6b4f;--bad:#b3261e;
  --win:#110e0c;--wire:#ffb27c;--dim:#8d7f76;--din:"DIN Alternate","Bahnschrift",system-ui,sans-serif}
@media(prefers-color-scheme:dark){:root{
  --bg:#15191a;--pan:#1c2122;--ink:#e7ebe9;--mut:#98a5a1;--line:#30383a;--fld:#111515;--glow:#ff8f4a;--ok:#7fcfae;--bad:#ff9a90;--win:#0b0908}}
*{box-sizing:border-box}
[hidden]{display:none!important}
html{-webkit-text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.45 system-ui,sans-serif;padding-bottom:calc(84px + env(safe-area-inset-bottom))}
header{display:flex;justify-content:space-between;align-items:baseline;gap:12px;max-width:640px;margin:auto;padding:18px 16px 12px}
#hostLbl{font:700 19px/1.2 var(--din);color:inherit;text-decoration:none;overflow-wrap:anywhere}
#topHost{color:var(--mut);font-size:13px;white-space:nowrap}
main{max-width:640px;margin:auto;padding:0 16px}
.page{scroll-margin-top:300px}
h1{font:700 30px/1.1 var(--din);margin:10px 0 18px}
h2{font:700 19px/1.2 var(--din);margin:34px 0 4px}
h1+h2,.page>h2:first-child{margin-top:0}
p{margin:0}
.h,.muted{color:var(--mut);font-size:14px;line-height:1.42;max-width:62ch}
.muted{margin:8px 0}
a{color:inherit;text-underline-offset:3px}

nav{position:fixed;inset:auto 0 0;z-index:3;display:flex;background:var(--pan);border-top:1px solid var(--line);padding:0 4px env(safe-area-inset-bottom)}
nav a{flex:1;min-width:0;display:flex;flex-direction:column;align-items:center;gap:3px;padding:9px 0 8px;font-size:11.5px;color:var(--mut);text-decoration:none;box-shadow:inset 0 2px transparent}
nav svg{width:22px;height:22px;fill:none;stroke:currentColor;stroke-width:1.6;stroke-linecap:round;stroke-linejoin:round}
nav a[aria-current]{color:var(--ink);font-weight:600;box-shadow:inset 0 2px var(--glow)}

/* okno přístroje – hodiny i průběhy signálů */
.win{background:var(--win);border-radius:6px;box-shadow:inset 0 0 0 1px #000,inset 0 2px 10px #000,0 1px 0 #fff2}
#clk{display:flex;justify-content:center;padding:clamp(24px,8vw,44px) 8px;--lit:1}
#clk svg{width:13.6%;max-width:76px;overflow:visible;fill:none;stroke-linecap:round;stroke-linejoin:round}
#clk svg:nth-child(odd):not(:first-child){margin-left:4%}
#clk .g{stroke:#fff;stroke-width:1;opacity:.028}
#clk .d{stroke:var(--wire);stroke-width:2.6;opacity:var(--lit);filter:drop-shadow(0 0 2px #ff7a2a) drop-shadow(0 0 8px #ff5c10) drop-shadow(0 0 20px #ff4d0066)}
#clk.off .d{visibility:hidden}
#dt{font:700 19px/1.2 var(--din);margin:14px 0 26px}
.scope{padding:12px 12px 10px;margin:12px 0 10px;color:var(--dim)}
.scope svg{display:block;width:100%;height:var(--sh,132px);overflow:hidden}
.scope text{fill:var(--dim);font:12px system-ui,sans-serif}
.scope .w{fill:none;stroke:var(--wire);stroke-width:1.6;stroke-linejoin:round;filter:drop-shadow(0 0 3px #ff6a1a)}
.scope .x{stroke:#4a3f38;stroke-width:1;fill:none}
.scope p{font-size:13px;color:#b9aba1;margin-top:8px;font-variant-numeric:tabular-nums}

/* řádky nastavení */
.r,.f{border-top:1px solid var(--line);padding:13px 0}
.r{display:flex;align-items:center;justify-content:space-between;gap:16px}
.r>:first-child{flex:1;min-width:0}
label,.lb{display:block}
.r label .h,.r .lb .h{display:block;margin-top:2px}
.fh{display:flex;justify-content:space-between;align-items:center;gap:12px}
.f .h{margin-top:4px}
.num{display:flex;align-items:center;gap:7px;color:var(--mut);font-size:14px}
.num i{font-style:normal;min-width:1.6em}
input,select,button,.btn{font:inherit;color:inherit}
input:not([type=range],[type=checkbox],[type=file]),select{background:var(--fld);border:1px solid var(--line);border-radius:5px;padding:9px 10px;min-height:44px;width:100%;min-width:0}
select{appearance:none;-webkit-appearance:none;padding-right:30px;text-overflow:ellipsis;background-image:linear-gradient(45deg,transparent 50%,var(--mut) 50%),linear-gradient(-45deg,transparent 50%,var(--mut) 50%);background-position:right 16px center,right 11px center;background-size:5px 5px;background-repeat:no-repeat}
.r select,.r input:not([type=checkbox]){width:auto;max-width:56%}
.num input{width:86px!important;text-align:right;font-variant-numeric:tabular-nums;color:var(--ink);font-size:16px}
input[type=file]{width:100%;margin:6px 0}
:focus-visible{outline:2px solid var(--glow);outline-offset:2px}
input[type=range]{appearance:none;-webkit-appearance:none;width:100%;height:36px;margin:2px 0 0;background:none;cursor:pointer;--p:0%}
input[type=range]::-webkit-slider-runnable-track{height:4px;border-radius:2px;background:linear-gradient(90deg,var(--glow) var(--p),var(--line) var(--p))}
input[type=range]::-moz-range-track{height:4px;border-radius:2px;background:linear-gradient(90deg,var(--glow) var(--p),var(--line) var(--p))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:24px;height:24px;margin-top:-10px;border-radius:50%;background:var(--pan);border:2px solid var(--ink)}
input[type=range]::-moz-range-thumb{width:20px;height:20px;border-radius:50%;background:var(--pan);border:2px solid var(--ink)}
.r input[type=checkbox]{appearance:none;-webkit-appearance:none;flex:none;width:50px;height:30px;margin:0;border-radius:15px;border:1.5px solid var(--mut);background:none;position:relative;cursor:pointer}
.r input[type=checkbox]:after{content:"";position:absolute;width:20px;height:20px;border-radius:50%;left:3.5px;top:3.5px;background:var(--mut);transition:transform .15s}
.r input[type=checkbox]:checked{background:var(--glow);border-color:var(--glow)}
.r input[type=checkbox]:checked:after{transform:translateX(20px);background:var(--pan)}
button,.btn{display:inline-block;min-height:44px;padding:10px 16px;border:1px solid var(--ink);border-radius:5px;background:none;font-weight:600;text-align:center;text-decoration:none;cursor:pointer}
.go{background:var(--ink);color:var(--bg)}
.danger{color:var(--bad);border-color:var(--bad)}
button:disabled{opacity:.45;cursor:default}
@media(hover:hover){button:not(:disabled):hover,.btn:hover{box-shadow:inset 0 0 0 1px currentColor}}
.row{display:flex;flex-wrap:wrap;gap:8px;margin:12px 0}
.row>button,.row>.btn{flex:1 1 auto}
.stack{display:grid;gap:12px;margin:12px 0}
.stack label{font-size:14px;color:var(--mut)}
.stack label input,.stack label select{margin-top:4px;color:var(--ink);font-size:16px}
.g2{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px}
.seg{display:flex;margin:12px 0;border:1px solid var(--ink);border-radius:5px;overflow:hidden}
.seg button{flex:1;border:0;border-radius:0;padding:10px 6px;font-weight:400}
.seg button+button{border-left:1px solid var(--line)}
.seg button[aria-pressed=true]{background:var(--ink);color:var(--bg);font-weight:600}
.chips{display:flex;flex-wrap:wrap;gap:6px;margin-top:4px}
.chips button{min-height:36px;padding:5px 11px;font-weight:400;font-size:14px;border-color:var(--line);font-variant-numeric:tabular-nums}
.chips button[aria-pressed=true]{border-color:var(--ink);font-weight:600}
dl{display:grid;grid-template-columns:auto 1fr;margin:0}
dt,dd{border-top:1px solid var(--line);padding:10px 0;margin:0}
dt{color:var(--mut);padding-right:18px}
dd{text-align:right;overflow-wrap:anywhere;font-variant-numeric:tabular-nums}
.bad{color:var(--bad)}.ok{color:var(--ok)}
details{border-top:1px solid var(--line)}
details:last-of-type{border-bottom:1px solid var(--line)}
summary{padding:14px 0;cursor:pointer;font-weight:600}
details[open]{padding-bottom:16px}
.net{display:flex;justify-content:space-between;gap:12px;width:100%;border:0;border-top:1px solid var(--line);border-radius:0;padding:12px 0;font-weight:400;text-align:left}
.net span:last-child{color:var(--mut);white-space:nowrap}
.info{background:var(--pan);border-radius:5px;padding:12px 14px;margin:12px 0}
.info small{color:var(--mut)}
.pins{display:flex;flex-wrap:wrap;gap:6px}
.pins label{display:flex;gap:6px;align-items:center;background:var(--pan);border-radius:5px;padding:8px 11px;color:inherit}
#omapTbl{width:100%;border-collapse:collapse;margin:10px 0;text-align:center}
#omapTbl th{font-weight:600;color:var(--mut);font-size:14px;padding-right:4px}
#omapTbl td{padding:2px}
#omapTbl input{padding:4px 1px;min-height:38px;text-align:center}
#outBtns{display:grid;grid-template-columns:repeat(8,1fr);gap:4px;margin:8px 0}
#outBtns button{padding:0;min-height:38px;font-size:14px;font-weight:400;border-color:var(--line)}
input.dup{border-color:var(--bad)!important;color:var(--bad)!important}
#toast{position:fixed;left:50%;bottom:calc(84px + env(safe-area-inset-bottom));transform:translateX(-50%);max-width:calc(100% - 32px);width:max-content;background:var(--ink);color:var(--bg);padding:11px 16px;border-radius:5px;opacity:0;pointer-events:none;transition:opacity .15s;z-index:5}
#toast.show{opacity:1}#toast.err{background:var(--bad);color:var(--pan)}
@media(min-width:900px){
  body{padding:0 0 60px 208px}
  header{max-width:none;position:fixed;left:0;top:0;width:208px;flex-direction:column;gap:2px;padding:30px 20px 0;z-index:4}
  nav{inset:0 auto 0 0;width:208px;flex-direction:column;border:0;border-right:1px solid var(--line);padding:104px 12px 0;gap:2px}
  nav a{flex:none;flex-direction:row;gap:12px;font-size:16px;padding:11px 10px;border-radius:5px}
  nav a[aria-current]{box-shadow:inset 3px 0 var(--glow);background:var(--bg);border-radius:0 5px 5px 0}
  main{padding-top:30px}
  #toast{bottom:24px}
}
@media(prefers-reduced-motion:reduce){*{transition:none!important}}
</style>
</head>
<body>
<header><a id="hostLbl" href="#prehled">Hodiny</a><span id="topHost"></span></header>
<nav aria-label="Stránky">
<a href="#prehled"><svg viewBox="0 0 24 24"><rect x="3" y="6" width="18" height="12" rx="1.5"/><path d="M8 9.5v5M12 9.5v5M16 9.5v5"/></svg>Přehled</a>
<a href="#cas"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="8.5"/><path d="M12 7v5l3.5 2"/></svg>Čas</a>
<a href="#displej"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="3.6"/><path d="M12 3v2.2M12 18.8V21M3 12h2.2M18.8 12H21M5.6 5.6l1.6 1.6M16.8 16.8l1.6 1.6M5.6 18.4l1.6-1.6M16.8 7.2l1.6-1.6"/></svg>Displej</a>
<a href="#signaly"><svg viewBox="0 0 24 24"><path d="M2.5 17H6V7h5v10h5V7h5.5"/></svg>Signály</a>
<a href="#wifi"><svg viewBox="0 0 24 24"><path d="M3 9.5a13 13 0 0 1 18 0M6.2 13a8.4 8.4 0 0 1 11.6 0M9.3 16.3a4 4 0 0 1 5.4 0"/><circle cx="12" cy="19" r=".6"/></svg>Wi-Fi</a>
<a href="#system"><svg viewBox="0 0 24 24"><path d="M4 7h9M18 7h2M4 17h2M11 17h9"/><circle cx="15.5" cy="7" r="2.3"/><circle cx="8.5" cy="17" r="2.3"/></svg>Systém</a>
</nav>

<main>
<section class="page" id="prehled" hidden>
  <div class="win off" id="clk" role="img" aria-label="Čas na hodinách"></div>
  <p id="dt">&nbsp;</p>
  <div class="f">
    <div class="fh"><label for="bright">Jas</label><b id="brightV"></b></div>
    <input type="range" min="0" max="100" id="bright">
    <p class="h" id="brightH"></p>
  </div>
  <dl id="sum"></dl>
</section>

<section class="page" id="cas" hidden>
  <h1>Čas</h1>
  <div class="r"><label for="tzSel">Časové pásmo</label><select id="tzSel"></select></div>
  <div id="tzCustomWrap" class="stack" hidden>
    <label>Pásmo jako POSIX řetězec<input type="text" id="tzCustom" autocapitalize="off" spellcheck="false" placeholder="CET-1CEST,M3.5.0,M10.5.0/3"></label>
    <button id="bTz">Uložit pásmo</button>
  </div>
  <div class="r"><label for="ntpint">Srovnat z internetu každých</label>
    <select id="ntpint" data-k>
      <option value="60">1 hodinu</option><option value="180">3 hodiny</option><option value="360">6 hodin</option>
      <option value="720">12 hodin</option><option value="1440">24 hodin</option>
    </select></div>
  <div class="row">
    <button class="go" id="bNtp">Srovnat z internetu teď</button>
    <button id="bBrowser">Převzít čas z tohoto zařízení</button>
  </div>
  <details><summary>Servery NTP</summary>
    <div class="stack">
      <label>Server<input type="text" id="ntp1" list="ntpl" autocapitalize="off" spellcheck="false"></label>
      <label>Záložní server<input type="text" id="ntp2" list="ntpl" autocapitalize="off" spellcheck="false"></label>
      <button id="bSaveNtp">Uložit servery</button>
    </div>
    <datalist id="ntpl">
      <option value="cz.pool.ntp.org"><option value="tik.cesnet.cz"><option value="tak.cesnet.cz">
      <option value="ntp.nic.cz"><option value="time.cloudflare.com"><option value="time.google.com"><option value="pool.ntp.org">
    </datalist>
  </details>
  <details><summary>Nastavit ručně</summary>
    <div class="stack">
      <label>Datum a čas<input type="datetime-local" id="manDt" step="1"></label>
      <button id="bManual">Nastavit čas</button>
    </div>
  </details>
  <details><summary>Záložní hodiny RTC</summary>
    <div class="r"><label for="rtcon">Modul DS3231 je osazený<span class="h">Platí po restartu. Bez něj hodiny po výpadku proudu čas neznají, dokud se nepřipojí k internetu. Uvolní se tím GPIO 8 a 9.</span></label><input type="checkbox" id="rtcon"></div>
  </details>
</section>

<section class="page" id="displej" hidden>
  <h1>Displej</h1>
  <div class="r"><label for="hidezero">Skrýt nulu na začátku<span class="h">7:05 místo 07:05</span></label><input type="checkbox" id="hidezero" data-k></div>
  <div class="r"><label for="showdate">Ukazovat datum<span class="h">Každou minutu ve třicáté sekundě</span></label><input type="checkbox" id="showdate" data-k></div>

  <h2>Noční režim</h2>
  <div class="r"><label for="nighton">Ztlumit na noc</label><input type="checkbox" id="nighton" data-k></div>
  <div id="nightBox">
    <div class="r"><label for="nfrom">Od</label><input type="time" id="nfrom" data-k></div>
    <div class="r"><label for="nto">Do</label><input type="time" id="nto" data-k></div>
    <div data-fld="nbright|Jas v noci|0|100|%"></div>
    <div class="r"><label for="nhvoff">Při 0 % vypnout vysoké napětí<span class="h">Šetří digitrony. Hloubkové čištění si ho na svou dobu zapne.</span></label><input type="checkbox" id="nhvoff" data-k></div>
  </div>

  <h2>Čištění katod</h2>
  <div class="r"><label for="clean">Protočit číslice</label>
    <select id="clean" data-k>
      <option value="0">nikdy</option><option value="1">každou minutu</option>
      <option value="2">každých 10 minut</option><option value="3">každou hodinu</option>
    </select></div>
  <div class="r"><label for="cleanfx">Efekt</label>
    <select id="cleanfx" data-k>
      <option value="10">náhodný</option>
      <option value="0">postupně zleva</option><option value="1">náhodné rozsvícení</option>
      <option value="2">hrací automat</option><option value="3">vlna</option><option value="4">sudé a liché</option>
      <option value="5">počítadlo</option><option value="6">šum</option><option value="7">rozpad</option>
      <option value="8">ze středu ven</option><option value="9">do středu</option>
    </select></div>
  <div class="row"><button id="bClean">Přehrát efekt</button></div>
  <div class="r"><label for="deepon">Hloubkové čištění každý den</label><input type="checkbox" id="deepon" data-k></div>
  <div id="deepBox">
    <div class="r"><label for="deeph">Začátek</label><span class="num"><input type="number" id="deeph" min="0" max="23" inputmode="numeric" data-k><i>h</i></span></div>
    <div class="r"><label for="deepm">Délka</label><span class="num"><input type="number" id="deepm" min="1" max="30" inputmode="numeric" data-k><i>min</i></span></div>
  </div>

  <h2>Ochrana digitronů</h2>
  <div class="r"><label for="maxbright">Strop jasu<span class="h">Kolik výkonu znamená 100 % na posuvníku. Při změně se posuvníky přepočítají, skutečný jas zůstane stejný.</span></label>
    <select id="maxbright">
      <option value="5">5 %</option><option value="10">10 %</option><option value="15">15 %</option><option value="20">20 %</option>
      <option value="30">30 %</option><option value="50">50 %</option><option value="70">70 %</option><option value="100">bez omezení</option>
    </select></div>
</section>

<section class="page" id="signaly" hidden>
  <h1>Signály</h1>
  <p class="muted">Všechno se projeví hned. Posouvej a sleduj digitrony.</p>

  <h2>Odesílání do driverů</h2>
  <div class="win scope" style="--sh:146px"><svg id="scTx" role="img" aria-label="Průběh signálů DIN, CLK a STR"></svg><p id="txInfo"></p></div>
  <div class="seg" id="txSeg"><button value="1,3,1">Rychle</button><button value="1,8,2">Běžně</button><button value="3,15,4">Pomalu</button><button value="10,50,10">Nejpomaleji</button></div>
  <div data-fld="srpulse|Pulz CLK|1|200|µs|Trhají se číslice nebo přeskakují? Prodluž ho. Musí pokrýt pomalou hranu tranzistorového převodníku.|1"></div>
  <div data-fld="srsetup|Data před CLK|0|50|µs"></div>
  <div data-fld="srhold|Data po CLK|0|50|µs"></div>
  <div data-fld="srstr|Pulz STR|0|200|µs|HV5222 podle datasheetu při STR rozsvítí všechny číslice naráz. Zkus 0, tedy nepulzovat.|1"></div>
  <div class="r"><label for="srblank">Zhasnout během přenosu<span class="h">Skryje probliknutí, než bity dojdou na své místo.</span></label><input type="checkbox" id="srblank" data-k></div>
  <div data-fld="srwait|Pauza po zhasnutí|0|1000|µs||1"></div>
  <div class="r"><label for="srrefr">Obnova snímku<span class="h">Opraví číslici, kterou rozhodilo rušení.</span></label>
    <select id="srrefr" data-k>
      <option value="0">jen při změně</option><option value="100">10× za s</option><option value="250">4× za s</option><option value="500">2× za s</option>
      <option value="1000">1× za s</option><option value="2000">po 2 s</option><option value="5000">po 5 s</option><option value="10000">po 10 s</option><option value="60000">po minutě</option>
    </select></div>
  <div class="r"><label for="srrep">Poslat každý snímek</label>
    <select id="srrep" data-k><option value="1">1×</option><option value="2">2×</option><option value="3">3×</option></select></div>
  <div class="row"><button id="bTxDef">Vrátit výchozí přenos</button></div>

  <h2>Spínání jasu</h2>
  <div class="win scope" style="--sh:92px"><svg id="scPwm" role="img" aria-label="Průběh spínání digitronů"></svg><p id="pwmInfo"></p></div>
  <div class="seg" id="dimSeg"><button value="0">Přes OE driverů</button><button value="1">Přes VN zdroj</button></div>
  <p class="muted" id="hvNote">Pokusné: zdroj se zapíná a vypíná pinem SHDN.</p>
  <div id="oeBox"><div data-fld="pwmfreq|Frekvence|30|20000|Hz|Vyšší kmitočet neruší oko ani kameru, ale pulzy jsou kratší a digitrony při nízkém jasu nemusí zapálit.|1|100,200,300,500,1000,2000,5000,10000,20000"></div></div>
  <div id="hvBox"><div data-fld="hvfreq|Frekvence VN zdroje|50|5000|Hz||1|50,100,200,300,500,1000,2000"></div></div>
  <div data-fld="minon|Nejkratší rozsvícení|0|1000|µs|Když při nízkém jasu některá číslice nezapálí. Strop jasu nikdy nepřekročí. 0 = neomezovat.|1"></div>
  <div class="row"><button id="bPwmDef">Vrátit výchozí spínání</button></div>
</section>

<section class="page" id="wifi" hidden>
  <h1>Wi-Fi</h1>
  <p class="muted" id="wifiState"></p>
  <div class="row"><button id="bScan">Vyhledat sítě</button></div>
  <div id="nets"></div>
  <div class="stack">
    <label>Název sítě<input type="text" id="ssid" autocapitalize="off" spellcheck="false"></label>
    <label>Heslo<input type="password" id="pass" autocomplete="off"></label>
    <button class="go" id="bWifi">Připojit a restartovat</button>
  </div>
  <details><summary>Název v síti</summary>
    <div class="stack"><label>Hodiny najdeš na <span id="hostEx">hodiny</span>.local<input type="text" id="host" autocapitalize="off" spellcheck="false"></label>
    <button id="bNet">Uložit název</button></div>
    <p class="muted">Platí po restartu.</p>
  </details>
  <details><summary>Vysílací výkon</summary>
    <div class="r"><label for="txpow">Výkon<span class="h">Nižší často pomůže stabilitě a méně ruší displej.</span></label>
    <select id="txpow" data-k>
      <option value="34">8,5 dBm</option><option value="44">11 dBm</option><option value="52">13 dBm</option>
      <option value="60">15 dBm</option><option value="68">17 dBm</option><option value="78">19,5 dBm</option>
    </select></div>
  </details>
</section>

<section class="page" id="system" hidden>
  <h1>Systém</h1>
  <dl id="sys"></dl>
  <div class="row"><a href="/update" class="btn go">Aktualizovat firmware</a><a class="btn" href="#servis">Zapojení a test digitronů</a></div>
  <details id="bakBox"><summary>Záloha nastavení</summary>
    <p class="muted">Soubor s celým nastavením pro návrat nebo pro další hodiny. Hesla v něm nejsou.</p>
    <div class="row"><button id="bBak">Stáhnout zálohu</button></div>
    <div class="stack">
      <label>Obnovit ze souboru<input type="file" id="bakFile" accept=".json,application/json"></label>
      <div class="r"><label for="bakHost">Přepsat i název v síti</label><input type="checkbox" id="bakHost"></div>
      <button id="bRestore">Nahrát zálohu do hodin</button>
    </div>
  </details>
  <details><summary>Heslo pro aktualizace</summary>
    <div class="stack">
      <label>Uživatel<input type="text" id="otauser" autocapitalize="off" spellcheck="false"></label>
      <label>Heslo<input type="password" id="otapass" autocomplete="new-password"></label>
    </div>
    <p class="muted">Chrání stránku /update i nahrávání z PlatformIO.</p>
    <div class="row"><button id="bOta">Uložit heslo</button><button id="bOtaClr">Zrušit ochranu</button></div>
  </details>
  <details><summary>Restart a tovární nastavení</summary>
    <div class="row"><button id="bRestart">Restartovat</button><button class="danger" id="bFactory">Smazat všechna nastavení</button></div>
  </details>
</section>

<section class="page" id="servis" hidden>
  <h1>Zapojení a test</h1>
  <p class="muted">Jen pro stavbu a opravu. Teď: <span id="pinState"></span></p>
  <details id="testBox"><summary>Test digitronů</summary>
    <p class="muted">Číslice 0–9 na všech digitronech, nebo postupně jednotlivé výstupy driverů. Jas je při testu aspoň 30 %, sám skončí po 30 minutách.</p>
    <div class="row"><button id="bTDig">Všechny číslice</button><button id="bTOut">Výstupy driverů</button></div>
    <div id="testRun" hidden>
      <div class="info" id="testInfo"></div>
      <div class="row"><button id="bTPrev">Zpět</button><button id="bTPause">Pauza</button><button id="bTNext">Další</button></div>
      <div class="row"><button class="danger" id="bTStop">Ukončit test</button></div>
    </div>
  </details>
  <details id="pinBox"><summary>Piny ESP</summary>
    <div class="stack">
      <label>Drivery HV5222<select id="chain"><option value="0">paralelně, každý má svůj DIN</option><option value="1">do série, DOUT → DIN</option></select></label>
      <label id="chFirstWrap" hidden>První driver za ESP řídí<select id="chfirst"><option value="0">digitrony 1–3</option><option value="1">digitrony 4–6</option></select></label>
      <div class="g2">
        <label>CLK<select id="pclk"></select></label>
        <label>OE (jas)<select id="poe"></select></label>
        <label><span id="din1Lbl">DIN1 (digitrony 1–3)</span><select id="pdin1"></select></label>
        <label id="din2Wrap">DIN2 (digitrony 4–6)<select id="pdin2"></select></label>
        <label>STR<select id="pstr"></select></label>
        <label>STR aktivní v<select id="strhi"><option value="1">HIGH</option><option value="0">LOW</option></select></label>
        <label>VN zdroj<select id="ppwr"></select></label>
        <label>VN zapnutý při<select id="pwrhi"><option value="1">HIGH</option><option value="0">LOW</option></select></label>
      </div>
      <button class="go" id="bPins">Uložit zapojení</button>
    </div>
    <p class="muted">Projeví se ihned. Když do série ukazují digitrony 456123, přepni první driver.</p>
  </details>
  <details id="scanBox"><summary>Najít zapojení automaticky</summary>
    <p class="muted">Nejdřív výš zvol, jak jsou zapojené drivery. Hodiny zkoušejí piny jeden po druhém. Jakmile se na digitronech stane to, na co se stránka ptá, potvrď to. Odškrtni piny, na kterých je něco jiného.</p>
    <div class="pins" id="scanPins"></div>
    <div class="r" style="border:0"><label for="scanStep">Doba jednoho pokusu</label>
      <select id="scanStep"><option value="1500">1,5 s</option><option value="2500" selected>2,5 s</option><option value="4000">4 s</option><option value="6000">6 s</option></select></div>
    <div class="row"><button id="bScan1">Hledat vše</button><button id="bScan2">Jen OE</button><button id="bScan3">Jen STR</button></div>
    <div id="scanRun" hidden>
      <div class="info" id="scanInfo"></div>
      <div class="row"><button id="bSPrev">Zpět</button><button id="bSPause">Pauza</button><button id="bSNext">Další</button></div>
      <div class="row"><button class="go" id="bSOk">Použít</button><button id="bSNoOe" hidden>Uložit bez OE</button><button class="danger" id="bSStop">Ukončit hledání</button></div>
    </div>
  </details>
  <details id="omapBox"><summary>Mapování výstupů</summary>
    <p class="muted">Sloupec je digitron, řádek číslice, hodnota výstup driveru: 0–31 první, 32–63 druhý, prázdné = nezapojeno. Políčko po klepnutí svůj výstup rozsvítí. Červený výstup je použitý víckrát.</p>
    <table id="omapTbl"></table>
    <div class="stack">
      <div class="g2">
        <label>Dvojtečka HH:MM<input type="number" min="0" max="63" inputmode="numeric" id="col1" data-m="c1"></label>
        <label>Dvojtečka MM:SS<input type="number" min="0" max="63" inputmode="numeric" id="col2" data-m="c2"></label>
      </div>
      <label>Dvojtečky<select id="colmode"><option value="2">blikají</option><option value="1">svítí trvale</option><option value="0">vypnuté</option></select></label>
    </div>
    <div class="row"><button class="go" id="bOmap">Uložit mapování</button><button id="bOmapDef">Vyplnit výchozí</button></div>
    <p class="muted" id="outCur">Rozsvítit jeden výstup:</p>
    <div id="outBtns"></div>
    <div class="row"><button class="danger" id="bOutStop">Ukončit zkoušení</button></div>
  </details>
</section>
</main>
<div id="toast" role="status"></div>

<script>
const $=id=>document.getElementById(id), $$=(q,e=document)=>[...e.querySelectorAll(q)];
const esc=s=>String(s).replace(/[&<>"]/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;"}[c]));
const nf=(v,d=0)=>Number(v).toLocaleString("cs-CZ",{maximumFractionDigits:d});
const dur=us=>us<1&&us>0?nf(us*1000)+" ns":us>=1000?nf(us/1000,us<10000?2:1)+" ms":nf(us,us<100?1:0)+" µs";
const TZ=[
 ["Praha, Berlín, Paříž","CET-1CEST,M3.5.0,M10.5.0/3"],
 ["Londýn, Lisabon","GMT0BST,M3.5.0/1,M10.5.0"],
 ["Helsinky, Kyjev, Atény","EET-2EEST,M3.5.0/3,M10.5.0/4"],
 ["Moskva","MSK-3"],
 ["UTC","UTC0"],
 ["New York","EST5EDT,M3.2.0,M11.1.0"],
 ["Los Angeles","PST8PDT,M3.2.0,M11.1.0"],
 ["Vlastní",""]
];
const DAYS=["neděle","pondělí","úterý","středa","čtvrtek","pátek","sobota"];
const MONS=["ledna","února","března","dubna","května","června","července","srpna","září","října","listopadu","prosince"];
let cfg={}, st={}, tSync=0, tLocal=0;

function navigate(){
  const pages=$$(".page"), page=pages.find(p=>"#"+p.id===location.hash)||pages[0];
  pages.forEach(p=>p.hidden=p!==page);
  $$("nav a").forEach(a=>{
    if(a.hash==="#"+(page.id==="servis"?"system":page.id)) a.setAttribute("aria-current","page");
    else a.removeAttribute("aria-current");
  });
  window.scrollTo(0,0);
  drawSignals();
}

function toast(m,err){const t=$("toast");t.textContent=m;t.className="show"+(err?" err":"");clearTimeout(t._h);t._h=setTimeout(()=>t.className="",2600)}
async function post(url,data){
  const r=await fetch(url,{method:"POST",headers:{"Content-Type":"application/x-www-form-urlencoded"},body:new URLSearchParams(data||{})});
  const txt=await r.text();
  if(!r.ok) throw new Error(txt||("HTTP "+r.status));
  return txt;
}
async function act(btn,fn,okMsg){
  btn.disabled=true;
  try{await fn(); if(okMsg) toast(okMsg)}catch(e){toast(e.message||"Chyba sítě",true)}
  finally{btn.disabled=false}
}
const pad=n=>String(n).padStart(2,"0");
const m2t=m=>pad(Math.floor(m/60))+":"+pad(m%60);
const t2m=t=>{const [h,m]=(t||"0:0").split(":").map(Number);return h*60+m};
function ago(s){if(s<60)return "před chvílí";if(s<3600)return "před "+Math.floor(s/60)+" min";if(s<86400)return "před "+Math.floor(s/3600)+" h";return "před "+Math.floor(s/86400)+" d"}
function upt(s){const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return (d?d+" d ":"")+h+" h "+m+" min"}

// ---------- ukládání: každá změna hned, posuvníky nejvýš jednou za 180 ms ----------
let sT=0, sPend=null, sTimer=0;
function flush(){
  sTimer=0;
  if(!sPend) return;
  const d=sPend; sPend=null; sT=Date.now();
  return post("/api/config",d).catch(e=>{toast(e.message||"Chyba sítě",true);loadCfg().catch(()=>{})});
}
function live(d){                       // průběžně při posouvání
  Object.assign(cfg,d); sPend=Object.assign(sPend||{},d); drawSignals();
  if(!sTimer) sTimer=setTimeout(flush,Math.max(0,180-(Date.now()-sT)));
}
function save(d){                       // hotová změna
  live(d); clearTimeout(sTimer);
  const p=flush(); if(p) p.then(ok=>{if(ok!==undefined){toast("Uloženo");setTimeout(poll,250)}});
}

// ---------- číselné pole s posuvníkem ----------
const flds={};
const fill=r=>r.style.setProperty("--p",(r.value-r.min)/(r.max-r.min)*100+"%");
$$("[data-fld]").forEach(el=>{
  const [id,label,lo,hi,unit,hint,curve,chips]=el.dataset.fld.split("|"), a=+lo, b=+hi;
  el.className="f";
  el.innerHTML=`<div class="fh"><label for="${id}">${label}</label><span class="num"><input type="number" inputmode="numeric" id="${id}" min="${a}" max="${b}"><i>${unit}</i></span></div>`+
    `<input type="range" aria-label="${label}" min="${curve?0:a}" max="${curve?1000:b}">`+
    (chips?`<div class="chips">${chips.split(",").map(c=>`<button value="${c}">${c>=1000?nf(c/1000)+" kHz":c+" Hz"}</button>`).join("")}</div>`:"")+
    (hint?`<p class="h">${hint}</p>`:"");
  const n=$(id), r=el.querySelector("[type=range]");
  // jemně dole, hrubě nahoře: od nuly mocninou, jinak logaritmicky
  const to=v=>!curve?v:a?1000*Math.log(v/a)/Math.log(b/a):1000*Math.pow(v/b,1/2.2);
  const from=x=>{
    if(!curve) return +x;
    const v=a?a*Math.pow(b/a,x/1000):b*Math.pow(x/1000,2.2);
    const q=v>=100?Math.pow(10,Math.floor(Math.log10(v))-1):1;
    return Math.min(b,Math.max(a,Math.round(v/q)*q));
  };
  const show=v=>{r.value=to(v);fill(r);$$(".chips button",el).forEach(c=>c.setAttribute("aria-pressed",c.value==v))};
  flds[id]=v=>{n.value=v;show(v)};
  r.oninput=()=>{const v=from(r.value);n.value=v;show(v);live({[id]:v})};
  r.onchange=()=>save({[id]:+n.value});
  n.onchange=()=>{const v=Math.min(b,Math.max(a,Math.round(+n.value)));if(n.value===""||isNaN(v)){n.value=cfg[id];return}n.value=v;show(v);save({[id]:v})};
  $$(".chips button",el).forEach(c=>c.onclick=()=>{flds[id](+c.value);save({[id]:+c.value})});
});
$$("[data-k]").forEach(el=>el.onchange=()=>{
  if(el.type==="number"){
    if(el.value===""||isNaN(+el.value)){el.value=cfg[el.id];return}
    el.value=Math.min(+el.max,Math.max(+el.min,Math.round(+el.value)));
  }
  save({[el.id]:el.type==="checkbox"?+el.checked:el.type==="time"?t2m(el.value):+el.value});
  boxes();
});
function pick(sel,v){                   // vybere hodnotu, i když není v nabídce
  v=String(v); if(![...sel.options].some(o=>o.value===v)) sel.add(new Option(v,v)); sel.value=v;
}
function boxes(){
  $("nightBox").hidden=!+cfg.nighton; $("deepBox").hidden=!+cfg.deepon;
  $("srwait").closest(".f").hidden=!+cfg.srblank;
  const hv=+cfg.dimmode===1; $("oeBox").hidden=hv; $("hvBox").hidden=$("hvNote").hidden=!hv;
}

// ---------- číslice z drátu ----------
const WIRE=["M22 4C11 4 7 16 7 36s4 32 15 32 15-12 15-32S33 4 22 4Z","M22 4V68",
 "M8 20C8 10 14 4 22 4s14 6 14 15c0 8-4 13-10 21L7 68H37","M8 4H35L20 29c10 0 17 7 17 19S31 68 21 68 7 62 7 54",
 "M28 68V4L6 50H38","M34 4H12L9 32c3-3 7-5 12-5 10 0 16 8 16 20S31 68 21 68 8 63 7 55",
 "M30 4C16 16 7 32 7 48c0 12 6 20 15 20s15-8 15-19-6-18-14-18c-7 0-13 5-15 12","M7 4H37L18 68",
 "M22 4c-8 0-13 6-13 14s5 14 13 14 13-6 13-14S30 4 22 4ZM22 32C13 32 7 39 7 50s6 18 15 18 15-7 15-18S31 32 22 32Z",
 "M14 68C28 56 37 40 37 24 37 12 31 4 22 4S7 12 7 23s6 18 14 18c7 0 13-5 15-12"];
const clk=$("clk");
clk.innerHTML=Array(6).fill(`<svg viewBox="0 0 44 72"><path class="g" d="${WIRE.join("")}"/><path class="d"/></svg>`).join("");
const wires=$$(".d",clk);
let lastClk="";
function setClock(s){ // s = "HHMMSS" nebo null
  const v=s||"";
  if(v===lastClk) return; lastClk=v;
  clk.classList.toggle("off",!s);
  if(!s) return;
  wires.forEach((w,i)=>w.setAttribute("d",i===0&&v[0]==="0"&&+cfg.hidezero?"":WIRE[v[i]]));
  clk.setAttribute("aria-label","Na hodinách je "+v.slice(0,2)+":"+v.slice(2,4));
}

// ---------- stav ----------
let lastReply=-Infinity, drift=0;
function clockMs(now){
  const elapsed=now-tLocal;
  return tSync+elapsed+drift*Math.min(1,elapsed/2000);
}
function syncClock(next,start,end){
  if(start<=lastReply) return false;
  const rtt=end-start;
  const sample=next.epoch*1000+next.ms+rtt/2;
  const current=clockMs(end);
  const error=sample-current;
  // Zpožděná odpověď smí obnovit stav, ale nerozhodí běžící hodiny.
  if(!next.valid || !st.valid || end-lastReply>15000 ||
     (rtt<500 && Math.abs(error)>1000)){
    drift=0;
    tSync=sample;
    tLocal=end;
  }else if(rtt<500 && Math.abs(error)>rtt/2+20){
    tSync=current;
    tLocal=end;
    drift=Math.max(-100,Math.min(100,error));
  }
  st=next;
  lastReply=start;
  return true;
}
async function poll(){
  if(document.hidden) return;
  const start=performance.now();
  try{
    const response=await fetch("/api/status",{cache:"no-store"});
    if(!response.ok) throw Error();
    const next=await response.json();
    if(!st.host&&!location.hash&&next.ap&&!next.sta) location.replace("#wifi");
    if(syncClock(next,start,performance.now())){render();drawSignals()}
  }catch(e){
    if(performance.now()-lastReply>15000){st.valid=false;setClock(null);$("topHost").textContent="bez spojení"}
  }
}
function put(id,rows){                  // [název, hodnota, třída] → <dl>, překreslí jen při změně
  const h=rows.map(x=>`<dt>${x[0]}</dt><dd${x[2]?` class="${x[2]}"`:""}>${esc(x[1])}</dd>`).join(""), e=$(id);
  if(e._h!==h){e._h=h;e.innerHTML=h}
}
function render(){
  if(st.valid){
    const d=new Date(clockMs(performance.now())+st.utcoff*1000);
    setClock(st.bright?pad(d.getUTCHours())+pad(d.getUTCMinutes())+pad(d.getUTCSeconds()):null);
    clk.style.setProperty("--lit",(.6+.4*Math.pow(st.bright/100,.3)).toFixed(2));
    $("dt").textContent=DAYS[d.getUTCDay()]+" "+d.getUTCDate()+". "+MONS[d.getUTCMonth()]+" "+d.getUTCFullYear();
  }else{setClock(null);$("dt").textContent="Čas není nastavený"}
  const now=st.epoch, s=[];
  if(st.src==="ntp") s.push(["Čas","z internetu, "+ago(now-st.lastSync)]);
  else if(st.src==="manual") s.push(["Čas","nastavený ručně, "+ago(now-st.lastSync)]);
  else if(st.src==="rtc") s.push(["Čas","ze záložních hodin"+(st.lastNtp?", internet "+ago(now-st.lastNtp):"")]);
  else s.push(["Čas","odnikud, připoj Wi-Fi nebo ho nastav ručně","bad"]);
  if(st.valid) s.push(["Pásmo",st.zone==="CEST"?"letní čas":st.zone==="CET"?"zimní čas":st.zone+(st.dst?", letní":"")]);
  let w;
  if(st.sta) w=st.ssid+", "+st.rssi+" dBm";
  else if(st.ap) w="vlastní síť hodin „"+st.apSsid+"“";
  else w="nepřipojeno";
  s.push(["Wi-Fi",w,st.sta||st.ap?"":"bad"]);
  if("nighton" in cfg) s.push(["Noc",st.night?(st.hv?"právě ztlumeno":"právě zhasnuto, VN vypnuté"):+cfg.nighton?"ztlumí se "+m2t(cfg.nfrom)+"–"+m2t(cfg.nto):"bez ztlumení"]);
  if(st.hasRtc&&!st.rtc) s.push(["Záložní hodiny","modul neodpovídá","bad"]);
  if(st.deep) s.push(["Právě běží","hloubkové čištění"]);
  if(st.ota) s.push(["Právě běží","aktualizace firmwaru"]);
  put("sum",s);
  if(st.pwm) $("brightH").textContent=st.pwm.on?"Svítí "+dur(st.pwm.on)+" z každých "+dur(1e6/st.pwm.hz)+".":"Zhasnuto.";
  $("hostLbl").textContent=st.host; $("topHost").textContent=st.ver;
  $("wifiState").textContent="Teď: "+w+(st.sta?", adresa "+st.ip:st.ap?", adresa "+st.apIp:"");
  put("sys",[["Adresa",st.sta?st.ip:(st.ap?st.apIp:"–")],["Firmware",st.ver],["Sestaveno",st.build],["Běží",upt(st.uptime)],["Poslední restart",st.reset],
    ["Volná paměť",Math.round(st.heap/1024)+" kB, nejméně "+Math.round(st.heapMin/1024)+" kB"],
    ["Teplota v hodinách",st.hasRtc?(st.temp!==null?nf(st.temp,1)+" °C":"–"):"bez RTC neměřím"]]);
  renderScan();
}
setInterval(()=>{if(st.valid)render()},250);
setInterval(poll,2000);
document.addEventListener("visibilitychange",poll);

// ---------- průběhy signálů ----------
function svg(el,h,body){const w=Math.max(260,el.clientWidth);el.setAttribute("viewBox",`0 0 ${w} ${h}`);el.innerHTML=body(w)}
function drawSignals(){
  if($("signaly").hidden||!("srsetup" in cfg)) return;
  const S=+cfg.srsetup,P=+cfg.srpulse,H=+cfg.srhold,T=+cfg.srstr,bit=S+P+H, bits=+cfg.chain===1?64:32;
  svg($("scTx"),146,w=>{
    const x0=44, gap=26, room=w-x0-gap-10, show=T||bit*.6, k=room/(3*bit+show+bit*.25);
    let X=x0, din="", clkp="M"+x0+" 68", dims="";
    const lv=[1,0,1]; din="M"+x0+" 34";
    lv.forEach((b,i)=>{
      const y=b?34:16, a=X, c=X+S*k, d=c+P*k, e=d+H*k;
      din+=`L${a} ${y}`; din+=`H${e}`;
      clkp+=`H${c}V86H${d}V68H${e}`;
      if(i===1){
        dims+=`<path class="x" d="M${a} 96v12M${c} 96v12M${d} 96v12M${e} 96v12M${a} 102H${e}"/>`;
        dims+=`<text x="${(c+d)/2}" y="121" text-anchor="middle">${P} µs</text>`;
        if(S*k>26) dims+=`<text x="${(a+c)/2}" y="121" text-anchor="middle">${S}</text>`;
        if(H*k>26) dims+=`<text x="${(d+e)/2}" y="121" text-anchor="middle">${H}</text>`;
      }
      X=e;
    });
    const s0=X+gap+bit*.12*k, s1=s0+show*k, end=w-4;
    din+=`V34H${X+6}M${X+gap-6} 34H${end}`; clkp+=`H${X+6}M${X+gap-6} 68H${end}`;
    const str=`M${x0} 138H${X+6}M${X+gap-6} 138H${s0}`+(T?`V${122}H${s1}V138`:"")+`H${end}`;
    return `<text x="0" y="29">DIN</text><text x="0" y="81">CLK</text><text x="0" y="138">STR</text>`+
      `<text x="${X+gap/2}" y="72" text-anchor="middle">…</text>${dims}`+
      `<path class="w" d="${din}"/><path class="w" d="${clkp}"/><path class="w" d="${str}"/>`+
      `<text x="${T?Math.min(s1+5,end-44):s0}" y="${T?116:130}">${T?T+" µs":"bez pulzu"}</text>`;
  });
  const calc=(bits*bit+(T?T+2:0))*cfg.srrep+(+cfg.srblank?+cfg.srwait+2:0);
  $("txInfo").textContent=(st.tx&&st.tx.us?"Snímek "+bits+" bitů trvá "+dur(st.tx.us)+" (změřeno)":"Snímek "+bits+" bitů, výpočet "+dur(calc))+", CLK "+nf(1000/bit,1)+" kHz";
  const pre=[S,P,H].join(); $$("#txSeg button").forEach(b=>b.setAttribute("aria-pressed",b.value===pre));

  const hv=+cfg.dimmode===1, hz=+(hv?cfg.hvfreq:cfg.pwmfreq), per=1e6/hz;
  $$("#dimSeg button").forEach(b=>b.setAttribute("aria-pressed",+b.value===+cfg.dimmode));
  const pct=(st.bright??cfg.bright), cap=cfg.maxbright/100, on=pct?Math.max(pct/100*cap*per,Math.min(+cfg.minon,cap*per)):0;
  svg($("scPwm"),92,w=>{
    const k=(w-8)/(2.4*per); let d="M4 70", f="", x=4+.15*per*k;
    for(let i=0;i<3;i++){const e=Math.min(x+Math.max(on*k,on?1.5:0),w-2); if(x>w-2) break;
      if(on){d+=`H${x}V14H${e}V70`; f+=`<rect x="${x}" y="14" width="${e-x}" height="56" fill="#ff7a2a" opacity=".32"/>`}
      x+=per*k}
    const a=4+.15*per*k,b=a+per*k;
    return `${f}<path class="w" d="${d}H${w-4}"/><path class="x" d="M${a} 76v8M${b} 76v8M${a} 80H${b}"/><text x="${(a+b)/2}" y="66" text-anchor="middle">perioda ${dur(per)}</text>`;
  });
  $("pwmInfo").textContent=nf(hz)+" Hz, svítí "+dur(on)+" ("+nf(on/per*100,1)+" % času)"+(st.pwm?", krok "+dur(1e6/st.pwm.hz/Math.pow(2,st.pwm.bits)):"");
}
window.addEventListener("resize",drawSignals);
$("txSeg").onclick=e=>{if(!e.target.value)return;const [s,p,h]=e.target.value.split(",").map(Number);
  flds.srsetup(s);flds.srpulse(p);flds.srhold(h);save({srsetup:s,srpulse:p,srhold:h})};
$("dimSeg").onclick=e=>{if(!e.target.value)return;save({dimmode:+e.target.value});boxes()};
const DEF_TX={srsetup:1,srpulse:8,srhold:2,srstr:10,srwait:20,srrefr:1000,srrep:1,srblank:1}, DEF_PWM={dimmode:0,pwmfreq:1000,hvfreq:1000,minon:0};
const defs=d=>()=>{save(d);showCfg()};
$("bTxDef").onclick=defs(DEF_TX); $("bPwmDef").onclick=defs(DEF_PWM);

// ---------- konfigurace ----------
function fillTz(){
  const s=$("tzSel");s.innerHTML=TZ.map((z,i)=>`<option value="${i}">${z[0]}</option>`).join("");
  let i=TZ.findIndex(z=>z[1]===cfg.tz); if(i<0)i=TZ.length-1;
  s.value=i; $("tzCustom").value=cfg.tz; $("tzCustomWrap").hidden=i!==TZ.length-1;
}
$("tzSel").onchange=()=>{const i=+$("tzSel").value, own=i===TZ.length-1;$("tzCustomWrap").hidden=!own;if(!own)save({tz:TZ[i][1]})};
$("bTz").onclick=()=>save({tz:$("tzCustom").value.trim()});
function showCfg(){
  $$("[data-k]").forEach(e=>{const v=cfg[e.id]; if(v===undefined) return;
    if(e.type==="checkbox") e.checked=!!+v; else if(e.type==="time") e.value=m2t(v); else if(e.tagName==="SELECT") pick(e,v); else e.value=v});
  for(const id in flds) if(cfg[id]!==undefined) flds[id](cfg[id]);
  $("bright").value=cfg.bright; fill($("bright")); $("brightV").textContent=cfg.bright+" %";
  boxes(); drawSignals();
}
async function loadCfg(){
  cfg=await (await fetch("/api/config")).json();
  showCfg(); fillTz(); fillPins(); pick($("maxbright"),cfg.maxbright);
  $("ntp1").value=cfg.ntp1;$("ntp2").value=cfg.ntp2;
  $("ssid").value=cfg.ssid;$("pass").placeholder=cfg.passset?"beze změny":"";
  $("host").value=cfg.host;$("hostEx").textContent=cfg.host;
  $("otauser").value=cfg.otauser;$("otapass").placeholder=cfg.otapassset?"nastaveno, beze změny":"";
}
$("bright").oninput=e=>{const v=+e.target.value;fill(e.target);$("brightV").textContent=v+" %";live({bright:v})};
$("maxbright").onchange=e=>act(e.target,async()=>{await flush();await post("/api/config",{maxbright:e.target.value});await loadCfg()},"Uloženo, posuvníky přepočítané");
$("bSaveNtp").onclick=e=>act(e.target,()=>post("/api/config",{ntp1:$("ntp1").value,ntp2:$("ntp2").value}),"Uloženo");

$("bNtp").onclick=e=>act(e.target,async()=>{
  const before=st.lastNtp; await post("/api/ntpsync"); toast("Ptám se serveru…");
  for(let i=0;i<20;i++){await new Promise(r=>setTimeout(r,500)); await poll(); if(st.lastNtp!==before){toast("Čas srovnaný");return}}
  throw new Error("Server NTP neodpověděl");
});
$("bBrowser").onclick=e=>act(e.target,async()=>{await post("/api/settime",{ms:Date.now()});setTimeout(poll,300)},"Čas převzatý");
$("bManual").onclick=e=>act(e.target,async()=>{
  const v=$("manDt").value; if(!v) throw new Error("Zadej datum a čas");
  await post("/api/settime",{ms:new Date(v).getTime()}); setTimeout(poll,300);
},"Čas nastavený");
$("bClean").onclick=e=>act(e.target,()=>post("/api/clean",{fx:$("cleanfx").value}));

$("bScan").onclick=e=>act(e.target,async()=>{
  $("nets").innerHTML='<p class="muted">Hledám…</p>';
  for(let i=0;i<30;i++){
    const r=await (await fetch("/api/scan")).json();
    if(!r.running){
      $("nets").innerHTML=r.list.length?r.list.map(n=>`<button class="net" data-s="${encodeURIComponent(n.ssid)}"><span>${esc(n.ssid)}</span><span>${n.open?"bez hesla, ":""}${n.rssi} dBm</span></button>`).join(""):'<p class="muted">Žádnou síť nevidím.</p>';
      $$(".net").forEach(el=>el.onclick=()=>{$("ssid").value=decodeURIComponent(el.dataset.s);$("pass").value="";$("pass").placeholder="";$("pass").focus()});
      return;
    }
    await new Promise(r=>setTimeout(r,700));
  }
  throw new Error("Hledání trvá příliš dlouho");
});
$("bWifi").onclick=e=>act(e.target,async()=>{
  await post("/api/wifi",{ssid:$("ssid").value,pass:$("pass").value});
  toast("Uloženo, hodiny se restartují");
});
$("bNet").onclick=e=>act(e.target,()=>post("/api/config",{host:$("host").value.trim().toLowerCase()}),"Uloženo");
$("bOta").onclick=e=>act(e.target,async()=>{
  const d={otauser:$("otauser").value}; if($("otapass").value) d.otapass=$("otapass").value;
  if(d.otauser&&!d.otapass&&!cfg.otapassset) throw new Error("Zadej i heslo");
  await post("/api/config",d); await loadCfg(); $("otapass").value="";
},"Uloženo");
$("bOtaClr").onclick=e=>act(e.target,async()=>{await post("/api/config",{otaclear:1});await loadCfg()},"Ochrana zrušena");

// ---------- záloha ----------
const BAK_KEYS=["ntp1","ntp2","tz","ntpint","bright","hidezero","showdate","nighton","nfrom","nto","nbright","nhvoff",
  "clean","cleanfx","deepon","deeph","deepm","txpow","srpulse","srblank","srsetup","srhold","srstr","srrep","srwait","srrefr",
  "chain","chfirst","pclk","pdin1","pdin2","poe","pstr","strhi","ppwr","pwrhi","rtcon","pwmfreq","hvfreq","minon","dimmode",
  "maxbright","omap","col1","col2","colmode"];
$("bBak").onclick=e=>act(e.target,async()=>{
  const c=await (await fetch("/api/config")).json(), b={_typ:"hodiny6-zaloha",_fw:st.ver,_datum:new Date().toISOString(),host:c.host};
  BAK_KEYS.forEach(k=>{if(k in c)b[k]=c[k]});
  const a=document.createElement("a");
  a.href=URL.createObjectURL(new Blob([JSON.stringify(b,null,1)],{type:"application/json"}));
  a.download="hodiny-"+c.host+"-"+new Date().toISOString().slice(0,10)+".json"; a.click();
  setTimeout(()=>URL.revokeObjectURL(a.href),5000);
},"Záloha stažená");
$("bRestore").onclick=e=>act(e.target,async()=>{
  const f=$("bakFile").files[0]; if(!f) throw new Error("Vyber soubor se zálohou");
  let b; try{b=JSON.parse(await f.text())}catch(x){throw new Error("Tohle není platná záloha")}
  if(b._typ!=="hodiny6-zaloha") throw new Error("Tohle není záloha hodin");
  if(!confirm("Přepsat nastavení těchto hodin zálohou"+(b.host?" z „"+b.host+"“":"")+"?")) throw new Error("Nic se nezměnilo");
  const d={}; BAK_KEYS.forEach(k=>{if(k in b)d[k]=Array.isArray(b[k])?b[k].join(","):(typeof b[k]==="boolean"?+b[k]:b[k])});
  if($("bakHost").checked&&b.host) d.host=b.host;
  await post("/api/config",d); await loadCfg(); setTimeout(poll,300);
},"Záloha nahraná");
$("bRestart").onclick=e=>{if(confirm("Restartovat hodiny?"))act(e.target,()=>post("/api/restart"),"Restartuji")};
$("bFactory").onclick=e=>{if(confirm("Smazat všechna nastavení včetně Wi-Fi? Hodiny pak naběhnou s vlastní otevřenou sítí „hodiny“."))act(e.target,()=>post("/api/factory"),"Mažu a restartuji")};

// ---------- zapojení desky ----------
function chainUi(){
  const ser=$("chain").value==="1";
  $("din2Wrap").hidden=ser;$("chFirstWrap").hidden=!ser;
  $("din1Lbl").textContent=ser?"DIN":"DIN1 (digitrony 1–3)";
}
function fillPins(){
  const g=cfg.gpios||[], opt=g.map(x=>`<option value="${x}">GPIO ${x}</option>`).join("");
  ["pclk","pdin1","pdin2"].forEach(id=>$(id).innerHTML=opt);
  $("poe").innerHTML=$("pstr").innerHTML=$("ppwr").innerHTML='<option value="-1">nezapojeno</option>'+opt;
  $("pclk").value=cfg.pclk;$("pdin1").value=cfg.pdin1;$("pdin2").value=cfg.pdin2;$("poe").value=cfg.poe;
  $("pstr").value=cfg.pstr;$("ppwr").value=cfg.ppwr;$("pwrhi").value=cfg.pwrhi?"1":"0";$("strhi").value=cfg.strhi?"1":"0";$("rtcon").checked=cfg.rtcon;
  $("chain").value=cfg.chain;$("chfirst").value=cfg.chfirst;chainUi();
  $("col1").value=cfg.col1>=0?cfg.col1:"";$("col2").value=cfg.col2>=0?cfg.col2:"";$("colmode").value=cfg.colmode??2;
  if(cfg.omap) fillOmap(cfg.omap);
  const ser=cfg.chain===1;
  $("pinState").textContent=(ser?"do série, ":"paralelně, ")+"CLK "+cfg.pclk+", DIN "+cfg.pdin1+(ser?"":" a "+cfg.pdin2)+", OE "+(cfg.poe<0?"–":cfg.poe)+(cfg.pstr<0?"":", STR "+cfg.pstr)+", VN "+(cfg.ppwr<0?"–":cfg.ppwr);
  if(!$("scanPins").children.length)
    $("scanPins").innerHTML=g.map(x=>`<label><input type="checkbox" value="${x}"${x===cfg.ppwr?"":" checked"}>${x}</label>`).join("");
}
$("chain").onchange=chainUi;

// ---------- mapování výstupů ----------
(function(){
  let h='<tr><th></th>'+[1,2,3,4,5,6].map(t=>`<th>${t}.</th>`).join("")+'</tr>';
  for(let d=0;d<10;d++){
    h+=`<tr><th>${d}</th>`;
    for(let t=0;t<6;t++) h+=`<td><input type="number" min="0" max="63" inputmode="numeric" id="om${t*10+d}" data-m="${t*10+d}" aria-label="Digitron ${t+1}, číslice ${d}"></td>`;
    h+='</tr>';
  }
  $("omapTbl").innerHTML=h;
  $("outBtns").innerHTML=[...Array(64).keys()].map(i=>`<button data-o="${i}">${i}</button>`).join("");
})();
const omapIn=k=>k==="c1"?$("col1"):k==="c2"?$("col2"):$("om"+k);
const inVal=el=>{const v=el.value.trim();return v===""?-1:Math.max(-1,Math.min(63,parseInt(v,10)))};
function readOmap(){return [...Array(60).keys()].map(k=>inVal(omapIn(k)))}
function markDup(){
  const keys=[...Array(60).keys(),"c1","c2"],m=keys.map(k=>inVal(omapIn(k))),cnt={};
  m.forEach(v=>{if(v>=0)cnt[v]=(cnt[v]||0)+1});
  m.forEach((v,i)=>omapIn(keys[i]).classList.toggle("dup",v>=0&&cnt[v]>1));
}
function fillOmap(m){m.forEach((v,k)=>omapIn(k).value=v<0?"":v);markDup()}
function showOut(o){
  if(o<0||o>63||isNaN(o)) return;
  $("outCur").textContent="Svítí výstup "+o+(o<32?", první driver":", druhý driver, bit "+(o-32));
  post("/api/test",{cmd:"out",idx:o}).catch(x=>toast(x.message,true));
}
["omapTbl","col1","col2"].forEach(id=>{
  $(id).addEventListener("focusin",e=>{if(e.target.dataset.m)showOut(parseInt(e.target.value,10))});
  $(id).addEventListener("input",e=>{if(e.target.dataset.m){markDup();showOut(parseInt(e.target.value,10))}});
});
$("outBtns").onclick=e=>{const o=e.target.dataset.o;if(o!==undefined)showOut(+o)};
$("bOutStop").onclick=e=>act(e.target,()=>post("/api/test",{cmd:"stop"}).then(()=>$("outCur").textContent="Rozsvítit jeden výstup:"),"Zkoušení ukončené");
$("bOmapDef").onclick=()=>{const m=[];for(let t=0;t<6;t++)for(let d=0;d<10;d++)m.push(t<3?[21,11,0][t]+d:[63-d,43+d,32+d][t-3]);fillOmap(m)};
$("bOmap").onclick=e=>act(e.target,async()=>{
  const m=readOmap(), c1=inVal($("col1")), c2=inVal($("col2"));
  await post("/api/config",{omap:m.join(","),col1:c1,col2:c2,colmode:$("colmode").value});
  cfg.omap=m; cfg.col1=c1; cfg.col2=c2; cfg.colmode=+$("colmode").value;
},"Mapování uložené");
$("bPins").onclick=e=>act(e.target,async()=>{
  const ser=$("chain").value==="1", v=["pclk","pdin1"].concat(ser?[]:["pdin2"]).map(id=>$(id).value);
  ["poe","pstr","ppwr"].forEach(id=>{if($(id).value!=="-1") v.push($(id).value)});
  if(new Set(v).size!==v.length) throw new Error("Každý signál musí mít jiný pin");
  await post("/api/config",{chain:$("chain").value,chfirst:$("chfirst").value,pclk:$("pclk").value,pdin1:$("pdin1").value,pdin2:$("pdin2").value,poe:$("poe").value,pstr:$("pstr").value,ppwr:$("ppwr").value,pwrhi:$("pwrhi").value,strhi:$("strhi").value});
  await loadCfg();
},"Zapojení uložené");
// pořadí driverů v sérii se dá přepnout i během hledání
$("chfirst").onchange=()=>post("/api/config",{chfirst:$("chfirst").value}).then(()=>{cfg.chfirst=+$("chfirst").value;toast("Uloženo")}).catch(x=>toast(x.message,true));

const scanPost=(cmd,extra)=>post("/api/pinscan",Object.assign({cmd},extra||{})).then(()=>setTimeout(poll,250));
async function startScan(phase){
  if($("chain").value!==String(cfg.chain)) await post("/api/config",{chain:$("chain").value}).then(loadCfg);
  const pins=$$("#scanPins input:checked").map(x=>x.value).join(",");
  await scanPost("start",{phase,pins,step:$("scanStep").value});
}
$("bScan1").onclick=e=>act(e.target,()=>startScan(1));
$("bScan2").onclick=e=>act(e.target,()=>startScan(4));
$("bScan3").onclick=e=>act(e.target,()=>startScan(5));
$("rtcon").onchange=e=>post("/api/config",{rtcon:+e.target.checked}).then(()=>toast("Uloženo, platí po restartu"))
  .catch(x=>{e.target.checked=!e.target.checked;toast(x.message,true)});
const shownIdx=()=>st.scan?st.scan.idx:-1;   // pokus, který uživatel právě vidí
$("bSPrev").onclick=e=>act(e.target,()=>scanPost("prev"));
$("bSNext").onclick=e=>act(e.target,()=>scanPost("next"));
$("bSPause").onclick=e=>act(e.target,()=>scanPost(st.scan.paused?"resume":"pause",{idx:shownIdx()}));
$("bSOk").onclick=e=>act(e.target,async()=>{
  const ph=st.scan.phase; await scanPost("ok",{idx:shownIdx()});
  if(ph>=4){await loadCfg();toast("Zapojení nalezené a uložené")}
});
$("bSNoOe").onclick=e=>act(e.target,async()=>{await scanPost("nooe");await loadCfg()},"Uloženo");
$("bSStop").onclick=e=>act(e.target,()=>scanPost("stop"),"Hledání ukončené");
let scanWas=0;
function renderScan(){
  const sc=st.scan||{phase:0}, on=sc.phase>0, ser=cfg.chain===1;
  $("scanRun").hidden=!on;$("bScan1").disabled=on;$("bScan2").disabled=on;$("bScan3").disabled=on;
  if(on){
    $("scanBox").open=true;
    const step=`${sc.idx+1} / ${sc.count}${sc.paused?", pauza":""}`;
    const known=[["CLK",sc.clk],[ser?"DIN":"DIN1",sc.din1],["DIN2",sc.din2],["OE",sc.oe]].filter((x,i)=>x[1]>=0&&i<sc.phase-1);
    const pre=known.map(x=>x[0]+" "+x[1]).join(", ")+(known.length?", ":"");
    const P=[null,
      [`zkouším <b>CLK ${sc.clk}</b>`,"Svítí nějaké číslice?","Svítí, CLK nalezen"],
      [`zkouším <b>${ser?"DIN":"DIN1"} ${sc.din1}</b>`,ser?"Ukazují digitrony 123456 (nebo 456123)?":"Ukazují digitrony vlevo 1 2 3?",ser?"Ukazuje, DIN nalezen":"Ukazuje 1 2 3, DIN1 nalezen"],
      [`zkouším <b>DIN2 ${sc.din2}</b>`,"Ukazují digitrony vpravo 4 5 6?","Ukazuje 4 5 6, DIN2 nalezen"],
      [`zkouším <b>OE ${sc.oe}</b>`,"Bliká displej?","Bliká, OE nalezeno"],
      [`zkouším <b>STR ${sc.str}</b>, aktivní ${sc.strhi?"HIGH":"LOW"}`,"Svítí 1 2 3 4 5 6 klidně, bez blikání?","Svítí klidně, STR nalezen"]][sc.phase]||["","",""];
    $("scanInfo").innerHTML=`${pre}${P[0]}<br><small>${step}. ${P[1]}</small>`;
    $("bSPause").textContent=sc.paused?"Pokračovat":"Pauza";
    $("bSOk").textContent=P[2];
    $("bSNoOe").hidden=sc.phase<4;
    $("bSNoOe").textContent=sc.phase===5?"Nenalezeno, uložit bez STR":"Nenalezeno, uložit bez OE";
  }else if(scanWas) loadCfg().catch(()=>{});
  scanWas=sc.phase;
  renderTest();
}

// ---------- test digitronů ----------
const testPost=(cmd)=>post("/api/test",{cmd}).then(()=>setTimeout(poll,200));
$("bTDig").onclick=e=>act(e.target,()=>testPost("digits"));
$("bTOut").onclick=e=>act(e.target,()=>testPost("outputs"));
$("bTPrev").onclick=e=>act(e.target,()=>testPost("prev"));
$("bTNext").onclick=e=>act(e.target,()=>testPost("next"));
$("bTPause").onclick=e=>act(e.target,()=>testPost(st.test.paused?"resume":"pause"));
$("bTStop").onclick=e=>act(e.target,()=>testPost("stop"),"Test ukončený");
function renderTest(){
  const t=st.test||{mode:0}, on=t.mode>0;
  $("testRun").hidden=!on;
  if(!on) return;
  $("testBox").open=true;
  let txt;
  if(t.mode===1) txt=`Všechny digitrony ukazují <b>${t.idx}</b>`;
  else{
    const exp=(cfg.omap||[]).flatMap((o,k)=>o===t.idx?[`digitron ${Math.floor(k/10)+1}, číslice ${k%10}`]:[]);
    txt=`Svítí <b>výstup ${t.idx}</b>, ${t.idx<32?"první":"druhý"} driver, HVOut${t.idx%32+1}<br><small>Podle mapování: ${exp.join(" a ")||"nepoužitý"}</small>`;
  }
  $("testInfo").innerHTML=txt+`<br><small>${t.idx+1} / ${t.mode===1?10:64}${t.paused?", pauza":""}</small>`;
  $("bTPause").textContent=t.paused?"Pokračovat":"Pauza";
}
setInterval(()=>{if((st.scan&&st.scan.phase)||(st.test&&st.test.mode))poll()},600);   // během hledání častěji

window.addEventListener("hashchange",navigate);
navigate();
loadCfg().catch(()=>toast("Nastavení se nepodařilo načíst",true));
poll();
</script>
</body>
</html>
)HTML";
