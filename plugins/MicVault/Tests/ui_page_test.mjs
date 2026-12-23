// Runs the real MicVault standalone and works its page. Needs Node 22+.
//   node ui_page_test.mjs <MicVault.exe> [picture.png]
// Note: it leaves the standalone's saved settings as they were (the app is ended, not closed).
import { spawn } from 'node:child_process'; import { writeFileSync } from 'node:fs';
let fails = 0; const check = (ok, what) => { console.log((ok ? '  PASS  ' : '  FAIL  ') + what); if (!ok) fails++; };
const [exe, png] = process.argv.slice(2); const port = 9377;
const h = spawn(exe, [], { env: { ...process.env, WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS: `--remote-debugging-port=${port}` } });
const t0 = Date.now(); setTimeout(() => { console.log('  FAIL  not finished after 100 s'); h.kill(); process.exit(2); }, 100000).unref();
const sleep = ms => new Promise(r => setTimeout(r, ms));
let t; for (let i = 0; i < 40 && !t; i++) { await sleep(500); try { t = (await (await fetch(`http://127.0.0.1:${port}/json`)).json()).find(x => x.type === 'page'); } catch {} }
if (!t) { console.log('no page'); h.kill(); process.exit(1); }
const ws = new WebSocket(t.webSocketDebuggerUrl); await new Promise(r => ws.onopen = r);
let id = 0; const w = new Map(); ws.onmessage = m => { const d = JSON.parse(m.data); if (d.method === 'Runtime.exceptionThrown') check(false, 'page error ' + JSON.stringify(d.params.exceptionDetails).slice(0,900)); w.get(d.id)?.(d.result); };
const cmd = (method, params = {}) => new Promise(r => { w.set(++id, r); ws.send(JSON.stringify({ id, method, params })); });
const ev = async e => (await cmd('Runtime.evaluate', { expression: e, returnByValue: true, awaitPromise: true })).result?.value;
await cmd('Runtime.enable'); await sleep(2500);
const snap = async n => { const s = await cmd('Page.captureScreenshot', { format: 'png' }); writeFileSync(n, Buffer.from(s.data, 'base64')); };
const at = async s => JSON.parse(await ev(`(()=>{const r=document.querySelector(${JSON.stringify(s)})?.getBoundingClientRect();return JSON.stringify(r?{x:r.x+r.width/2,y:r.y+r.height/2}:null)})()`));
const mouse = (type, x, y, buttons = 1) => cmd('Input.dispatchMouseEvent', { type, x, y, button: 'left', buttons, clickCount: 1 });
const click = async s => { const r = await at(s); await mouse('mousePressed', r.x, r.y); await mouse('mouseReleased', r.x, r.y, 0); await sleep(200); };
const drag = async (s, dy) => { const r = await at(s); await mouse('mousePressed', r.x, r.y); for (const k of [.5, 1]) await mouse('mouseMoved', r.x, r.y + dy * k); await mouse('mouseReleased', r.x, r.y + dy, 0); await sleep(200); };
const text = id => ev(`document.getElementById('ctl-${id}').textContent.trim()`);
const on = id => ev(`document.getElementById('ctl-${id}').getAttribute('aria-checked')`);
const rows = await ev("document.getElementById('ctl-micLocker').innerText.match(/(LC|SC|DM|RM|SR|SV|SI)-\\d\\d/g).length");
check(rows === 129, 'locker lists 128 microphones and Reference Direct (' + rows + ')');
for (const id of ['pattern', 'axis', 'proximityEQ', 'pad', 'outputGain', 'colour', 'oacPattern', 'onDist', 'offDist']) {
  const a = await text(id); await drag(`#ctl-${id} .apc-knob-dial`, id === 'pad' ? 50 : -50); const b = await text(id); check(a !== b, `${id}: ${a} -> ${b}`);
}
{ const a = await text('mix'); await drag('#ctl-mix .apc-fader-cap', 60); const b = await text('mix'); check(a !== b, `mix: ${a} -> ${b}`); }
{ const a = await text('lowCut'); await click('#ctl-lowCut .apc-flip-cap'); const b = await text('lowCut'); check(a !== b, `lowCut: ${a} -> ${b}`); }
for (const id of ['phaseInvert', 'oacEnable', 'oacAuto', 'oacReverse']) { const a = await on(id); await click('#ctl-' + id); const b = await on(id); check(a !== b, `${id}: ${a} -> ${b}`); }
for (const [chip, code] of [['Drums', 'RM-01'], ['Voiceover', 'DM-02'], ['Guitar', 'DM-08'], ['Stage', 'SV-01'], ['Vocals', 'LC-01']]) { await click('#ctl-chip' + chip); const t = await text('modelScreen'); check(t.startsWith(code), `${chip} -> ${t}`); }
for (const [fam, last] of [['SV', 'SV-32'], ['SI', 'SI-32']]) { await click('#ctl-chip' + fam); const n = await ev("document.querySelectorAll('#ctl-micLocker .mv-row').length"); await ev("document.querySelector('#ctl-micLocker > :last-child').scrollIntoView()"); await click('#ctl-micLocker > :last-child'); const t = await text('modelScreen'); check(n === 32 && t.startsWith(last), `${fam}: ${n} mics, last -> ${t}`); }
if (png) await snap(png.replace('.png', '-stage.png'));
await click('#ctl-chipRM'); await click('#ctl-micLocker > :last-child'); { const t = await text('modelScreen'); check(t.startsWith('RM-10'), 'picking the last ribbon -> ' + t); }
await click('#ctl-native'); check((await text('pattern')).startsWith('100%'), 'NATIVE sets a figure-8: ' + await text('pattern'));
if (png) await snap(png);
ws.close(); h.kill(); console.log(fails ? fails + ' FAILED' : 'ALL PASSED', Math.round((Date.now() - t0) / 1000) + ' s'); process.exit(fails ? 1 : 0);
