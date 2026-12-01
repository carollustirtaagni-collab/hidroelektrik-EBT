// Halaman web dashboard PLTA (semua inline, tidak butuh internet -> jalan di hotspot ESP32)
#pragma once
const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html><html lang="id"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0b1726"><title>PLTA Monitor</title>
<style>
:root{--bg:#0b1726;--card:#11233a;--card2:#1a3352;--tx:#e8f1fb;--mut:#8ba5c1;--line:#22405f;--v:#38bdf8;--i:#fbbf24;--p:#4ade80;--pu:#c084fc;--bad:#f87171}
*{box-sizing:border-box}html{-webkit-text-size-adjust:100%}
body{margin:0;font:15px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;background:var(--bg);background-image:radial-gradient(ellipse at 10% -20%,#1d4f7a 0,transparent 55%),radial-gradient(ellipse at 110% 10%,#123d4f 0,transparent 45%);background-attachment:fixed;color:var(--tx);min-height:100vh}
header{position:sticky;top:0;z-index:9;display:flex;align-items:center;gap:12px;padding:10px 20px;background:rgba(11,23,38,.88);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px);border-bottom:1px solid var(--line)}
.logo{width:38px;height:38px;border-radius:11px;background:linear-gradient(135deg,#38bdf8,#2563eb);display:grid;place-items:center;font-size:20px;flex:none}
header h1{font-size:1rem;margin:0;flex:1;line-height:1.25}header h1 small{display:block;color:var(--mut);font-weight:400;font-size:.75rem}
.st{display:flex;align-items:center;gap:7px;font-size:.78rem;color:var(--mut);white-space:nowrap}
.dot{width:9px;height:9px;border-radius:50%;background:var(--bad);flex:none}.dot.on{background:var(--p);animation:pl 1.6s infinite}
@keyframes pl{0%{box-shadow:0 0 0 0 rgba(74,222,128,.6)}100%{box-shadow:0 0 0 9px rgba(74,222,128,0)}}
nav{display:flex;gap:4px;padding:10px 20px 0;max-width:1150px;margin:0 auto;overflow-x:auto}
nav button{flex:none;border:0;background:none;color:var(--mut);padding:8px 14px;border-radius:999px;font:inherit;font-size:.88rem;cursor:pointer;display:flex;gap:7px;align-items:center;transition:.2s}
nav button:hover{color:var(--tx)}nav button.act{background:var(--card2);color:var(--tx)}nav i{font-style:normal;font-size:1.05rem}
main{max-width:1150px;margin:0 auto;padding:6px 20px 40px}
section{display:none}section.act{display:block;animation:fd .35s ease}@keyframes fd{from{transform:translateY(8px)}}
h2{font-size:1.25rem;margin:16px 0 4px}.lead{color:var(--mut);margin:0 0 14px;font-size:.9rem}
.grid{display:grid;gap:14px}.g3{grid-template-columns:repeat(3,1fr)}.g2{grid-template-columns:1fr 1fr}.g4{grid-template-columns:repeat(4,1fr)}.gs{grid-template-columns:1.45fr 1fr}
.mt{margin-top:14px}
.card{background:linear-gradient(180deg,var(--card),#0f1f34);border:1px solid var(--line);border-radius:16px;padding:16px;min-width:0}
.card h3{margin:0 0 10px;font-size:.95rem;display:flex;align-items:center;gap:8px;justify-content:space-between;flex-wrap:wrap}
.mut{color:var(--mut);font-size:.82rem}
.gauge{text-align:center}.gauge svg{width:100%;max-width:230px;display:block;margin:0 auto}
.gauge .trk{fill:none;stroke:#1f3a5a;stroke-width:10;stroke-linecap:round}
.gauge .val{fill:none;stroke:var(--c);stroke-width:10;stroke-linecap:round;stroke-dasharray:157;stroke-dashoffset:157;transition:stroke-dashoffset .6s ease;filter:drop-shadow(0 0 5px var(--c))}
.big{font-size:2.1rem;font-weight:700;margin-top:-34px;font-variant-numeric:tabular-nums}.big u{text-decoration:none;font-size:.95rem;color:var(--mut);margin-left:4px;font-weight:500}
.kv{display:flex;flex-direction:column}.kv b{font-size:1.1rem;font-variant-numeric:tabular-nums}
.btn{border:1px solid var(--line);background:var(--card2);color:var(--tx);padding:8px 13px;border-radius:10px;font:inherit;font-size:.85rem;cursor:pointer;transition:.15s}
.btn:hover{border-color:var(--v)}.btn.pri{background:linear-gradient(135deg,#0ea5e9,#2563eb);border-color:transparent}.btn.sm{padding:5px 10px;font-size:.78rem}
.seg{display:inline-flex;background:#0b1a2c;border-radius:10px;padding:3px;gap:2px;flex-wrap:wrap}
.seg button{border:0;background:none;color:var(--mut);padding:5px 11px;border-radius:8px;font:inherit;font-size:.8rem;cursor:pointer}.seg button.act{background:var(--card2);color:var(--tx)}
canvas{width:100%;height:230px;display:block}
.row{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
input,select{background:#0b1a2c;border:1px solid var(--line);color:var(--tx);border-radius:9px;padding:7px 10px;font:inherit;font-size:.85rem}input[type=number]{width:120px}
.tbl{overflow:auto;margin-top:10px;max-height:320px}
table{border-collapse:collapse;width:100%;font-size:.82rem;font-variant-numeric:tabular-nums}
th,td{padding:7px 9px;border-bottom:1px solid var(--line);text-align:right;white-space:nowrap}
th{color:var(--mut);font-weight:500;position:sticky;top:0;background:var(--card)}td:first-child,th:first-child{text-align:left}
.tl td,.tl th{text-align:left;white-space:normal}
.bar{height:8px;background:#0b1a2c;border-radius:9px;overflow:hidden;margin:10px 0 6px}.bar div{height:100%;width:0;background:linear-gradient(90deg,#38bdf8,#4ade80);transition:width .5s}
.ok{color:var(--p)}.no{color:var(--bad)}code{background:#0b1a2c;padding:1px 6px;border-radius:6px}
.scene{width:100%;max-width:760px;margin:0 auto;display:block}.pill{font-size:.75rem;padding:3px 10px;border-radius:999px;background:#3a1620;color:var(--bad);font-weight:500}.pill.on{background:#14361f;color:var(--p)}.scene text{fill:var(--mut);font-size:12px;text-anchor:middle}
.flow{stroke-dasharray:7 11;animation:fl linear infinite;animation-duration:var(--d,1s)}@keyframes fl{to{stroke-dashoffset:-36}}
.spin{transform-box:fill-box;transform-origin:center;animation:sp linear infinite;animation-duration:var(--d,1s)}@keyframes sp{to{transform:rotate(360deg)}}
.off{opacity:0}
label.sl{display:block;margin:12px 0 4px;font-size:.85rem}label.sl b{float:right;color:var(--v);font-variant-numeric:tabular-nums}
input[type=range]{width:100%;accent-color:#38bdf8;padding:0;border:0;background:none}
.formula{background:#0b1a2c;border-radius:12px;padding:12px;font-family:ui-monospace,Consolas,monospace;font-size:.8rem;overflow-x:auto;line-height:1.8}
.svgwrap{overflow-x:auto}
.blk rect{fill:var(--card2);stroke:var(--c);stroke-width:1.6;transition:.2s;cursor:pointer}
.blk:hover rect,.blk.sel rect{fill:#24466e;filter:drop-shadow(0 0 7px var(--c))}
.blk text{fill:var(--tx);font-size:13px;text-anchor:middle;pointer-events:none}.blk text.s{fill:var(--mut);font-size:11px}
.fc text{fill:var(--tx);font-size:12.5px;text-anchor:middle;dominant-baseline:middle}
.fc .sh{fill:var(--card2);stroke:#38bdf8;stroke-width:1.4}.fc .term{fill:#1e3a8a;stroke:#60a5fa}.fc .dec{fill:#3b2a0b;stroke:var(--i)}.fc .io{fill:#14361f;stroke:var(--p)}.fc .side{fill:#3a1620;stroke:var(--bad)}
.fc path.ln{fill:none;stroke:#7d9cbd;stroke-width:1.4}.fc text.lb{fill:var(--i);font-size:11px}
.legend{display:flex;gap:16px;flex-wrap:wrap;font-size:.8rem;color:var(--mut);margin-top:8px}
.legend span::before{content:"";display:inline-block;width:22px;height:3px;background:var(--c);vertical-align:middle;margin-right:6px;border-radius:2px}
.legend span.d::before{background:repeating-linear-gradient(90deg,var(--c) 0 5px,transparent 5px 9px)}
.comp{display:flex;flex-direction:column;gap:7px}
.ic{font-size:1.6rem;width:46px;height:46px;border-radius:12px;display:grid;place-items:center;background:#0b1a2c;flex:none}
.comp h4{margin:0;font-size:1rem}.comp ul{margin:0;padding-left:18px;color:var(--mut);font-size:.82rem}.comp p{margin:0;font-size:.87rem}
.tag{font-size:.7rem;padding:2px 8px;border-radius:999px;border:1px solid var(--c);color:var(--c)}
@media(max-width:900px){.g4{grid-template-columns:1fr 1fr}.g2,.gs{grid-template-columns:1fr}}
@media(max-width:720px){body{font-size:14px}
 nav{position:fixed;bottom:0;left:0;right:0;z-index:9;background:rgba(11,23,38,.97);border-top:1px solid var(--line);justify-content:space-around;padding:6px 2px calc(6px + env(safe-area-inset-bottom));margin:0;max-width:none}
 nav button{flex-direction:column;gap:1px;font-size:.64rem;padding:5px 6px;border-radius:10px}
 main{padding:4px 12px 96px}header{padding:9px 14px}
 .g3{gap:8px}.gauge{padding:10px 6px}.big{font-size:1.2rem;margin-top:-20px}.big u{display:block;margin:0;font-size:.7rem}.gauge .mut{font-size:.66rem}
 .st span{display:none}}
</style></head><body>
<header><div class="logo">💧</div><h1>Monitoring PLTA Mikrohidro<small>Flow Generator DB-268 · ESP32 · INA219 · LCD 16×2</small></h1><div class="st"><div class="dot" id="dot"></div><span id="net">menghubungkan…</span></div></header>
<nav id="nav"><button data-s="mon" class="act"><i>📊</i>Monitoring</button><button data-s="sim"><i>🧪</i>Simulasi</button><button data-s="blk"><i>🧩</i>Diagram Blok</button><button data-s="flo"><i>🔀</i>Flowchart</button><button data-s="kom"><i>🔧</i>Komponen</button></nav>
<main>
<!-- ================= MONITORING ================= -->
<section id="mon" class="act">
<h2>Mode Monitoring Real-time</h2><p class="lead">Data sensor INA219 pada jalur keluaran flow generator, diperbarui tiap 1 detik — nilai sama dengan tampilan LCD 16×2.</p>
<div class="grid g3" id="gauges"></div>
<div class="card mt"><h3>🌊 Animasi Kondisi Alat<span class="pill" id="mst">menunggu data…</span></h3><div id="scM"></div>
<div class="mut">Animasi bergerak otomatis bila V<sub>gen</sub> &gt; 0,3 V atau arus &gt; 1 mA (generator berputar). Kecepatan air &amp; turbin mengikuti tegangan, aliran listrik mengikuti arus, nyala LED mengikuti daya. LCD virtual = isi LCD asli.</div></div>
<div class="grid g4 mt">
<div class="card kv"><span class="mut">Uptime ESP32</span><b id="up">-</b></div>
<div class="card kv"><span class="mut">Energi terukur (sesi ini)</span><b id="en">0.00 mWh</b></div>
<div class="card kv"><span class="mut">Daya maks / rata-rata</span><b id="pm">-</b></div>
<div class="card kv"><span class="mut">Sinyal Wi-Fi · respons</span><b id="rs">-</b></div>
</div>
<div class="card mt"><h3>📈 Grafik 2,5 menit terakhir<span class="seg" id="ser"><button data-k="v" class="act">V</button><button data-k="i">mA</button><button data-k="p">mW</button></span></h3><canvas id="cv"></canvas></div>
<div class="grid g2 mt">
<div class="card"><h3>⏱ Uji Operasi Berbeban 10 Menit<button class="btn pri sm" id="tbtn">Mulai uji</button></h3>
<div class="mut">Mencatat data otomatis tiap 2 menit (menit 0–10) dan menghitung gangguan koneksi — bukti Tabel TR.2 no. 7.</div>
<div class="bar"><div id="tbar"></div></div><div class="mut" id="tinfo">Belum dimulai</div></div>
<div class="card"><h3>🎯 Kalibrasi INA219 vs Multimeter</h3>
<div class="row"><input type="number" step="0.01" id="mm" placeholder="V multimeter"><button class="btn sm pri" id="cbtn">Bandingkan</button><button class="btn sm" id="crst">Reset</button></div>
<div class="tbl"><table><thead><tr><th>Uji</th><th>V multimeter</th><th>V INA219</th><th>Error</th></tr></thead><tbody id="ctb"></tbody></table></div>
<div class="mut" id="cinfo" style="margin-top:8px">Target error tegangan ≤ 5% (Tabel TR.2 no. 4). Lakukan 3 kali.</div></div>
</div>
<div class="card mt"><h3>📝 Log Pengukuran<span class="row"><select id="lk"><option>Katup kecil</option><option>Katup sedang</option><option>Katup penuh</option><option>Tanpa beban</option><option>Beban 100 Ω</option><option>Beban 220 Ω</option><option>Beban LED</option><option>Lainnya</option></select><button class="btn sm pri" id="lbtn">Catat</button><button class="btn sm" id="csv">Unduh CSV</button><button class="btn sm" id="lclr">Hapus</button></span></h3>
<div class="tbl"><table><thead><tr><th>Waktu</th><th>Uptime</th><th>V (V)</th><th>I (mA)</th><th>P (mW)</th><th>Keterangan</th></tr></thead><tbody id="ltb"></tbody></table></div></div>
</section>
<!-- ================= SIMULASI ================= -->
<section id="sim">
<h2>Mode Simulasi</h2><p class="lead">Model sederhana untuk memahami pengaruh bukaan katup, head, dan beban terhadap daya. Tidak memakai data sensor.</p>
<div class="grid gs">
<div class="card"><div id="scS"></div>
<div class="grid g4 mt" id="simout"></div></div>
<div class="card"><h3>🎛 Parameter</h3>
<div class="row"><span class="mut">Preset katup:</span><span class="seg" id="pre"><button data-o="25">Kecil</button><button data-o="50" class="act">Sedang</button><button data-o="100">Penuh</button></span></div>
<label class="sl">Bukaan katup <b id="ko"></b></label><input type="range" id="so" min="0" max="100" value="50">
<label class="sl">Head / tekanan setara <b id="kh"></b></label><input type="range" id="sh" min="1" max="30" value="10">
<label class="sl">Efisiensi turbin-generator η <b id="ke"></b></label><input type="range" id="se" min="5" max="60" value="25">
<label class="sl">Tegangan set Step-Up <b id="ks"></b></label><input type="range" id="ss" min="5" max="24" step="0.5" value="12">
<label class="sl">Beban uji</label><span class="seg" id="sb"><button data-r="0">Tanpa beban</button><button data-r="100" class="act">100 Ω</button><button data-r="220">220 Ω</button><button data-r="led">LED</button></span>
<h3 class="mt">🧮 Perhitungan</h3><div class="formula" id="frm"></div>
</div></div>
<div class="card mt"><h3>📋 Perbandingan 3 bukaan katup (parameter saat ini)</h3><div class="tbl"><table><thead><tr><th>Bukaan</th><th>Q (L/min)</th><th>P hidrolik (W)</th><th>V<sub>gen</sub> tanpa beban (V)</th><th>V<sub>out</sub> (V)</th><th>P<sub>gen</sub> (mW)</th></tr></thead><tbody id="cmp"></tbody></table></div>
<p class="mut">Model: Q = bukaan × 6√h L/min, P<sub>hid</sub> = ρ·g·Q·h, V<sub>gen</sub> ≈ 0,9·Q (maks. 14 V), ambang Step-Up 2 V, efisiensi Step-Up 85%. Angka hanya ilustrasi — gunakan hasil pengukuran nyata untuk laporan.</p></div>
</section>
<!-- ================= DIAGRAM BLOK ================= -->
<section id="blk">
<h2>Diagram Blok Sistem</h2><p class="lead">Ketuk blok untuk melihat fungsinya. Sistem punya dua jalur daya terpisah: jalur ukur generator dan jalur catu baterai ESP32.</p>
<div class="card"><div class="svgwrap"><svg id="bd" viewBox="0 0 900 465" style="min-width:680px;width:100%"></svg></div>
<div class="legend"><span style="--c:#38bdf8">Aliran air</span><span style="--c:#fbbf24">Jalur ukur daya generator</span><span style="--c:#f87171">Jalur catu baterai</span><span class="d" style="--c:#c084fc">Data I2C / Wi-Fi</span></div>
<div id="info" class="card mt" style="background:#0b1a2c"></div></div>
<div class="card mt"><h3>🔌 Tabel Wiring</h3><div class="tbl" style="max-height:none"><table class="tl"><thead><tr><th>Komponen</th><th>Pin</th><th>Terhubung ke</th></tr></thead><tbody>
<tr><td>Flow Generator</td><td>(+) merah</td><td>INA219 VIN+</td></tr>
<tr><td>Flow Generator</td><td>(−) hitam</td><td>Step-Up IN− dan GND bersama</td></tr>
<tr><td>INA219</td><td>VIN−</td><td>Step-Up IN+</td></tr>
<tr><td>INA219</td><td>VCC / GND</td><td>ESP32 3V3 / GND</td></tr>
<tr><td>INA219 &amp; LCD</td><td>SDA / SCL</td><td>ESP32 GPIO21 / GPIO22</td></tr>
<tr><td>LCD I2C 16×2</td><td>VCC / GND</td><td>ESP32 VIN (5 V baterai) / GND</td></tr>
<tr><td>Step-Up</td><td>OUT+ / OUT−</td><td>Beban uji (100 Ω / 220 Ω / LED)</td></tr>
<tr><td>Baterai 3×AA / power bank</td><td>(+) / (−)</td><td>ESP32 VIN / GND</td></tr>
</tbody></table></div></div>
</section>
<!-- ================= FLOWCHART ================= -->
<section id="flo">
<h2>Flowchart Sistem</h2><p class="lead">Alur kerja program ESP32, halaman Web Monitoring, dan mode Simulasi.</p>
<span class="seg" id="fsel"><button data-f="0" class="act">Firmware ESP32</button><button data-f="1">Web Monitoring</button><button data-f="2">Simulasi</button></span>
<div class="card mt"><svg id="fc" class="fc" style="width:100%;max-width:540px;display:block;margin:auto"></svg></div>
</section>
<!-- ================= KOMPONEN ================= -->
<section id="kom">
<h2>Komponen &amp; Fungsinya</h2><p class="lead">Spesifikasi singkat, fungsi, dan koneksi tiap komponen prototipe PLTA.</p>
<div class="grid" id="cards" style="grid-template-columns:repeat(auto-fill,minmax(260px,1fr))"></div>
</section>
</main>
<script>
const $=id=>document.getElementById(id);
const SCENE=p=>`<svg class="scene" viewBox="0 0 640 300">
<defs><radialGradient id="${p}glow"><stop offset="0" stop-color="#fde047"/><stop offset="1" stop-color="#fde047" stop-opacity="0"/></radialGradient></defs>
<rect x="18" y="24" width="70" height="20" rx="6" fill="#64748b"/><rect x="38" y="10" width="30" height="14" rx="3" fill="#94a3b8"/><rect x="48" y="44" width="16" height="14" fill="#64748b"/><text x="125" y="40">Kran PAM</text>
<path d="M56 58C56 150 90 150 150 150L322 150" fill="none" stroke="#334155" stroke-width="14" stroke-linecap="round"/>
<path id="${p}w1" class="flow" d="M56 58C56 150 90 150 150 150L322 150" fill="none" stroke="#38bdf8" stroke-width="6" stroke-linecap="round"/>
<text x="110" y="185">Selang penstock</text><text id="${p}tq" x="272" y="122" style="fill:#38bdf8">Q</text>
<rect x="185" y="137" width="34" height="26" rx="5" fill="#b45309"/><line id="${p}vh" x1="202" y1="137" x2="202" y2="112" stroke="#f59e0b" stroke-width="5" stroke-linecap="round"/><text x="202" y="180">Katup</text>
<path d="M360 188V250" stroke="#334155" stroke-width="12"/><path id="${p}w2" class="flow" d="M360 188V262" stroke="#38bdf8" stroke-width="5"/>
<path d="M322 246H398L390 292H330Z" fill="#1e3a5f" stroke="#64748b"/><text x="360" y="284">ember</text>
<circle cx="360" cy="150" r="40" fill="#1e293b" stroke="#38bdf8" stroke-width="3"/>
<g id="${p}rot" class="spin"><path d="M360 116Q378 133 360 150Q342 167 360 184M326 150Q343 132 360 150Q377 168 394 150" fill="none" stroke="#93c5fd" stroke-width="6" stroke-linecap="round"/><circle cx="360" cy="150" r="7" fill="#93c5fd"/></g>
<text x="285" y="215">Flow Generator</text>
<path d="M360 110V55H420M500 55H530M575 70V122" fill="none" stroke="#fbbf24" stroke-width="3"/>
<path id="${p}e1" class="flow" d="M360 110V55H420M500 55H530M575 70V122" fill="none" stroke="#fef3c7" stroke-width="1.5"/>
<rect x="420" y="40" width="80" height="30" rx="6" fill="#1e3a8a"/><text x="460" y="59" style="fill:#e8f1fb">INA219</text>
<rect x="530" y="40" width="92" height="30" rx="6" fill="#7c2d12"/><text x="576" y="59" style="fill:#e8f1fb">Step-Up</text>
<circle id="${p}gl" cx="575" cy="140" r="42" fill="url(#${p}glow)" opacity="0"/><circle id="${p}led" cx="575" cy="140" r="15" fill="#475569" stroke="#94a3b8"/><text id="${p}lt" x="575" y="178">Beban</text>
<path d="M460 70V200M500 220H520" stroke="#c084fc" stroke-width="2" stroke-dasharray="4 4"/><text x="478" y="140" style="fill:#c084fc">I2C</text>
<rect x="420" y="200" width="80" height="40" rx="6" fill="#0f766e"/><text x="460" y="224" style="fill:#e8f1fb">ESP32</text>
<rect x="520" y="196" width="112" height="48" rx="5" fill="#14532d" stroke="#4ade80"/>
<text id="${p}l1" x="576" y="215" style="fill:#bbf7d0;font:11px ui-monospace,Consolas,monospace;white-space:pre">V:</text><text id="${p}l2" x="576" y="233" style="fill:#bbf7d0;font:11px ui-monospace,Consolas,monospace;white-space:pre">P:</text>
</svg>`;
$('scM').innerHTML=SCENE('m');$('scS').innerHTML=SCENE('s');
// o: w=durasi air, e=durasi arus, r=durasi turbin (0 = diam), vh=sudut katup, pl=daya LED (mW)
function scene(p,o){const a=(id,d)=>{const el=$(p+id);el.classList.toggle('off',!d);if(d)el.style.setProperty('--d',d.toFixed(2)+'s')};
 a('w1',o.w);a('w2',o.w);a('e1',o.e);
 const r=$(p+'rot');r.style.setProperty('--d',(o.r||1).toFixed(2)+'s');r.style.animationPlayState=o.r?'running':'paused';
 $(p+'vh').setAttribute('transform',`rotate(${o.vh} 202 137)`);$(p+'tq').textContent=o.tq;
 $(p+'gl').setAttribute('opacity',Math.min(1,o.pl/120).toFixed(2));$(p+'led').setAttribute('fill',o.pl>1?'#fde047':'#475569');
 $(p+'lt').textContent=o.lt;$(p+'l1').textContent=o.l1;$(p+'l2').textContent=o.l2}
const lcdTxt=(v,i,p,up)=>[`V:${v.toFixed(2).padStart(5)}V ${i.toFixed(1).padStart(5)}mA`,`P:${(p.toFixed(1)+'mW').padEnd(9)}${up}`];
function liveScene(ok){
 const on=ok&&(D.v>0.3||D.i>1),vq=Math.max(Math.round(D?D.v*2:0)/2,.5),iq=Math.max(Math.round(D?D.i/5:0)*5,5);
 const [l1,l2]=D?lcdTxt(D.v,D.i,D.p,String(Math.floor(D.up/60)%100).padStart(2,'0')+':'+String(D.up%60).padStart(2,'0')):['',''];
 scene('m',{w:on?Math.max(.15,3/vq):0,r:on?Math.max(.1,2/vq):0,e:ok&&D.i>1?Math.max(.15,60/iq):0,vh:on?90:0,tq:on?'aliran terdeteksi':'tidak ada aliran',pl:ok?D.p:0,lt:'Beban',l1,l2});
 const m=$('mst');m.className='pill'+(on?' on':'');m.textContent=!ok?'Koneksi terputus':on?'● Generator bekerja':'○ Generator diam';
}
function seg(id,fn){const el=$(id);el.querySelectorAll('button').forEach(b=>b.addEventListener('click',()=>{el.querySelectorAll('button').forEach(x=>x.classList.toggle('act',x===b));fn(b.dataset)}))}
document.querySelectorAll('#nav button').forEach(b=>b.onclick=()=>{document.querySelectorAll('#nav button').forEach(x=>x.classList.toggle('act',x===b));document.querySelectorAll('section').forEach(s=>s.classList.toggle('act',s.id===b.dataset.s));scrollTo(0,0);draw()});
const nice=x=>{const p=Math.pow(10,Math.floor(Math.log10(x)));return[1,2,5,10].map(m=>m*p).find(v=>v>=x)};
const upf=s=>{const h=Math.floor(s/3600),m=Math.floor(s/60)%60;return(h?h+':':'')+String(m).padStart(2,'0')+':'+String(s%60).padStart(2,'0')};

/* ---------- MONITORING ---------- */
const G=[{k:'v',n:'Tegangan V<sub>gen</sub>',u:'V',max:15,d:2,c:'#38bdf8'},{k:'i',n:'Arus I',u:'mA',max:500,d:1,c:'#fbbf24'},{k:'p',n:'Daya P = V × I',u:'mW',max:2000,d:1,c:'#4ade80'}];
$('gauges').innerHTML=G.map(g=>`<div class="card gauge" style="--c:${g.c}"><svg viewBox="0 0 120 68"><path class="trk" d="M10 62A50 50 0 0 1 110 62"/><path class="val" id="g${g.k}" d="M10 62A50 50 0 0 1 110 62"/></svg><div class="big"><span id="n${g.k}">-</span><u>${g.u}</u></div><div class="mut">${g.n}</div></div>`).join('');
let D=null,H=[],E=0,lastT=0,ser='v',pmax=0,psum=0,pn=0,T=null;
async function tick(){
 const t0=performance.now(),ac=new AbortController(),to=setTimeout(()=>ac.abort(),1500);
 try{
  D=await(await fetch('/data',{signal:ac.signal,cache:'no-store'})).json();
  const now=Date.now();if(lastT)E+=D.p*(now-lastT)/3.6e6;lastT=now;
  G.forEach(g=>{const x=D[g.k];if(x>g.max)g.max=nice(x);$('n'+g.k).textContent=x.toFixed(g.d);$('g'+g.k).style.strokeDashoffset=157*(1-Math.min(x/g.max,1))});
  pmax=Math.max(pmax,D.p);psum+=D.p;pn++;
  $('up').textContent=upf(D.up);$('en').textContent=E.toFixed(2)+' mWh';$('pm').textContent=pmax.toFixed(0)+' / '+(psum/pn).toFixed(0)+' mW';
  $('rs').textContent=(D.rssi?D.rssi+' dBm':'hotspot')+' · '+Math.round(performance.now()-t0)+' ms';
  $('dot').className='dot on';$('net').textContent=D.ina?'Online · '+D.net:'INA219 tidak terdeteksi!';
  liveScene(true);H.push({v:D.v,i:D.i,p:D.p});if(H.length>150)H.shift();draw();testStep();
 }catch(e){liveScene(false);if(T)T.fails++;$('dot').className='dot';$('net').textContent='Koneksi terputus…'}
 clearTimeout(to);setTimeout(tick,Math.max(100,1000-(performance.now()-t0)));
}
tick();
const cv=$('cv'),cx=cv.getContext('2d');seg('ser',d=>{ser=d.k;draw()});
function draw(){
 const w=cv.clientWidth,h=cv.clientHeight;if(!w)return;const r=devicePixelRatio||1;
 if(cv.width!==Math.round(w*r)){cv.width=w*r;cv.height=h*r}
 cx.setTransform(r,0,0,r,0,0);cx.clearRect(0,0,w,h);
 const g=G.find(g=>g.k===ser),vals=H.map(o=>o[ser]),mx=nice(Math.max(...vals,0.01)*1.1),L=46,B=22,T0=8,pw=w-L-10,ph=h-B-T0;
 cx.font='11px system-ui';cx.fillStyle='#8ba5c1';cx.strokeStyle='#22405f';cx.lineWidth=1;
 for(let k=0;k<=4;k++){const y=T0+ph*k/4;cx.beginPath();cx.moveTo(L,y);cx.lineTo(w-10,y);cx.stroke();cx.fillText((mx*(1-k/4)).toFixed(mx<10?2:mx<100?1:0),2,y+4)}
 cx.fillText('-150 s',L,h-5);cx.fillText(g.u,L+pw/2-6,h-5);cx.fillText('sekarang',w-60,h-5);
 if(vals.length<2)return;
 const X=j=>L+pw*(j+150-vals.length)/149,Y=v=>T0+ph*(1-v/mx);
 cx.beginPath();vals.forEach((v,j)=>j?cx.lineTo(X(j),Y(v)):cx.moveTo(X(j),Y(v)));cx.strokeStyle=g.c;cx.lineWidth=2;cx.stroke();
 cx.lineTo(X(vals.length-1),T0+ph);cx.lineTo(X(0),T0+ph);cx.closePath();
 const gr=cx.createLinearGradient(0,T0,0,T0+ph);gr.addColorStop(0,g.c+'55');gr.addColorStop(1,g.c+'00');cx.fillStyle=gr;cx.fill();
}
addEventListener('resize',draw);
$('tbtn').onclick=()=>{if(T){T=null;$('tbtn').textContent='Mulai uji';$('tinfo').textContent='Dihentikan';return}T={s:Date.now(),n:0,fails:0};$('tbtn').textContent='Hentikan';testStep()};
function testStep(){if(!T||!D)return;const el=(Date.now()-T.s)/1000;
 if(el>=T.n*120){addLog('Uji 10 menit – menit ke-'+T.n*2);T.n++}
 $('tbar').style.width=Math.min(el/6,100)+'%';
 $('tinfo').innerHTML=`Berjalan ${upf(Math.floor(el))} / 10:00 · ${T.n} catatan · gangguan koneksi: <b class="${T.fails?'no':'ok'}">${T.fails}</b>`;
 if(T.n>5){$('tinfo').innerHTML=`<b class="ok">Selesai ✓</b> 10 menit, 6 catatan, gangguan koneksi: <b class="${T.fails?'no':'ok'}">${T.fails}×</b>`;T=null;$('tbtn').textContent='Mulai uji'}}
let LOG=[];try{LOG=JSON.parse(localStorage.plta||'[]')}catch(e){}
function addLog(k){if(!D)return;LOG.push([new Date().toLocaleTimeString('id-ID'),upf(D.up),D.v.toFixed(3),D.i.toFixed(2),D.p.toFixed(2),k]);renderLog()}
function renderLog(){try{localStorage.plta=JSON.stringify(LOG)}catch(e){}
 $('ltb').innerHTML=LOG.length?LOG.map(r=>'<tr>'+r.map(c=>`<td>${c}</td>`).join('')+'</tr>').join(''):'<tr><td colspan="6" class="mut" style="text-align:center">Belum ada data</td></tr>'}
renderLog();
$('lbtn').onclick=()=>addLog($('lk').value);
$('lclr').onclick=()=>{if(confirm('Hapus semua log?')){LOG=[];renderLog()}};
$('csv').onclick=()=>{const s='﻿Waktu,Uptime,V (V),I (mA),P (mW),Keterangan\n'+LOG.map(r=>r.join(',')).join('\n'),a=document.createElement('a');a.href=URL.createObjectURL(new Blob([s],{type:'text/csv'}));a.download='log_plta.csv';a.click()};
let CAL=[];
$('cbtn').onclick=()=>{const mm=parseFloat($('mm').value);if(!D||!(mm>0)||!(D.v>0))return alert('Isi tegangan multimeter (V) dan pastikan generator menghasilkan tegangan.');CAL.push({mm,ina:D.v,e:Math.abs(D.v-mm)/mm*100});$('mm').value='';rc()};
$('crst').onclick=()=>{CAL=[];rc()};
function rc(){$('ctb').innerHTML=CAL.map((c,k)=>`<tr><td>${k+1}</td><td>${c.mm.toFixed(2)}</td><td>${c.ina.toFixed(3)}</td><td class="${c.e<=5?'ok':'no'}">${c.e.toFixed(2)}%</td></tr>`).join('');
 if(!CAL.length){$('cinfo').textContent='Target error tegangan ≤ 5% (Tabel TR.2 no. 4). Lakukan 3 kali.';return}
 const avg=CAL.reduce((a,c)=>a+c.e,0)/CAL.length,k=CAL.reduce((a,c)=>a+c.mm/c.ina,0)/CAL.length*(D.cv||1);
 $('cinfo').innerHTML=`Rata-rata error: <b class="${avg<=5?'ok':'no'}">${avg.toFixed(2)}% ${avg<=5?'✓ Tercapai':'✗ Belum tercapai'}</b> · saran di firmware: <code>CAL_V = ${k.toFixed(4)}</code>`}

/* ---------- SIMULASI ---------- */
const S={o:50,h:10,e:25,vs:12,r:100,led:false};
function model(o,h,e,vs,R){
 const Q=6*Math.sqrt(h)*o/100,Ph=1000*9.81*(Q/60000)*h,Pe=Ph*e/100,Voc=Math.min(14,0.9*Q);
 let Vg=Voc,Vo=0,Il=0,Ig=0;
 if(R&&Voc*0.85>=2)Vg=Voc*0.85;
 const act=Vg>=2;
 if(act){const Vt=Math.max(vs,Vg);if(!R)Vo=Vt;else{const Po=Math.min(Vt*Vt/R,Pe*0.85);Vo=Math.sqrt(Po*R);Il=Vo/R*1000;Ig=Po/0.85/Vg*1000}}
 return{Q,Ph,Pe,Voc,Vg,Vo,Il,Ig,Pg:Vg*Ig,act};
}
function sim(){
 const R=S.led?150:S.r,m=model(S.o,S.h,S.e,S.vs,R);
 $('ko').textContent=S.o+'%';$('kh').textContent=S.h+' m ≈ '+(S.h/10.2).toFixed(2)+' bar';$('ke').textContent=S.e+'%';$('ks').textContent=S.vs.toFixed(1)+' V';
 $('pre').querySelectorAll('button').forEach(b=>b.classList.toggle('act',+b.dataset.o===S.o));
 const st=!m.act?'<span class="no">Di bawah ambang 2 V</span>':m.Vo>=12?'<span class="ok">Aktif, ≥ 12 V ✓</span>':'<span class="no">Aktif, daya kurang</span>';
 $('simout').innerHTML=[['Debit Q',m.Q.toFixed(1)+' L/min'],['P hidrolik',m.Ph.toFixed(2)+' W'],['V<sub>gen</sub> (INA219)',m.Vg.toFixed(2)+' V'],['I<sub>gen</sub> (INA219)',m.Ig.toFixed(1)+' mA'],['P<sub>gen</sub> (INA219)',m.Pg.toFixed(0)+' mW'],['V<sub>out</sub> Step-Up',m.Vo.toFixed(2)+' V'],['I beban',m.Il.toFixed(1)+' mA'],['Status Step-Up',st]].map(([k,v])=>`<div class="card kv"><span class="mut">${k}</span><b>${v}</b></div>`).join('');
 const q=(m.Q/60000).toExponential(2);
 $('frm').innerHTML=`Q = ${S.o}% × 6√${S.h} = <b>${m.Q.toFixed(2)} L/min</b> = ${q} m³/s<br>P<sub>hid</sub> = ρ·g·Q·h = 1000 × 9,81 × ${q} × ${S.h} = <b>${m.Ph.toFixed(2)} W</b><br>P<sub>el</sub> = η·P<sub>hid</sub> = ${S.e}% × ${m.Ph.toFixed(2)} = <b>${m.Pe.toFixed(2)} W</b><br>V<sub>gen</sub> ≈ 0,9 × Q${m.Vg<m.Voc?' × 0,85 (berbeban)':''} = <b>${m.Vg.toFixed(2)} V</b><br>P<sub>gen</sub> = V × I = ${m.Vg.toFixed(2)} × ${m.Ig.toFixed(1)} mA = <b>${m.Pg.toFixed(0)} mW</b>`;
 $('cmp').innerHTML=[['Kecil',25],['Sedang',50],['Penuh',100]].map(([n,o])=>{const x=model(o,S.h,S.e,S.vs,R);return`<tr><td>${n} (${o}%)</td><td>${x.Q.toFixed(1)}</td><td>${x.Ph.toFixed(2)}</td><td>${x.Voc.toFixed(2)}</td><td>${x.Vo.toFixed(2)}</td><td>${x.Pg.toFixed(0)}</td></tr>`}).join('');
 const [l1,l2]=lcdTxt(m.Vg,m.Ig,m.Pg,'SIM');
 scene('s',{w:m.Q?6/m.Q:0,e:m.Ig?Math.max(.15,60/m.Ig):0,r:m.Q?Math.max(.1,4/m.Q):0,vh:S.o*.9,tq:'Q = '+m.Q.toFixed(1)+' L/min',pl:m.Vo*m.Il,lt:S.led?'LED':R?R+' Ω':'tanpa beban',l1,l2});
}
[['so','o'],['sh','h'],['se','e'],['ss','vs']].forEach(([id,k])=>$(id).addEventListener('input',()=>{S[k]=+$(id).value;sim()}));
seg('pre',d=>{S.o=+d.o;$('so').value=S.o;sim()});
seg('sb',d=>{S.led=d.r==='led';S.r=S.led?0:+d.r;sim()});
sim();

/* ---------- KOMPONEN (dipakai juga oleh diagram blok) ---------- */
const C={air:'#38bdf8',ukur:'#fbbf24',catu:'#f87171',data:'#c084fc'};
const K=[
 {id:'pam',ic:'🚰',n:'Kran Air PAM',g:'air',sp:['Satu-satunya titik suplai air','Tekanan jaringan ±1–3 bar (setara head 10–30 m)'],f:'Menyediakan debit dan tekanan air yang memutar turbin. Head efektif berasal dari tekanan/ketinggian sumber terhadap generator.',w:'Ujung kran → selang penstock'},
 {id:'selang',ic:'〰️',n:'Selang PVC (Penstock)',g:'air',sp:['Selang PVC fleksibel','Langsung ke inlet, tanpa bak penampung','Sambungan diberi silicone sealant'],f:'Menyalurkan air bertekanan dari kran ke inlet flow generator dengan kebocoran minimum.',w:'Kran PAM → katup → inlet generator'},
 {id:'katup',ic:'🔧',n:'Katup Pengatur Debit',g:'air',sp:['Ball valve / keran pengatur','Variasi bukaan kecil – sedang – penuh'],f:'Mengatur debit Q. Debit lebih besar → putaran turbin lebih cepat → tegangan generator naik.',w:'Dipasang di jalur selang masuk'},
 {id:'gen',ic:'⚙️',n:'Flow Generator SEA DB-268',g:'ukur',sp:['Micro hydro turbine 12 V DC','Keluaran DC fluktuatif, naik sesuai debit','Target V_gen 1,5–12 V tanpa beban'],f:'Mengubah energi kinetik dan tekanan aliran air menjadi energi listrik arus searah (DC).',w:'(+) → INA219 VIN+, (−) → GND bersama'},
 {id:'outlet',ic:'🪣',n:'Outlet & Ember Buangan',g:'air',sp:['Aliran keluar bebas','Ember hanya penampung sementara'],f:'Membuang air setelah melewati turbin tanpa tekanan balik agar turbin berputar optimal.',w:'Outlet generator → ember / saluran pembuangan'},
 {id:'ina',ic:'📏',n:'Sensor INA219 (GY-219)',g:'ukur',sp:['Komunikasi I2C, alamat 0x40','Shunt internal 0,1 Ω','Bus 0–26 V, resolusi arus ±0,1 mA'],f:'Mengukur tegangan V_gen, arus (mA), dan daya (mW) keluaran generator secara real-time.',w:'VIN+ ← generator, VIN− → Step-Up IN+, SDA 21, SCL 22, VCC 3V3'},
 {id:'boost',ic:'⬆️',n:'Modul DC-DC Step-Up',g:'ukur',sp:['Boost converter (mis. MT3608)','Butuh tegangan masukan minimum ±2 V','Keluaran diatur potensiometer ≥ 12 V'],f:'Menaikkan dan menstabilkan tegangan generator yang fluktuatif menjadi tegangan kerja DC untuk beban uji.',w:'IN+ ← INA219 VIN−, IN− ← GND, OUT → beban'},
 {id:'beban',ic:'💡',n:'Beban Uji',g:'ukur',sp:['Resistor 100 Ω / 220 Ω','atau LED DC'],f:'Menyerap daya keluaran Step-Up sehingga generator bekerja dalam kondisi berbeban (I = V/R).',w:'Step-Up OUT+ / OUT−'},
 {id:'bat',ic:'🔋',n:'Baterai 3×AA / Power Bank',g:'catu',sp:['4,5 V (3×AA) atau 5 V USB','Terpisah dari flow generator'],f:'Catu daya mandiri ESP32 dan LCD sehingga tampilan tetap stabil walau debit air berubah atau generator drop.',w:'(+) → ESP32 VIN, (−) → GND'},
 {id:'esp',ic:'🧠',n:'ESP32 DevKit V1',g:'catu',sp:['Dual-core 240 MHz','Wi-Fi 2,4 GHz (STA + AP)','I2C: GPIO21 SDA, GPIO22 SCL'],f:'Membaca INA219 tiap 0,5 s, menghitung P = V × I, memperbarui LCD, dan menjalankan web server serta hotspot captive portal.',w:'VIN ← baterai, I2C ke INA219 & LCD'},
 {id:'lcd',ic:'📟',n:'LCD I2C 16×2',g:'data',sp:['Backpack PCF8574, alamat 0x27','Update tiap 0,5 detik'],f:'Tampilan lokal nilai V, mA, mW, dan uptime tanpa perlu HP/laptop.',w:'SDA 21, SCL 22, VCC → VIN, GND'},
 {id:'wifi',ic:'📶',n:'Wi-Fi (STA + Hotspot)',g:'data',sp:['STA: tersambung ke jaringan FTEK','AP: hotspot "PLTA-Monitor" 192.168.4.1','Captive portal: halaman muncul otomatis'],f:'Menghubungkan ESP32 ke perangkat pengguna. Hotspot menjadi cadangan bila Wi-Fi lab tidak tersedia.',w:'Antena internal ESP32'},
 {id:'web',ic:'📱',n:'Browser HP / Laptop',g:'data',sp:['Tanpa aplikasi tambahan','Data diperbarui tiap 1 detik'],f:'Menampilkan dashboard Web Monitoring, simulasi, diagram, dan log pengukuran.',w:'Buka IP lokal ESP32 atau sambung ke hotspot PLTA-Monitor'}
];
const GN={air:'Jalur air',ukur:'Jalur ukur daya',catu:'Catu & pengolah',data:'Tampilan & data'};
$('cards').innerHTML=K.map(k=>`<div class="card comp" style="--c:${C[k.g]}"><div class="row"><div class="ic">${k.ic}</div><div><h4>${k.n}</h4><span class="tag">${GN[k.g]}</span></div></div><p>${k.f}</p><ul>${k.sp.map(s=>`<li>${s}</li>`).join('')}</ul><div class="mut">🔌 ${k.w}</div></div>`).join('');

/* ---------- DIAGRAM BLOK ---------- */
const BL=[['pam',20,30,'Kran Air PAM','sumber air'],['selang',200,30,'Selang Penstock','PVC fleksibel'],['katup',380,30,'Katup Debit','ball valve'],['gen',560,30,'Flow Generator','SEA DB-268 12 V'],['outlet',740,30,'Outlet','→ ember buangan'],
 ['ina',560,170,'INA219','sensor V, I, P'],['boost',380,170,'Step-Up DC-DC','V_out ≥ 12 V'],['beban',200,170,'Beban Uji','100/220 Ω / LED'],
 ['bat',20,310,'Baterai 3×AA','/ power bank'],['esp',380,310,'ESP32 DevKit V1','pengolah + web server'],['wifi',560,310,'Wi-Fi','FTEK + hotspot'],['web',740,310,'Browser','HP / laptop'],['lcd',380,400,'LCD I2C 16×2','tampilan lokal']];
const AR=[[170,55,200,55,'air'],[350,55,380,55,'air'],[530,55,560,55,'air'],[710,55,740,55,'air'],
 [635,80,635,170,'ukur',0,'DC fluktuatif'],[560,195,530,195,'ukur'],[380,195,350,195,'ukur'],
 [170,335,380,335,'catu',0,'VIN 4,5–5 V'],[600,220,490,310,'data',1,'I2C'],[455,360,455,400,'data',1,'I2C'],[530,335,560,335,'data',1],[710,335,740,335,'data',1,'HTTP']];
let bs=`<defs>${Object.entries(C).map(([k,c])=>`<marker id="m${k}" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path d="M0 0L10 5L0 10z" fill="${c}"/></marker>`).join('')}</defs>`;
[['① Jalur air',18],['② Jalur ukur daya (generator)',158],['③ Jalur catu baterai & data',298]].forEach(([t,y])=>bs+=`<text x="20" y="${y}" fill="#8ba5c1" font-size="12">${t}</text>`);
AR.forEach(([x1,y1,x2,y2,k,d,l])=>{bs+=`<line x1="${x1}" y1="${y1}" x2="${x2}" y2="${y2}" stroke="${C[k]}" stroke-width="2.5"${d?' stroke-dasharray="6 5"':''} marker-end="url(#m${k})"/>`;if(l)bs+=`<text x="${(x1+x2)/2+8}" y="${(y1+y2)/2-6}" fill="#8ba5c1" font-size="11">${l}</text>`});
BL.forEach(([id,x,y,t,s])=>bs+=`<g class="blk" data-id="${id}" style="--c:${C[K.find(k=>k.id===id).g]}"><rect x="${x}" y="${y}" width="150" height="50" rx="10"/><text x="${x+75}" y="${y+22}">${t}</text><text class="s" x="${x+75}" y="${y+39}">${s}</text></g>`);
$('bd').innerHTML=bs;
function info(id){const k=K.find(k=>k.id===id);document.querySelectorAll('.blk').forEach(g=>g.classList.toggle('sel',g.dataset.id===id));
 $('info').innerHTML=`<div class="row"><div class="ic">${k.ic}</div><div><h3 style="margin:0">${k.n}</h3><span class="mut">${GN[k.g]}</span></div></div><p>${k.f}</p><ul class="mut">${k.sp.map(s=>`<li>${s}</li>`).join('')}</ul><div class="mut">🔌 Koneksi: ${k.w}</div>`}
$('bd').addEventListener('click',e=>{const g=e.target.closest('.blk');if(g)info(g.dataset.id)});
info('gen');

/* ---------- FLOWCHART ---------- */
const FC=[
 [{t:'term',s:'Mulai'},{t:'proc',s:'Inisialisasi Serial 115200\n& I2C (SDA 21, SCL 22)'},{t:'proc',s:'Scan I2C,\ninisialisasi LCD 16×2'},{t:'dec',s:'INA219\nterdeteksi?',side:'LCD tampil\n"INA219 ERROR"'},{t:'proc',s:'Aktifkan hotspot PLTA-Monitor\n+ DNS captive portal'},{t:'proc',s:'Sambung Wi-Fi FTEK\n(maks. 15 detik)'},{t:'dec',s:'Tersambung\nFTEK?',side:'Mode hotspot saja\n(192.168.4.1)'},{t:'io',s:'Tampilkan IP di LCD'},{t:'proc',s:'Jalankan Web Server\n( / dan /data )'},{t:'proc',s:'Layani DNS &\npermintaan web'},{t:'dec',s:'Sudah\n500 ms?',back:9,bl:'Tidak'},{t:'io',s:'Baca INA219:\nV bus, V shunt, I'},{t:'proc',s:'V = (Vbus + Vshunt) × CAL_V\nP = V × I'},{t:'io',s:'Perbarui LCD 16×2\n& kirim CSV Serial',back:9}],
 [{t:'term',s:'Buka halaman (IP lokal\natau pop-up hotspot)'},{t:'proc',s:'Muat dashboard\n(HTML, CSS, JS)'},{t:'io',s:'Minta GET /data (JSON)'},{t:'dec',s:'Respons\n≤ 1,5 s?',back:2,bl:'Tidak'},{t:'proc',s:'Perbarui gauge, grafik,\nenergi & status'},{t:'dec',s:'Uji 10 menit &\ntiap 2 menit?',side:'Tambah baris\nke log'},{t:'proc',s:'Tunggu 1 detik',back:2}],
 [{t:'term',s:'Atur slider: katup, head,\nη, V set, beban'},{t:'proc',s:'Q = bukaan × 6√h (L/min)'},{t:'proc',s:'P_hid = ρ·g·Q·h\nP_el = η × P_hid'},{t:'proc',s:'V_gen ≈ 0,9 × Q\n(turun 15% saat berbeban)'},{t:'dec',s:'V_gen ≥ 2 V?\n(ambang Step-Up)',side:'V_out = 0,\nbeban padam',join:6},{t:'proc',s:'V_out = maks(V_set, V_gen)\ndibatasi P_el × 85%'},{t:'io',s:'Tampilkan nilai,\nanimasi air & turbin',back:0,bl:'slider diubah'}]];
function drawFC(n){
 const F=FC[n],cx=190,W=530,w=220,l=cx-w/2,sx=345,sw=175,pos=[];let y=14,s='<defs><marker id="fa" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path d="M0 0L10 5L0 10z" fill="#7d9cbd"/></marker></defs>',lane=0;
 F.forEach(o=>{const h=o.t==='dec'?66:46;pos.push({y,h,m:y+h/2});y+=h+30});
 const tx=(x,y,str,c='')=>{const L=str.split('\n');return`<text class="${c}" x="${x}" y="${y}">`+L.map((t,i)=>`<tspan x="${x}" dy="${i?15:-(L.length-1)*7.5}">${t}</tspan>`).join('')+'</text>'};
 F.forEach((o,k)=>{const {y,h,m}=pos[k];
  s+=o.t==='term'?`<rect class="sh term" x="${l}" y="${y}" width="${w}" height="${h}" rx="23"/>`:o.t==='dec'?`<polygon class="sh dec" points="${cx},${y} ${l+w},${m} ${cx},${y+h} ${l},${m}"/>`:o.t==='io'?`<polygon class="sh io" points="${l+14},${y} ${l+w},${y} ${l+w-14},${y+h} ${l},${y+h}"/>`:`<rect class="sh" x="${l}" y="${y}" width="${w}" height="${h}" rx="6"/>`;
  s+=tx(cx,m,o.s);
  if(k<F.length-1){s+=`<path class="ln" d="M${cx} ${y+h}V${pos[k+1].y}" marker-end="url(#fa)"/>`;if(o.t==='dec')s+=`<text class="lb" x="${cx+16}" y="${y+h+12}">Ya</text>`}
  if(o.side){const j=o.join||k+1,ry=pos[j].y-12;s+=`<path class="ln" d="M${l+w} ${m}H${sx}" marker-end="url(#fa)"/><text class="lb" x="${(l+w+sx)/2}" y="${m-9}">Tidak</text><rect class="sh side" x="${sx}" y="${m-23}" width="${sw}" height="46" rx="6"/>`+tx(sx+sw/2,m,o.side)+`<path class="ln" d="M${sx+sw/2} ${m+23}V${ry}H${cx+3}" marker-end="url(#fa)"/>`}
  if(o.back!=null){const lx=l-22-lane*16,t=pos[o.back];lane++;s+=`<path class="ln" d="M${o.t==='io'?l+7:l} ${m}H${lx}V${t.m}H${l}" marker-end="url(#fa)"/>`;if(o.bl)s+=`<text class="lb" x="${lx+4}" y="${m-8}" style="text-anchor:start">${o.bl}</text>`}
 });
 $('fc').setAttribute('viewBox',`-20 0 ${W+20} ${y-16}`);$('fc').innerHTML=s;
}
seg('fsel',d=>drawFC(+d.f));drawFC(0);
</script></body></html>)HTML";
