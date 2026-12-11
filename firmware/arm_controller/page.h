// Generated from index.html by tools/make_page_h.py - do not edit by hand.
#pragma once
const char PAGE_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#1f6feb">
<title>Robotic Arm Controller</title>
<style>
:root{--ac:#1f6feb;--bg:#f3f3f0;--card:#fff;--ink:#1d1d1b;--mute:#6b6b66;--line:#e2e2dc}
*{box-sizing:border-box}
body{font-family:system-ui,-apple-system,"Segoe UI",sans-serif;margin:0;background:var(--bg);color:var(--ink)}
.wrap{max-width:520px;margin:0 auto;padding:12px 14px 48px}
header{display:flex;align-items:center;justify-content:space-between;gap:10px;margin:4px 0 10px}
h1{font-size:20px;margin:0}
.sub{color:var(--mute);font-size:13px;margin:2px 0 10px}
.pill{display:inline-flex;align-items:center;gap:6px;font-size:13px;color:var(--mute)}
.dot{width:10px;height:10px;border-radius:50%;background:#c62828}
.dot.on{background:#1a7f37}.dot.wait{background:#e8a500}
.card{background:var(--card);border-radius:14px;padding:14px;margin-bottom:12px;box-shadow:0 1px 3px rgba(0,0,0,.08)}
svg{width:100%;height:auto;display:block}
.row{display:flex;align-items:center;gap:10px;margin:12px 0}
.row label{width:96px;font-weight:600;font-size:14px}
.row small{display:block;font-weight:400;color:#888;font-size:11px}
input[type=range]{flex:1;height:28px;accent-color:var(--ac)}
input[type=number],select{padding:7px;font-size:16px;border:1px solid #ccc;border-radius:8px;background:#fff;color:var(--ink)}
input[type=number]{width:70px;text-align:center}
select{flex:1;min-width:0}
button{padding:11px 8px;font-size:15px;border:0;border-radius:10px;background:#e9e9e4;color:var(--ink);cursor:pointer}
button:active{opacity:.7}
button:disabled{opacity:.45}
.main{background:var(--ac);color:#fff;width:100%;font-weight:600;margin-top:6px}
.connect{background:var(--ac);color:#fff;font-weight:600;padding:10px 14px}
.connect.on{background:#e9e9e4;color:var(--ink)}
.stop{position:sticky;top:6px;z-index:5;background:#d32f2f;color:#fff;width:100%;font-weight:700;font-size:17px;padding:13px;margin-bottom:10px;box-shadow:0 2px 6px rgba(0,0,0,.2)}
.grid{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.seg{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:8px}
.minis{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-top:8px}
.mini{background:#f6f6f3;border-radius:10px;padding:3px 3px 5px;border:2px solid transparent;text-align:center;font-size:12px;cursor:pointer}
.mini.sel{border-color:var(--ac);background:#fff}
.on-y{background:#ffd866}
.allon{outline:3px solid #ffd866}
.status{font-size:13px;margin-top:10px;color:var(--mute)}
.ok{color:#1a7f37}.err{color:#c62828}
.title{font-weight:600;margin-bottom:6px}
.chk{display:flex;gap:8px;align-items:center;font-size:14px;margin:8px 0}
summary{font-weight:600;font-size:16px;cursor:pointer}
.val{min-width:60px;text-align:center;font-weight:600;font-size:16px}
.warn{background:#fff4e5;color:#7a4b00;border-radius:10px;padding:10px 12px;font-size:14px;margin-top:10px;display:none}
.grid3{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.cbtn{display:flex;flex-direction:column;align-items:center;gap:4px;padding:12px 6px;font-weight:600;font-size:14px;background:#eef3fd;color:var(--ink)}
.cbtn .ic{font-size:22px}
.cbtn.act{background:var(--ac);color:#fff}
.hint{color:var(--mute);font-size:12.5px;margin-top:8px;line-height:1.4}
input[type=text]{flex:1;min-width:0;padding:7px;font-size:16px;border:1px solid #ccc;border-radius:8px}
footer{color:var(--mute);font-size:12px;text-align:center;margin-top:16px}
</style>
<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>
</head>
<body>
<div class="wrap">
  <header>
    <div>
      <h1>Robotic Arm Controller</h1>
      <span class="pill"><span class="dot" id="dot"></span><span id="conn">Not connected</span></span>
    </div>
    <button class="connect on" id="disconnectBtn" style="display:none">Disconnect</button>
  </header>

  <div class="card" id="connCard">
    <div class="title">Connect with</div>
    <div class="grid3">
      <button class="cbtn" id="bleBtn"><span class="ic">&#x1F4F6;</span>Bluetooth</button>
      <button class="cbtn" id="usbBtn"><span class="ic">&#x1F50C;</span>USB cable</button>
      <button class="cbtn" id="wifiBtn"><span class="ic">&#x1F4E1;</span>Wi&#8209;Fi</button>
    </div>
    <div class="hint" id="hint">Bluetooth: Chrome on Android or a computer. USB: Chrome or Edge on a computer. Wi&#8209;Fi: any browser on the same Wi&#8209;Fi.</div>
    <div id="wifiBox" style="display:none">
      <div id="wifiSetup" style="display:none">
        <div class="title" style="margin-top:12px">Put the ESP32 on your Wi&#8209;Fi</div>
        <div class="row"><label>Wi&#8209;Fi name</label><input type="text" id="ssid" autocapitalize="off" autocorrect="off" spellcheck="false"></div>
        <div class="row"><label>Password</label><input type="password" id="wpass" autocomplete="off"></div>
        <button class="main" id="wifiSave">Save Wi&#8209;Fi on ESP32</button>
        <div class="hint">2.4&nbsp;GHz Wi&#8209;Fi only. Sent to the ESP32 over this connection and saved there.</div>
      </div>
      <div class="hint" id="wifiAddrs"></div>
      <div class="row"><label>ESP32 address<small>from Serial Monitor</small></label>
        <input type="text" id="wifiAddr" value="robotarm.local" autocapitalize="off" autocorrect="off" spellcheck="false"></div>
      <button class="main" id="wifiOpen">Open Wi&#8209;Fi controller</button>
      <div class="hint">Your phone and the ESP32 must be on the same Wi&#8209;Fi. No router? Join the Wi&#8209;Fi <b>ESP32_Control</b> (password Antenna123) and use <b>192.168.4.1</b>. If <b>robotarm.local</b> does not open, type the IP address shown in the Serial Monitor.</div>
    </div>
    <div class="warn" id="warn"></div>
  </div>

  <button class="stop" id="stopAll">STOP ALL MOTORS</button>
  <div class="sub" id="who">Controlling: all 8 arms together</div>

  <div class="card">
    <svg id="big" viewBox="-180 -190 360 275" aria-label="Arm drawing">
      <line x1="-175" y1="10" x2="175" y2="10" stroke="#ccc" stroke-width="2"/>
      <rect x="-34" y="-6" width="68" height="16" rx="4" fill="#9a9a94"/>
      <line id="g1" stroke="var(--ac)" stroke-opacity=".18" stroke-width="16" stroke-linecap="round"/>
      <line id="g2" stroke="var(--ac)" stroke-opacity=".18" stroke-width="12" stroke-linecap="round"/>
      <line id="l1" stroke="#3b3b38" stroke-width="16" stroke-linecap="round"/>
      <line id="l2" stroke="#6b6b66" stroke-width="12" stroke-linecap="round"/>
      <circle cx="0" cy="0" r="11" fill="var(--ac)"/>
      <circle id="j2" r="9" fill="#e8590c"/>
      <circle id="tip" r="5" fill="#1d1d1b"/>
      <text x="-172" y="-174" font-size="12" fill="#6b6b66">Blue joint = Motor 1 (base)</text>
      <text x="-172" y="-158" font-size="12" fill="#6b6b66">Orange joint = Motor 2 (top)</text>
      <text x="-172" y="-142" font-size="12" fill="#6b6b66">Faint arm = your target</text>
      <text id="lab" x="172" y="-174" font-size="12" fill="#6b6b66" text-anchor="end"></text>
    </svg>
  </div>

  <div class="card">
    <div class="title">Choose arms</div>
    <button class="main" id="allBtn">All 8 arms together</button>
    <div class="minis" id="minis"></div>
  </div>

  <div class="card">
    <div class="row"><label>Motor 1<small>base</small></label>
      <input type="range" id="b" min="-90" max="90" value="0"><input type="number" id="bn" min="-90" max="90" value="0"></div>
    <div class="row"><label>Motor 2<small>top</small></label>
      <input type="range" id="t" min="-90" max="90" value="0"><input type="number" id="tn" min="-90" max="90" value="0"></div>
    <div class="chk"><input type="checkbox" id="live"><label for="live">Move while dragging</label></div>
    <button class="main" id="go">Move</button>
    <div class="status" id="st">Choose Bluetooth, USB cable or Wi&#8209;Fi above to connect.</div>
  </div>

  <div class="card">
    <div class="title">Motors</div>
    <div class="row"><label>Motor type</label>
      <select id="mtype">
        <option value="180">180&deg; normal MG996R (exact angles)</option>
        <option value="360">360&deg; continuous MG996R</option>
      </select></div>
    <div class="hint" id="mtypeHint"></div>
    <div class="title" style="margin-top:12px">Check motors</div>
    <div class="sub">Each motor turns a little forward and back, so you can see that it works. The motor being tested is named below. If a motor does not move, check its plug and the 5&ndash;6&nbsp;V power.</div>
    <div class="seg"><button id="testAll">Test one by one</button><button id="wiggle">Wiggle all</button></div>
    <div class="status ok" id="testSt"></div>
  </div>

  <div class="card">
    <div class="title">Saved positions</div>
    <div class="grid">
      <button data-p="0">P1</button><button data-p="1">P2</button><button data-p="2">P3</button><button data-p="3">P4</button>
    </div>
    <div class="seg"><button id="save">Save mode: off</button><button id="home">Home (0, 0)</button></div>
    <button class="main" id="play">Play P1 &rarr; P4 loop</button>
  </div>

  <div class="card" id="zeroCard">
    <div class="title">Set zero</div>
    <div class="sub">Tap STOP, stand the chosen arm(s) straight up by hand, then tap below. Do this whenever the arms drift.</div>
    <button id="zero" style="width:100%">Arms are straight up: set 0, 0</button>
  </div>

  <div class="card" id="calCard"><details id="calbox"><summary>Calibrate motors</summary>
    <div class="row"><label>Motor</label><select id="cm"></select></div>
    <div class="row"><label>Stop pulse<small>tap until it is still</small></label>
      <button id="sm">&minus; 5</button><span class="val" id="sv">-</span><button id="sp">+ 5</button></div>
    <div class="row"><label>Spin power<small>µs away from stop</small></label><input type="number" id="off"></div>
    <div class="seg"><button id="tf">Spin forward 1 s</button><button id="tb">Spin back 1 s</button></div>
    <div class="row"><label>Forward<small>degrees turned in 1 s</small></label><input type="number" id="fwd"></div>
    <div class="row"><label>Back<small>degrees turned in 1 s</small></label><input type="number" id="bk"></div>
    <div class="chk"><input type="checkbox" id="toall"><label for="toall">Use spin power + speeds for all 16 motors</label></div>
    <button class="main" id="calsave">Save calibration</button>
    <div class="title" style="margin-top:16px">Fix drift</div>
    <div class="sub">Turns this motor a little without changing its angle reading.</div>
    <div class="seg"><button id="nm">Nudge &minus;</button><button id="np">Nudge +</button></div>
  </details></div>

  <div class="card" id="installCard">
    <div class="title">Install or update the ESP32 code</div>
    <div class="sub">No Arduino IDE needed. Plug the ESP32 into this computer by USB, use Chrome or Edge on a computer, and tap Install. Disconnect "USB cable" above first.</div>
    <esp-web-install-button manifest="install/manifest.json">
      <button slot="activate" class="main">Install ESP32 code</button>
      <span slot="unsupported" class="hint">Installing needs Chrome or Edge on a Windows, Mac or Linux computer.</span>
      <span slot="not-allowed" class="hint">Open this page over https (the GitHub website) to install.</span>
    </esp-web-install-button>
    <div class="hint">If it asks "Erase device?", tick it only for a first install: erasing also clears saved calibration, positions and Wi&#8209;Fi. If the ESP32 is not found, hold its <b>BOOT</b> button while tapping Install.</div>
  </div>

  <footer>ESP32 + PCA9685 · 8 arms · 16 motors · Bluetooth / USB / Wi&#8209;Fi</footer>
</div>

<script>
const SVC = '6e400001-b5a3-f393-e0a9-e50e24dcca9e';
const RXU = '6e400002-b5a3-f393-e0a9-e50e24dcca9e';
const TXU = '6e400003-b5a3-f393-e0a9-e50e24dcca9e';
const $ = id => document.getElementById(id);
const L1 = 95, L2 = 75;
const enc = new TextEncoder(), dec = new TextDecoder();

let link = null, writeChain = Promise.resolve(), inBuf = '';
let sel = -1, b = 0, t = 0, saveMode = false, liveTimer = null, cal = null;
const S = { est: Array.from({length: 8}, () => [0, 0]), tgt: Array.from({length: 8}, () => [0, 0]),
            presets: [[0, 0], [-45, 60], [45, -60], [-90, 90]], moving: false, loop: false, got: false };

const clamp = v => Math.max(-90, Math.min(90, Math.round(Number(v) || 0)));
const rad = d => d * Math.PI / 180;
function msg(text, good) { $('st').className = 'status ' + (good ? 'ok' : 'err'); $('st').textContent = text; }

// ---------- connection (Bluetooth / USB / Wi-Fi) ----------
// Every link has: type, name, write(text) -> Promise, close() -> Promise
const connected = () => !!link;
const onEsp32Page = location.protocol === 'http:' && !/github\.io$/.test(location.hostname);
const sleep = ms => new Promise(r => setTimeout(r, ms));

function setConn(state, text) {
  $('dot').className = 'dot' + (state === 'on' ? ' on' : state === 'wait' ? ' wait' : '');
  $('conn').textContent = text;
  $('disconnectBtn').style.display = state === 'on' ? '' : 'none';
  ['ble', 'usb', 'wifi'].forEach(k => $(k + 'Btn').classList.toggle('act', !!link && link.type === k));
}
function warn(html) { $('warn').innerHTML = html; $('warn').style.display = html ? 'block' : 'none'; }

function cmd(line) {
  if (!link) { msg('Not connected. Choose Bluetooth, USB cable or Wi-Fi above.', false); return Promise.resolve(); }
  const l = link;
  writeChain = writeChain.then(() => l.write(line + '\n')).catch(e => console.warn('send failed', e));
  return writeChain;
}
function feed(text) {
  inBuf += text;
  let i;
  while ((i = inBuf.indexOf('\n')) >= 0) {
    const line = inBuf.slice(0, i).trim(); inBuf = inBuf.slice(i + 1);
    if (line) handleLine(line);
  }
}
async function onLinked(l) {
  link = l; inBuf = ''; writeChain = Promise.resolve(); S.gotTgt = false; S.lastE = 0;
  warn('');
  setConn('on', 'Connected by ' + l.label);
  msg('Connected - ready', true);
  await cmd('Q');
  await cmd('WI');
  $('wifiSetup').style.display = l.type === 'wifi' ? 'none' : 'block';
  if ($('calbox').open) loadCal();
}
function onUnlinked(text) {
  link = null;
  $('wifiSetup').style.display = 'none';
  setConn('off', 'Not connected');
  msg(text || 'Disconnected.', false);
}
async function disconnect() {
  const l = link; if (!l) return;
  l.userClosed = true; link = null;
  try { await l.close(); } catch (e) {}
  onUnlinked('Disconnected.');
}
$('disconnectBtn').onclick = disconnect;

// ---- Bluetooth (Web Bluetooth) ----
let bleDev = null;
async function bleAttach() {
  setConn('wait', 'Connecting by Bluetooth...');
  const server = await bleDev.gatt.connect();
  const svc = await server.getPrimaryService(SVC);
  const rx = await svc.getCharacteristic(RXU);
  const txc = await svc.getCharacteristic(TXU);
  txc.addEventListener('characteristicvaluechanged', ev => feed(dec.decode(ev.target.value)));
  await txc.startNotifications();
  await onLinked({
    type: 'ble', label: 'Bluetooth (' + (bleDev.name || 'ESP32') + ')',
    write: async text => {                       // 20-byte pieces work on every phone
      const data = enc.encode(text);
      for (let i = 0; i < data.length; i += 20) {
        const part = data.slice(i, i + 20);
        await (rx.writeValueWithResponse ? rx.writeValueWithResponse(part) : rx.writeValue(part));
      }
    },
    close: async () => bleDev.gatt.disconnect()
  });
}
async function bleConnect() {
  if (!navigator.bluetooth) {
    warn('This browser cannot use Bluetooth. Use <b>Chrome</b> on Android or on a computer (on iPhone, the <b>Bluefy</b> app), or choose <b>USB cable</b> / <b>Wi&#8209;Fi</b>.');
    return;
  }
  if (link) await disconnect();
  try {
    bleDev = await navigator.bluetooth.requestDevice({ filters: [{ namePrefix: 'ESP32_Antenna' }, { namePrefix: 'RobotArm' }, { services: [SVC] }], optionalServices: [SVC] });
    bleDev.addEventListener('gattserverdisconnected', bleLost);
    await bleAttach();
  } catch (e) {
    setConn('off', 'Not connected');
    if (e.name !== 'NotFoundError') msg('Bluetooth could not connect: ' + e.message, false);
    else warn('No <b>ESP32_Antenna</b> found? Check that the ESP32 code is uploaded and running, and on Android turn on <b>Location</b> and allow Chrome <b>Nearby devices</b>. Or use <b>USB cable</b> / <b>Wi&#8209;Fi</b>.');
  }
}
async function bleLost() {
  if (!link || link.type !== 'ble' || link.userClosed) return;
  link = null;
  for (let i = 1; i <= 3; i++) {                    // auto-reconnect
    setConn('wait', 'Bluetooth reconnecting (' + i + '/3)...');
    await sleep(1000 * i);
    try { await bleAttach(); return; } catch (e) {}
  }
  onUnlinked('Bluetooth connection lost. Tap Bluetooth to connect again.');
}

// ---- USB cable (Web Serial) ----
async function usbConnect() {
  if (!navigator.serial) {
    warn('This browser cannot use USB. Use <b>Chrome</b> or <b>Edge</b> on a Windows, Mac or Linux computer, or choose <b>Bluetooth</b> / <b>Wi&#8209;Fi</b>.');
    return;
  }
  if (link) await disconnect();
  let port;
  try {
    port = await navigator.serial.requestPort();
    setConn('wait', 'Connecting by USB...');
    await port.open({ baudRate: 115200 });
  } catch (e) {
    setConn('off', 'Not connected');
    if (e.name === 'NotFoundError') return;
    warn('USB could not open the port: ' + e.message + '<br>Close the Arduino Serial Monitor (only one program can use the port), then try again.');
    return;
  }
  try { await port.setSignals({ dataTerminalReady: false, requestToSend: false }); } catch (e) {}
  const reader = port.readable.getReader();
  const writer = port.writable.getWriter();
  const l = {
    type: 'usb', label: 'USB cable',
    write: text => writer.write(enc.encode(text)),
    close: async () => {
      try { await reader.cancel(); } catch (e) {}
      try { reader.releaseLock(); writer.releaseLock(); } catch (e) {}
      await port.close();
    }
  };
  (async () => {                                   // read everything the ESP32 sends
    const d = new TextDecoder();
    try {
      for (;;) { const { value, done } = await reader.read(); if (done) break; if (value) feed(d.decode(value, { stream: true })); }
    } catch (e) {}
    if (link === l && !l.userClosed) onUnlinked('USB cable disconnected.');
  })();
  await sleep(1500);                               // the ESP32 may restart when the port opens
  await onLinked(l);
  for (let k = 0; k < 4 && link === l && !S.lastE; k++) { await sleep(2000); if (!S.lastE && link === l) await cmd('Q'); }
  if (link === l && !S.lastE) warn('USB is open but the ESP32 is not answering. Check that the controller code is uploaded, then press the ESP32 <b>EN/RST</b> button.');
}

// ---- Wi-Fi (the ESP32 serves this same page) ----
try { const a = localStorage.getItem('armAddr'); if (a) $('wifiAddr').value = a; } catch (e) {}
function wifiConnect() {
  if (onEsp32Page) { wifiStart(); return; }
  $('wifiBox').style.display = $('wifiBox').style.display === 'none' ? 'block' : 'none';
}
$('wifiOpen').onclick = () => {
  let addr = $('wifiAddr').value.trim().replace(/^https?:\/\//, '').replace(/\/.*$/, '');
  if (!addr) return;
  try { localStorage.setItem('armAddr', addr); } catch (e) {}
  location.href = 'http://' + addr + '/';           // the ESP32 page connects by itself
};
$('wifiSave').onclick = async () => {
  const ssid = $('ssid').value.trim(), pass = $('wpass').value;
  if (!ssid) { msg('Type the Wi-Fi name first.', false); return; }
  if (/[\t\n]/.test(ssid + pass)) { msg('Wi-Fi name or password has an unsupported character.', false); return; }
  await cmd('WS ' + ssid + '\t' + pass);
  $('wpass').value = '';
  setTimeout(() => cmd('WI'), 8000);                // ask for the new address once it has joined
};
let wifiTimer = null;
async function wifiStart() {
  if (link && link.type === 'wifi') return;
  if (link) await disconnect();
  setConn('wait', 'Connecting by Wi-Fi...');
  let fails = 0;
  const l = {
    type: 'wifi', label: 'Wi-Fi (' + location.host + ')',
    write: async text => {
      for (const line of text.split('\n').filter(Boolean)) {
        const r = await fetch('/cmd?c=' + encodeURIComponent(line), { cache: 'no-store' });
        feed(await r.text());
      }
    },
    close: async () => { clearInterval(wifiTimer); }
  };
  try { const r = await fetch('/cmd?c=Q', { cache: 'no-store' }); feed(await r.text()); }
  catch (e) { setConn('off', 'Not connected'); msg('Cannot reach the ESP32 over Wi-Fi. Reload the page to try again.', false); return; }
  await onLinked(l);
  clearInterval(wifiTimer);
  wifiTimer = setInterval(async () => {             // ask for the live angles twice a second
    if (link !== l) { clearInterval(wifiTimer); return; }
    try { const r = await fetch('/cmd?c=E', { cache: 'no-store' }); feed(await r.text()); fails = 0; if ($('dot').className !== 'dot on') setConn('on', 'Connected by ' + l.label); }
    catch (e) { if (++fails >= 3) setConn('wait', 'Wi-Fi: ESP32 not answering...'); }
  }, 500);
}

$('bleBtn').onclick = bleConnect;
$('usbBtn').onclick = usbConnect;
$('wifiBtn').onclick = wifiConnect;

function showWifi(rest) {
  const w = rest.split(/\s+/), ap = w[0], home = w[1], ssid = w.slice(2).join(' ');
  let h = 'ESP32 Wi&#8209;Fi addresses: hotspot <b>ESP32_Control</b> &rarr; <b>' + ap + '</b>';
  h += home && home !== '-' ? ' &middot; your Wi&#8209;Fi (' + ssid + ') &rarr; <b>' + home + '</b>' :
       (ssid && ssid !== '-' ? ' &middot; your Wi&#8209;Fi (' + ssid + '): not connected yet' : '');
  $('wifiAddrs').innerHTML = h;
  if (home && home !== '-') $('wifiAddr').value = home;
  if (ssid && ssid !== '-' && !$('ssid').value) $('ssid').value = ssid;
}
function pairs(nums) { const out = []; for (let i = 0; i + 1 < nums.length; i += 2) out.push([nums[i], nums[i + 1]]); return out; }
function handleLine(line) {
  const kind = line[0], rest = line.slice(1).trim();
  if (kind === 'I') { if (rest[0] === '!') warn(rest.slice(1)); else { warn(''); msg(rest, true); S.infoUntil = Date.now() + 2500; if (/^(Testing|Motor test)/.test(rest)) $('testSt').textContent = rest; } return; }
  if (kind === '#') return;
  if (kind === 'W') return showWifi(rest);
  const n = rest.split(/\s+/).map(Number);
  if (n.some(isNaN)) return;
  if (kind === 'E' && n.length >= 18) {
    S.moving = n[0] === 1; S.loop = n[1] === 1; S.est = pairs(n.slice(2));
    S.lastE = Date.now();
    if (!(S.infoUntil > Date.now())) msg(S.loop ? 'Playing saved positions...' : S.moving ? 'Moving...' : 'Connected - ready', true);
    $('play').textContent = S.loop ? 'Stop loop' : 'Play P1 → P4 loop';
  } else if (kind === 'G' && n.length >= 16) {
    const first = !S.gotTgt; S.tgt = pairs(n); S.gotTgt = true;
    if (first) choose(sel);
  } else if (kind === 'M' && n.length >= 1) {
    showMotorType(n[0]);
  } else if (kind === 'P' && n.length >= 8) {
    S.presets = pairs(n);
  } else if (kind === 'C' && n.length >= 5) {
    if (n[0] === Number($('cm').value)) showCal({ m: n[0], stop: n[1], off: n[2], fwd: n[3], back: n[4] });
  }
  render();
}

// ---------- drawing ----------
function pts(B, T) {
  const x1 = L1 * Math.sin(rad(B)), y1 = -L1 * Math.cos(rad(B));
  return [x1, y1, x1 + L2 * Math.sin(rad(B + T)), y1 - L2 * Math.cos(rad(B + T))];
}
function line(e, ax, ay, bx, by) { e.setAttribute('x1', ax); e.setAttribute('y1', ay); e.setAttribute('x2', bx); e.setAttribute('y2', by); }

let mh = '';
for (let i = 0; i < 8; i++) mh += '<div class="mini" data-a="' + i + '"><svg viewBox="-180 -190 360 275">' +
  '<line x1="-175" y1="10" x2="175" y2="10" stroke="#ccc" stroke-width="6"/>' +
  '<line class="m1" stroke="#3b3b38" stroke-width="24" stroke-linecap="round"/>' +
  '<line class="m2" stroke="#e8590c" stroke-width="20" stroke-linecap="round"/></svg>Arm ' + (i + 1) + '</div>';
$('minis').innerHTML = mh;

function render() {
  const shown = sel < 0 ? 0 : sel;
  $('who').textContent = sel < 0 ? 'Controlling: all 8 arms together' : 'Controlling: Arm ' + (sel + 1) + ' only';
  $('allBtn').classList.toggle('allon', sel < 0);
  document.querySelectorAll('.mini').forEach((m, i) => m.classList.toggle('sel', sel < 0 || sel === i));
  const [gx1, gy1, gx2, gy2] = pts(b, t);
  line($('g1'), 0, 0, gx1, gy1); line($('g2'), gx1, gy1, gx2, gy2);
  const a = connected() ? S.est[shown] : [b, t];
  const [x1, y1, x2, y2] = pts(a[0], a[1]);
  line($('l1'), 0, 0, x1, y1); line($('l2'), x1, y1, x2, y2);
  $('j2').setAttribute('cx', x1); $('j2').setAttribute('cy', y1);
  $('tip').setAttribute('cx', x2); $('tip').setAttribute('cy', y2);
  $('lab').textContent = 'Arm ' + (shown + 1) + ':  M1 ' + a[0] + '°  M2 ' + a[1] + '°';
  document.querySelectorAll('.mini').forEach((m, i) => {
    const e = connected() ? S.est[i] : (sel < 0 || sel === i ? [b, t] : S.est[i]);
    const [p, q, r, s] = pts(e[0], e[1]);
    line(m.querySelector('.m1'), 0, 0, p, q); line(m.querySelector('.m2'), p, q, r, s);
  });
}

// ---------- controls ----------
function setAngles(nb, nt) {
  b = clamp(nb); t = clamp(nt);
  $('b').value = b; $('bn').value = b; $('t').value = t; $('tn').value = t;
  render();
}
function send() { return cmd('S ' + sel + ' ' + b + ' ' + t); }
function liveSend() {
  if (!$('live').checked || liveTimer) return;
  liveTimer = setTimeout(() => { liveTimer = null; send(); }, 300);
}
function choose(i) { sel = i; const a = S.tgt[i < 0 ? 0 : i]; setAngles(a[0], a[1]); }

$('b').oninput = e => { setAngles(e.target.value, t); liveSend(); };
$('t').oninput = e => { setAngles(b, e.target.value); liveSend(); };
$('bn').onchange = e => { setAngles(e.target.value, t); send(); };
$('tn').onchange = e => { setAngles(b, e.target.value); send(); };
$('go').onclick = send;
$('allBtn').onclick = () => choose(-1);
document.querySelectorAll('.mini').forEach((m, i) => m.onclick = () => choose(i));
$('stopAll').onclick = () => cmd('X');
function showMotorType(t) {
  $('mtype').value = String(t);
  $('mtypeHint').innerHTML = t === 360
    ? '360&deg;: the ESP32 estimates angles from spin time. Do <b>Calibrate motors</b> (below) and <b>Set zero</b> first.'
    : '180&deg;: each motor goes to the exact angle you set and holds it. No calibration needed.';
  $('calCard').style.display = $('zeroCard').style.display = t === 360 ? '' : 'none';
}
$('mtype').onchange = () => {
  const t = $('mtype').value;
  if (!connected()) { msg('Connect first, then choose the motor type.', false); return; }
  cmd('MT ' + t);
};
showMotorType(180);
$('testAll').onclick = () => cmd('TA');
$('wiggle').onclick = () => cmd('TW');
$('home').onclick = () => { setAngles(0, 0); send(); };
$('play').onclick = () => cmd('L ' + (S.loop ? 0 : 1) + ' ' + sel);
$('zero').onclick = () => {
  const who = sel < 0 ? 'all 8 arms' : 'Arm ' + (sel + 1);
  if (confirm('Is ' + who + ' standing straight up now?')) { cmd('Z ' + sel); setAngles(0, 0); }
};
$('save').onclick = () => {
  saveMode = !saveMode;
  $('save').textContent = 'Save mode: ' + (saveMode ? 'ON - tap a P' : 'off');
  $('save').classList.toggle('on-y', saveMode);
};
document.querySelectorAll('[data-p]').forEach(btn => btn.onclick = () => {
  const i = Number(btn.dataset.p);
  if (saveMode) {
    cmd('P ' + i + ' ' + b + ' ' + t);
    saveMode = false; $('save').textContent = 'Save mode: off'; $('save').classList.remove('on-y');
    btn.textContent = 'Saved'; setTimeout(() => btn.textContent = 'P' + (i + 1), 800);
  } else { setAngles(S.presets[i][0], S.presets[i][1]); send(); }
});

// ---------- calibration ----------
let opts = '';
for (let a = 0; a < 8; a++) {
  opts += '<option value="' + (2 * a) + '">Arm ' + (a + 1) + ' - Motor 1 base (CH' + (2 * a) + ')</option>';
  opts += '<option value="' + (2 * a + 1) + '">Arm ' + (a + 1) + ' - Motor 2 top (CH' + (2 * a + 1) + ')</option>';
}
$('cm').innerHTML = opts;
const cm = () => $('cm').value;
function showCal(c) { cal = c; $('sv').textContent = c.stop; $('off').value = c.off; $('fwd').value = c.fwd; $('bk').value = c.back; }
function loadCal() { cal = null; $('sv').textContent = '-'; cmd('C ' + cm()); }
$('cm').onchange = loadCal;
$('calbox').ontoggle = () => { if ($('calbox').open) loadCal(); };
$('sm').onclick = () => cal && cmd('CS ' + cm() + ' ' + (cal.stop - 5));
$('sp').onclick = () => cal && cmd('CS ' + cm() + ' ' + (cal.stop + 5));
$('tf').onclick = () => cmd('T ' + cm() + ' 1');
$('tb').onclick = () => cmd('T ' + cm() + ' -1');
$('nm').onclick = () => cmd('N ' + cm() + ' -1');
$('np').onclick = () => cmd('N ' + cm() + ' 1');
$('calsave').onclick = async () => {
  const m = cm();
  await cmd('CO ' + m + ' ' + clampInt($('off').value, 20, 500));
  await cmd('CF ' + m + ' ' + clampInt($('fwd').value, 1, 2000));
  await cmd('CB ' + m + ' ' + clampInt($('bk').value, 1, 2000));
  if ($('toall').checked) await cmd('CA ' + m);
  else if (connected()) msg('Calibration saved for this motor', true);
};
function clampInt(v, lo, hi) { return Math.max(lo, Math.min(hi, Math.round(Number(v) || lo))); }

render();
if (onEsp32Page) {
  $('installCard').style.display = 'none';
  $('hint').textContent = 'You opened the page from the ESP32, so it connects over Wi-Fi by itself. Bluetooth and USB work from the GitHub website (https).';
  wifiStart();
}
</script>
</body>
</html>
)rawliteral";
