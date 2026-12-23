#!/usr/bin/env node
/* assemble.js — produce Source/ui/public/index.html + test-local.html from
   index.template.html by inlining:
     {{APC_CORE}}        <- templates/webview/apc-ui/apc-core.css
     {{APC_COMPONENTS}}  <- templates/webview/apc-ui/apc-components.css
     {{APC_FIT}}         <- templates/webview/apc-ui/apc-fit.js
     {{JUCE_INTEROP}}    <- JUCE webview-interop dist (import/export stripped)
   webview-008: everything ends up inline; no external css/js references.
   Usage: node Source/ui/assemble.js  (run from repo root or plugin dir)
*/
'use strict';
const fs = require('fs');
const path = require('path');

const here = __dirname;
const repoRoot = (() => {
  let d = here;
  for (let i = 0; i < 5; i++) {
    if (fs.existsSync(path.join(d, 'templates', 'webview', 'apc-ui'))) return d;
    d = path.join(d, '..');
  }
  throw new Error('repo root not found');
})();

function read(p) {
  return fs.readFileSync(p, 'utf8');
}

// Strip ES6 import/export from the interop bundle and expose window.Juce.
function stripInterop(src) {
  const lines = src.split('\n');
  const keep = [];
  let inExportBlock = false;
  for (const line of lines) {
    const t = line.trim();
    if (t.startsWith('import ')) continue;
    if (t.startsWith('export {')) { inExportBlock = true; continue; }
    if (inExportBlock) {
      if (t.startsWith('}')) inExportBlock = false;
      continue;
    }
    keep.push(line);
  }
  const body = keep.join('\n');
  return `window.Juce = (function(){
${body}
  return { getSliderState, getToggleState, getComboBoxState, getNativeFunction, getBackendResourceAddress, ControlParameterIndexUpdater };
})();`;
}

let html = read(path.join(here, 'index.template.html'));

const core = read(path.join(repoRoot, 'templates', 'webview', 'apc-ui', 'apc-core.css'));
const components = read(path.join(repoRoot, 'templates', 'webview', 'apc-ui', 'apc-components.css'));
const fit = read(path.join(repoRoot, 'templates', 'webview', 'apc-ui', 'apc-fit.js'));
const interop = stripInterop(read(path.join(repoRoot, '_tools', 'JUCE', 'modules', 'juce_gui_extra',
  'native', 'typescript', 'webview-interop', 'dist', 'index.js')));

// The page's mic list comes from the C++ catalog, the only place it is written.
const FAMS = ['lc', 'sc', 'dm', 'rm', 'sr', 'sv', 'si'];
const models = [];
for (const m of read(path.join(here, '..', 'CatalogData.h')).matchAll(
    /^    \{ "([A-Z]{2}-\d\d)", "([^"]+)",\s*Catalog::(\w\w),([^\n]*)\n\s*"([^"]+)" \}/gm)) {
  const v = m[4].split(',').map(x => x.trim()).filter(Boolean);
  models.push({ c: m[1], n: m[2], f: FAMS.indexOf(m[3]), w: parseFloat(v[v.length - 5]), d: m[5] });
}
if (models.length !== 129 || models.some(m => m.f < 0 || !(m.w >= 0 && m.w <= 1))) throw new Error('catalog: read ' + models.length + ' mics');
html = html.replace('/*__MODELS__*/', () => models.map(m => '    ' + JSON.stringify(m)).join(',\n'));

html = html
  .replace('/*__APC_CORE__*/', () => core)
  .replace('/*__APC_COMPONENTS__*/', () => components)
  .replace('/*__JUCE_INTEROP__*/', () => interop)
  .replace('/*__APC_FIT__*/', () => fit);

const outDir = path.join(here, 'public');
fs.mkdirSync(outDir, { recursive: true });
fs.writeFileSync(path.join(outDir, 'index.html'), html);

// Browser-test copy: identical (guards inside the app JS make it safe).
fs.writeFileSync(path.join(outDir, 'test-local.html'), html);

console.log('assembled ' + path.join('Source/ui/public/index.html') + ' (' + html.length + ' bytes)');
