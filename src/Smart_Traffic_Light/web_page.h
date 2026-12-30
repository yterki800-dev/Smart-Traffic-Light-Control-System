// ==========================================
//   Web page (HTML, CSS, JavaScript)
// ==========================================
#pragma once

const char INDEX_HTML[] = R"rawliteral(
<!DOCTYPE html>
<html lang="en" dir="rtl">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Traffic Light Control</title>
<style>
  *{box-sizing:border-box;margin:0;padding:0}
  [hidden]{display:none!important}
  body{font-family:Tahoma,Arial,sans-serif;background:#1e1e2e;color:#eee;min-height:100vh;
        padding:20px;display:flex;flex-direction:column;align-items:center;gap:25px}
  h1{font-size:1.6rem}
  h2{font-size:1.2rem;margin-bottom:15px}
  h3{font-size:1.2rem;margin-bottom:15px}
  h4{font-size:1.05rem;margin-bottom:10px}


    .row-wrap{display:flex;gap:20px;flex-wrap:wrap;justify-content:center}
    .card{background:#2a2a3d;border-radius:16px;padding:20px;text-align:center;box-shadow:0 4px 12px rgba(0,0,0,.4)}
    .road{width:280px}
    .settings{width:100%;max-width:680px}
    .box{background:#1e1e2e;border-radius:12px;padding:15px;width:270px}


    .mode{padding:12px 24px;border:2px solid #555;border-radius:10px;background:#2a2a3d;color:#eee;
          font-size:1rem;font-weight:bold;cursor:pointer}
    .mode.active{background:#1976d2;border-color:#64b5f6;color:#fff}


    .lights{display:flex;flex-direction:column;align-items:center;gap:10px;background:#111;
            padding:12px;border-radius:12px;width:80px;margin:0 auto 15px}
    .lamp{width:50px;height:50px;border-radius:50%;background:#333;opacity:.4;transition:.2s}
    .lamp.red{--c:#ff3b3b}.lamp.yellow{--c:#ffd600}.lamp.green{--c:#00e676}
    .lamp.on{background:var(--c);box-shadow:0 0 15px var(--c);opacity:1}


    .count{margin-bottom:15px;font-size:1.1rem}
    .count span{color:#ffd600;font-weight:bold;font-size:1.3rem}


    .btn{display:block;width:100%;padding:14px;margin:10px 0;border:0;border-radius:10px;
         color:#fff;font-size:1.05rem;font-weight:bold;cursor:pointer;transition:opacity .2s}
    .btn:hover{opacity:.85}
    .btn.red{background:#d32f2f}
    .btn.yellow{background:#f9a825;color:#222}
    .btn.green{background:#2e7d32}
    .btn.save{background:#1976d2;margin-top:15px}


  .row{display:flex;justify-content:center;align-items:center;gap:6px;margin:8px 0;flex-wrap:wrap}
  .row b{width:52px;text-align:right}
  select{background:#111;color:#eee;border:1px solid #555;border-radius:8px;padding:6px;font-size:1rem;width:70px}
  .hint{margin-top:15px;font-size:.9rem;color:#bbb;line-height:1.6}
  #status{min-height:24px;text-align:center}
</style>
</head>
<body>


    <h1>Traffic Light Control Panel</h1>


    <div class="row-wrap">
      <button class="mode" data-mode="independent">Independent</button>
      <button class="mode" data-mode="sync">Sync</button>
 </div>


 <div class="row-wrap" id="roads"></div>


 <div class="card settings">
   <h3>Light durations (counter from "From" down to "To")</h3>
   <div class="row-wrap" id="indep"></div>
   <div class="row-wrap" id="sync"></div>
   <p class="hint" id="hint"></p>
   <button class="btn save" id="save">Save &amp; Apply Times</button>
 </div>


 <div id="status"></div>


<script>
  const $ = id => document.getElementById(id);
  const COLORS = ['red', 'yellow', 'green'];                   // From top to bottom
  const REVERSED = [...COLORS].reverse();
  const AR = { red: 'Red', yellow: 'Yellow', green: 'Green' };   // Display labels
  const CK = { red: 'r', yellow: 'y', green: 'g' };            // Time key letters
  const ROADS = [
     { id: 'right', k: 'r', name: 'Right Road' },
     { id: 'left', k: 'l', name: 'Left Road' },
  ];
  const ALL_KEYS = ROADS.flatMap(r => COLORS.flatMap(c => ['f', 't'].map(f => r.k + CK[c] + f)));
  let currentMode = 'sync', loaded = false;


 // ---------- Build UI ----------
 $('roads').innerHTML = ROADS.map(r => `
   <div class="card road">
     <h2>${r.name}</h2>
     <div class="lights" id="${r.id}-lights">
       ${COLORS.map(c => `<div class="lamp ${c}" data-c="${c}"></div>`).join('')}
     </div>
     <div class="count">Count: <span id="${r.id}-count">--</span></div>
     ${COLORS.map(c => `<button class="btn ${c}" data-road="${r.id}" data-color="${c}">${AR[c]}</button>`).join('')}
   </div>`).join('');


 const row = (label, k) =>
   `<div class="row"><b>${label}</b> From <select id="${k}f"></select> To <select id="${k}t"></select></div>`;


 $('indep').innerHTML = ROADS.map(r => `
   <div class="box">
     <h4>${r.name}</h4>
     ${REVERSED.map(c => row(AR[c], r.k + CK[c])).join('')}
   </div>`).join('');


 $('sync').innerHTML = `
   <div class="box">
     <h4>Both Signals (Sync)</h4>
     ${row(AR.green, 'sg')}${row(AR.yellow, 'sy')}
   </div>`;


 document.querySelectorAll('select').forEach(sel => {
   for (let i = 9; i >= 0; i--) sel.add(new Option(i, i));
 });


 // ---------- Functions ----------
 function show(text, ok) {
   $('status').textContent = text;
   $('status').style.color = ok ? '#8f8' : '#f88';
 }


 function setModeUI(mode) {
   currentMode = mode;
   document.querySelectorAll('.mode').forEach(b => b.classList.toggle('active', b.dataset.mode === mode));
   const sync = mode === 'sync';
   $('indep').hidden = sync;
   $('sync').hidden = !sync;
   $('hint').textContent = sync
     ? 'Sync: green and yellow are shared by both signals, and the red duration comes from the other road\'s cycle.'
     : 'Independent: each road has its own green, yellow and red durations.';
 }


 async function call(url, okText) {
   try {
     const res = await fetch(url, { signal: AbortSignal.timeout(3000) });
        if (res.status === 400) return show('Invalid values: "from" must be greater than or equal to "To"', false);
        if (!res.ok) throw new Error(res.status);
        show(okText, true);
        refresh();
      } catch (e) {
        show('Unable to connect to the device', false);
      }
  }


  async function refresh() {
    try {
      const s = await (await fetch('/api/state', { cache: 'no-store' })).json();

        ROADS.forEach(r => {
          document.querySelectorAll(`#${r.id}-lights .lamp`)
            .forEach(l => l.classList.toggle('on', l.dataset.c === s[r.id]));
          $(`${r.id}-count`).textContent = s[`${r.id}Value`];
        });
        setModeUI(s.mode);



        // Fill the selects only once so your selections are not overwritten
        if (!loaded) {
          document.querySelectorAll('select').forEach(sel => {
            // Sync selects (sg.. / sy..) are filled from the left road values
            const key = sel.id[0] === 's' ? 'l' + sel.id.slice(1) : sel.id;
            sel.value = s[key];
          });
          loaded = true;
        }
      } catch (e) { /* Temporary error: will retry automatically */ }
  }


 // ---------- Events ----------
 $('roads').addEventListener('click', e => {
   const b = e.target.closest('button');
   if (!b) return;
   const name = ROADS.find(r => r.id === b.dataset.road).name;
   call(`/api/signal?road=${b.dataset.road}&color=${b.dataset.color}`,
        `${name} changed to ${AR[b.dataset.color]}`);
 });


  document.querySelectorAll('.mode').forEach(b =>
    b.addEventListener('click', () =>
      call(`/api/mode?m=${b.dataset.mode}`, `Switched to ${b.textContent} mode`)));


  $('save').addEventListener('click', () => {
    const v = {};
    document.querySelectorAll('select').forEach(sel => v[sel.id] = sel.value);


      // In sync mode: the value of one field is copied to both roads
      if (currentMode === 'sync')
        ['g', 'y'].forEach(c => ['f', 't'].forEach(f => {
          v[`l${c}${f}`] = v[`r${c}${f}`] = v[`s${c}${f}`];
        }));


    const params = new URLSearchParams(ALL_KEYS.map(k => [k, v[k]]));
    call(`/api/times?${params}`, 'Times saved and applied');
  });


  refresh();
  setInterval(refresh, 500);
</script>


</body>
</html>
)rawliteral";
