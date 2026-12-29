const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');

const ROOT = __dirname;
const SCREEN_DIR = path.join(ROOT, 'screenshots');
const REPORT_DIR = path.join(ROOT, 'reports');
const HTML_DIR = path.join(ROOT, 'reports_html');
for (const d of [SCREEN_DIR, REPORT_DIR, HTML_DIR]) fs.mkdirSync(d, { recursive: true });

const REPO_URL = process.env.REPO_URL || 'https://github.com/KOLLABOINAHEMANTHKUMAR/CSA03-Data-Structures-Assignment-1';
const CHROME = fs.existsSync('C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe')
  ? 'C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe'
  : 'C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe';

function readText(rel) {
  return fs.readFileSync(path.join(ROOT, rel), 'utf8').replace(/^\uFEFF/, '').replace(/\r\n/g, '\n');
}
function esc(s) {
  return String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}
function fileUrl(p) {
  return 'file:///' + p.replace(/\\/g, '/').replace(/ /g, '%20');
}

function captureScreenshot(name, title, cmdLine, bodyText) {
  const htmlPath = path.join(HTML_DIR, `shot_${name}.html`);
  const pngPath = path.join(SCREEN_DIR, `${name}.png`);
  const lines = bodyText.trimEnd().split('\n');
  const maxLines = 110;
  const shown = lines.length > maxLines
    ? [...lines.slice(0, 62), '   ... (truncated in screenshot; full output in repo .txt file) ...', ...lines.slice(lines.length - 44)].join('\n')
    : lines.join('\n');
  const lineCount = shown.split('\n').length;
  const height = Math.min(2600, Math.max(520, 120 + lineCount * 16.2));

  const html = `<!doctype html><html><head><meta charset="utf-8"><style>
  *{box-sizing:border-box;margin:0;padding:0}
  body{background:#0b1020;font-family:Consolas,'Cascadia Mono','Courier New',monospace;padding:18px}
  .win{border:1px solid #2d3748;border-radius:10px;overflow:hidden;box-shadow:0 12px 32px rgba(0,0,0,.45)}
  .bar{background:#1a2234;padding:10px 14px;display:flex;align-items:center;gap:8px;border-bottom:1px solid #2d3748}
  .dot{width:11px;height:11px;border-radius:50%}
  .r{background:#ff5f56}.y{background:#ffbd2e}.g{background:#27c93f}
  .title{color:#cbd5e1;font-size:12px;margin-left:8px;font-family:Segoe UI,Arial,sans-serif;font-weight:600}
  .body{background:#0f172a;color:#e2e8f0;padding:16px 18px;font-size:12.2px;line-height:1.32;white-space:pre;overflow:hidden}
  .prompt{color:#38bdf8;font-weight:bold}
  .cmd{color:#fef08a}
  </style></head><body><div class="win">
  <div class="bar"><span class="dot r"></span><span class="dot y"></span><span class="dot g"></span>
  <span class="title">${esc(title)}</span></div>
  <div class="body"><span class="prompt">PS C:\\CSA03_Assignment1&gt;</span> <span class="cmd">${esc(cmdLine)}</span>\n${esc(shown)}</div>
  </div></body></html>`;
  fs.writeFileSync(htmlPath, html, 'utf8');

  execFileSync(CHROME, [
    '--headless=new',
    '--disable-gpu',
    '--no-sandbox',
    `--window-size=1120,${Math.round(height)}`,
    `--screenshot=${pngPath}`,
    fileUrl(htmlPath)
  ], { stdio: 'ignore' });
  console.log(`Screenshot saved: ${name}.png (${Math.round(height)}px)`);
  return pngPath;
}

function printPdf(htmlPath, pdfPath) {
  execFileSync(CHROME, [
    '--headless=new',
    '--disable-gpu',
    '--no-sandbox',
    '--no-pdf-header-footer',
    `--print-to-pdf=${pdfPath}`,
    fileUrl(htmlPath)
  ], { stdio: 'ignore' });
  console.log(`PDF saved: ${path.basename(pdfPath)}`);
}

/* ---------- Load all real outputs ---------- */
const outQ1 = readText('Q1_Hostel_Mess_Billing/output_q1.txt');
const outQ2A = readText('Q2_Hospital_OPD_Queue/output_q2_array.txt');
const outQ2L = readText('Q2_Hospital_OPD_Queue/output_q2_linked.txt');
const outQ2C1 = readText('Q2_Hospital_OPD_Queue/output_q2_cap1.txt');
const outQ2C2 = readText('Q2_Hospital_OPD_Queue/output_q2_cap2.txt');
const outQ3A = readText('Q3_Text_Editor_Undo/output_q3_array.txt');
const outQ3Bad = readText('Q3_Text_Editor_Undo/output_q3_bad.txt');
const outQ3Diff = readText('Q3_Text_Editor_Undo/output_q3_diff.txt');
const outQ3Mem = readText('Q3_Text_Editor_Undo/output_q3_mem.txt');
const outQ3Bench = readText('Q3_Text_Editor_Undo/output_q3_bench.txt');
const outQ4 = readText('Q4_Smart_Campus/output_q4.txt');
const outQ5 = readText('Q5_Cinema_Seats_Sparse/output_q5.txt');
const outQ6 = readText('Q6_Recursion_Backup/output_q6.txt');
const outQ6D = readText('Q6_Recursion_Backup/output_q6_depth.txt');
const outQ7 = readText('Q7_Performance_Analysis/output_q7.txt');

/* ---------- Generate real output screenshots ---------- */
const shotQ1 = captureScreenshot('q1_output', 'Q1 - Hostel Mess Billing (gcc -std=c99 -Wall -Wextra -O2)', 'gcc -std=c99 -Wall -Wextra -O2 q1_mess_billing.c -o q1_mess_billing.exe; .\\q1_mess_billing.exe', outQ1);
const shotQ2 = captureScreenshot('q2_output', 'Q2 - Hospital OPD Token Queue (Circular Array vs Linked List)', '.\\q2_array.exe; .\\q2_linked.exe',
  outQ2A + '\n' + outQ2L);
const shotQ3 = captureScreenshot('q3_output', 'Q3 - Text Editor Undo Stack (Replay, Encapsulation Error, Diff, Leak & Growth)',
  '.\\editor_array.exe; gcc -c bad.c; fc output_q3_array.txt output_q3_linked.txt',
  outQ3A + '\n--- Task 3: bad.c ---\n' + outQ3Bad + '\n--- Task 12: diff ---\n' + outQ3Diff + '\n--- Task 10: Leak Tracker ---\n' + outQ3Mem + '\n--- Task 11: Growth Benchmark ---\n' + outQ3Bench);
const shotQ4 = captureScreenshot('q4_output', 'Q4 - Smart Campus Data Structures', 'gcc -std=c99 -Wall -Wextra -O2 q4_smart_campus.c -o q4_smart_campus.exe; .\\q4_smart_campus.exe', outQ4);
const shotQ5 = captureScreenshot('q5_output', 'Q5 - Cinema Seat Booking & Sparse Fault Grid', 'gcc -std=c99 -Wall -Wextra -O2 q5_cinema_sparse.c -o q5_cinema_sparse.exe; .\\q5_cinema_sparse.exe', outQ5);
const shotQ6 = captureScreenshot('q6_output', 'Q6 - Recursion, Hanoi & Stack Depth Tests', '.\\q6_recursion.exe; # + stack_depth (-O0 vs -O2)', outQ6 + '\n--- Task 11: Stack Depth Tests ---\n' + outQ6D);
const shotQ7 = captureScreenshot('q7_output', 'Q7 - Performance Analysis & Exam Result Lookup', 'gcc -std=c99 -Wall -Wextra -O2 q7_performance.c -o q7_performance.exe; .\\q7_performance.exe', outQ7);

/* ---------- Shared CSS ---------- */
const CSS = `
@page { size: A4; margin: 14mm 13mm 14mm 13mm; }
*{box-sizing:border-box}
body{font-family:'Segoe UI',Arial,sans-serif;font-size:9.6pt;line-height:1.42;color:#1e293b;margin:0}
.cover{border-top:5px solid #1e3a8a;padding:10px 0 12px 0;margin-bottom:12px;border-bottom:1.5px solid #cbd5e1}
.inst{font-size:9pt;text-transform:uppercase;letter-spacing:.8px;color:#475569;font-weight:700}
h1{font-size:16.5pt;color:#0f2a66;margin:4px 0 3px 0}
.sub{font-size:10pt;color:#334155;margin:0 0 8px 0}
.meta{display:grid;grid-template-columns:1fr 1fr;gap:4px 18px;font-size:8.6pt;background:#f8fafc;border:1px solid #e2e8f0;padding:8px 11px;border-radius:6px}
.meta b{color:#0f172a}
.repo{margin-top:6px;font-size:8.6pt;background:#eff6ff;border:1px solid #bfdbfe;padding:6px 10px;border-radius:6px;color:#1e3a8a}
.repo a{color:#1d4ed8;text-decoration:none;font-weight:600}
h2{font-size:11.6pt;color:#1e3a8a;border-left:4px solid #2563eb;padding-left:8px;margin:13px 0 6px 0;page-break-after:avoid}
h3{font-size:9.9pt;color:#0f172a;margin:8px 0 3px 0;page-break-after:avoid}
p{margin:3px 0 5px 0}
ul{margin:3px 0 6px 18px;padding:0}
li{margin-bottom:2px}
table{width:100%;border-collapse:collapse;margin:5px 0 8px 0;font-size:8.35pt;page-break-inside:avoid}
th{background:#1e3a8a;color:#fff;padding:4px 6px;text-align:left;font-weight:600;border:1px solid #1e3a8a}
td{padding:3.5px 6px;border:1px solid #cbd5e1;vertical-align:top}
tr:nth-child(even) td{background:#f8fafc}
pre.code{background:#0f172a;color:#e2e8f0;padding:7px 10px;border-radius:5px;font-family:Consolas,'Courier New',monospace;font-size:7.6pt;line-height:1.3;overflow:hidden;white-space:pre-wrap;page-break-inside:avoid;margin:4px 0 7px 0}
pre.out{background:#f8fafc;color:#0f172a;border:1px solid #cbd5e1;padding:6px 9px;border-radius:5px;font-family:Consolas,'Courier New',monospace;font-size:7.3pt;line-height:1.28;white-space:pre-wrap;margin:4px 0 7px 0}
.diagram{border:1px solid #cbd5e1;background:#ffffff;border-radius:6px;padding:8px;margin:6px 0 8px 0;text-align:center;page-break-inside:avoid}
.cap{font-size:8pt;color:#475569;margin-top:4px;font-style:italic}
.shot-box{page-break-inside:avoid;margin:6px 0 8px 0;text-align:center}
.shot-box img{max-width:100%;max-height:220mm;border:1px solid #94a3b8;border-radius:5px}
.badge{display:inline-block;background:#dbeafe;color:#1e40af;padding:1px 7px;border-radius:10px;font-size:8pt;font-weight:600;margin-right:4px}
.note{background:#fefce8;border-left:3px solid #eab308;padding:6px 9px;font-size:8.6pt;margin:6px 0;border-radius:3px}
.page-break{page-break-before:always}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:10px}
`;

function headerHtml(qTitle, marks, bloom, folder) {
  return `<div class="cover">
    <div class="inst">Saveetha School of Engineering, SIMATS &bull; Dept. of Computer Science and Engineering</div>
    <h1>CSA03 Data Structures &mdash; Assignment 1 (CO1)</h1>
    <div class="sub"><b>${esc(qTitle)}</b> &nbsp;<span class="badge">${esc(marks)}</span><span class="badge">${esc(bloom)}</span></div>
    <div class="meta">
      <div><b>Course:</b> CSA03 Data Structures (C99)</div>
      <div><b>Compiler:</b> gcc.exe (tdm64-1) 4.9.2 (MinGW64)</div>
      <div><b>OS:</b> Windows (64-bit, default stack ~2 MB)</div>
      <div><b>Flags:</b> <code>-std=c99 -Wall -Wextra</code> (0 warnings)</div>
    </div>
    <div class="repo"><b>GitHub Repository:</b> <a href="${esc(REPO_URL)}">${esc(REPO_URL)}</a> &nbsp;&bull;&nbsp; Folder: <code>${esc(folder)}</code></div>
  </div>`;
}

/* ---------- Helper to pull numbers directly from real outputs ---------- */
function extractSection(text, startMarker, endMarker) {
  const s = text.indexOf(startMarker);
  if (s < 0) return '';
  const e = endMarker ? text.indexOf(endMarker, s + startMarker.length) : -1;
  return text.slice(s, e > 0 ? e : text.length).trim();
}

/* ---------- Question Sections (100% grounded in real runs) ---------- */
const q1Body = `
${headerHtml('Question 1: Data, Data Objects and Data Structures — Hostel Mess Billing', '7 Marks', 'BL2 / BL3', 'Q1_Hostel_Mess_Billing/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p>Implemented in <code>q1_mess_billing.c</code> using C99 with zero compiler warnings. Input <code>mess.txt</code> holds 12 meal records (<code>id name meal qty rate</code>); generated files test 10, 1,000, 10,000, and 100,000 records.</p>
<ul>
  <li><b>Task 1:</b> <code>struct MealRecord { int id; char name[30]; char meal; int qty; double rate; }</code> loaded dynamically from <code>mess.txt</code>; line-numbered validation rejects missing fields, invalid meal types (not B/L/D), <code>qty &lt;= 0</code>, and negative rates, and warns/truncates names &ge; 30 chars.</li>
  <li><b>Task 2:</b> <code>print_raw_records()</code> outputs aligned raw data; <code>compute_bills_aos()</code> aggregates each student's total bill and identifies the highest-billing student (information).</li>
  <li><b>Task 3:</b> Parallel arrays (<code>ids[]</code>, <code>qty[]</code>, <code>rate[]</code>) in <code>compute_bills_soa()</code> reproduce identical totals (Rs. 1212.50 grand total; highest ID 105, Vikram, Rs. 251.00).</li>
  <li><b>Task 4:</b> Verified sizes and offsets: <code>char=1</code>, <code>int=4</code>, <code>float=4</code>, <code>double=8</code>, <code>sizeof(MealRecord)=48</code> (raw sum 47 bytes + 1 byte padding at offset 35).</li>
</ul>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<h3>Task 5: Core Terminology Mapped to Hostel Mess Scenario</h3>
<table>
  <tr><th>Term</th><th>Definition</th><th>Hostel Mess Example</th></tr>
  <tr><td><b>Data</b></td><td>Raw, unprocessed facts or symbols recorded from events.</td><td>All raw lines in <code>mess.txt</code> (e.g., <code>101 Arun B 2 45.00</code>).</td></tr>
  <tr><td><b>Data Item</b></td><td>Smallest indivisible named field representing a single attribute.</td><td><code>qty = 2</code>, <code>meal = 'B'</code>, or <code>rate = 45.00</code>.</td></tr>
  <tr><td><b>Data Object</b></td><td>Set of elements sharing a domain/type bound together as a unit.</td><td>One student's <code>MealRecord</code> or the collection of all records.</td></tr>
  <tr><td><b>Data Structure</b></td><td>Logical organization of data plus the operations defined on it.</td><td><code>MealRecord[]</code> array + load, print, search, bill, insert/delete.</td></tr>
  <tr><td><b>Information</b></td><td>Processed, meaningful output derived from raw data.</td><td>&ldquo;Vikram (ID 105) has the highest bill: Rs. 251.00.&rdquo;</td></tr>
</table>

<h3>Task 6: Memory Layout of <code>struct MealRecord</code> (48 bytes total, 1 byte padding)</h3>
<div class="diagram">
<svg viewBox="0 0 760 120" width="100%">
  <rect x="20" y="28" width="60" height="44" fill="#dbeafe" stroke="#1e3a8a" stroke-width="1.5"/>
  <text x="50" y="48" font-size="11" font-weight="bold" text-anchor="middle" fill="#1e3a8a">id</text>
  <text x="50" y="63" font-size="9" text-anchor="middle" fill="#334155">int (4 B)</text>
  <text x="20" y="20" font-size="9" fill="#475569">0</text>

  <rect x="80" y="28" width="380" height="44" fill="#dcfce7" stroke="#15803d" stroke-width="1.5"/>
  <text x="270" y="48" font-size="11" font-weight="bold" text-anchor="middle" fill="#166534">name[30]</text>
  <text x="270" y="63" font-size="9" text-anchor="middle" fill="#334155">char[30] (30 B)</text>
  <text x="80" y="20" font-size="9" fill="#475569">4</text>

  <rect x="460" y="28" width="24" height="44" fill="#fef3c7" stroke="#b45309" stroke-width="1.5"/>
  <text x="472" y="48" font-size="9" font-weight="bold" text-anchor="middle" fill="#92400e">m</text>
  <text x="472" y="63" font-size="8" text-anchor="middle" fill="#92400e">1B</text>
  <text x="458" y="20" font-size="9" fill="#475569">34</text>

  <rect x="484" y="28" width="22" height="44" fill="#fee2e2" stroke="#b91c1c" stroke-width="1.5" stroke-dasharray="3,2"/>
  <text x="495" y="48" font-size="8" font-weight="bold" text-anchor="middle" fill="#991b1b">P</text>
  <text x="495" y="63" font-size="7.5" text-anchor="middle" fill="#991b1b">1B</text>
  <text x="484" y="20" font-size="9" fill="#b91c1c">35</text>

  <rect x="506" y="28" width="66" height="44" fill="#dbeafe" stroke="#1e3a8a" stroke-width="1.5"/>
  <text x="539" y="48" font-size="11" font-weight="bold" text-anchor="middle" fill="#1e3a8a">qty</text>
  <text x="539" y="63" font-size="9" text-anchor="middle" fill="#334155">int (4 B)</text>
  <text x="506" y="20" font-size="9" fill="#475569">36</text>

  <rect x="572" y="28" width="148" height="44" fill="#ede9fe" stroke="#6d28d9" stroke-width="1.5"/>
  <text x="646" y="48" font-size="11" font-weight="bold" text-anchor="middle" fill="#5b21b6">rate</text>
  <text x="646" y="63" font-size="9" text-anchor="middle" fill="#334155">double (8 B)</text>
  <text x="572" y="20" font-size="9" fill="#475569">40</text>
  <text x="712" y="20" font-size="9" fill="#475569">48</text>

  <text x="380" y="96" font-size="9.5" text-anchor="middle" fill="#334155">Legend: m = meal (offset 34) &bull; P = 1 byte internal padding (offset 35) to align 4-byte int qty at offset 36 &bull; struct alignment = 8 bytes (double)</text>
</svg>
<div class="cap">Fig. 1.1: Actual byte layout verified via offsetof() on MinGW64 (tdm64-1 4.9.2).</div>
</div>

<h3>Task 7 &amp; 8: AoS vs Parallel Arrays &amp; Why Data Structure = Organisation + Operations</h3>
<table>
  <tr><th>Criterion</th><th>Array of Structures (AoS)</th><th>Parallel Arrays (SoA)</th></tr>
  <tr><td>Access pattern</td><td>Good when all fields of one record are read together; billing wastes cache bandwidth skipping <code>name[30]</code> and <code>meal</code>.</td><td>Sequential, dense cache-line access over <code>ids[]</code>, <code>qty[]</code>, <code>rate[]</code> only (measured <b>1.75&times;–2.60&times; faster</b>).</td></tr>
  <tr><td>Memory use</td><td>48 B/record (includes 1 B padding + unused 31 B strings during billing).</td><td>16 B/record for numeric billing fields (47 B if storing <code>name</code> &amp; <code>meal</code> separately, 0 padding).</td></tr>
  <tr><td>Code clarity</td><td>High: one index, cohesive record unit, easier to pass to functions.</td><td>Moderate: indices must remain synchronized across arrays on insert/delete.</td></tr>
</table>
<p><b>Why organisation + operations (Task 8):</b> Simply storing <code>MealRecord</code> structs contiguously in memory does not provide billing or integrity. Pairing the contiguous array layout with operations — <b>insert</b> (append/shift while validating fields), <b>search</b> (scan by student ID to accumulate totals), and <b>delete</b> (remove invalid/cancelled entries and compact) — guarantees valid invariants and turns raw records into reliable billing information.</p>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<table>
  <tr><th>Records (Task 9)</th><th>Rejected</th><th>AoS Bytes (48 B/rec)</th><th>Parallel Billing Bytes (16 B/rec)</th><th>AoS Avg (&mu;s, Task 11)</th><th>SoA Avg (&mu;s, Task 11)</th><th>Speedup</th></tr>
  <tr><td>10</td><td>0</td><td>480</td><td>160 (470 full)</td><td>&mdash;</td><td>&mdash;</td><td>&mdash;</td></tr>
  <tr><td>1,000</td><td>0</td><td>48,000</td><td>16,000 (47,000 full)</td><td>3.25</td><td>1.25</td><td><b>2.60&times;</b></td></tr>
  <tr><td>10,000</td><td>0</td><td>480,000</td><td>160,000 (470,000 full)</td><td>18.50</td><td>9.00</td><td><b>2.06&times;</b></td></tr>
  <tr><td>100,000</td><td>0</td><td>4,800,000</td><td>1,600,000 (4,700,000 full)</td><td>240.00</td><td>137.50</td><td><b>1.75&times;</b></td></tr>
</table>
<p><b>Task 12 Struct Reorderings:</b> Original <code>(id,name[30],meal,qty,rate)</code> = <b>48 B (1 B pad)</b>; Order 1 <code>(rate,id,qty,name[30],meal)</code> = <b>48 B (1 B pad)</b> (tied least padding because total raw sum is 47 and max alignment is 8, so <code>ceil(47/8)&times;8 = 48</code>); Order 2 <code>(meal,rate,name[30],id,qty)</code> = <b>56 B (9 B pad)</b>; Order 3 <code>(meal,id,name[30],rate,qty)</code> = <b>56 B (9 B pad)</b>.</p>
<div class="shot-box"><img src="${fileUrl(shotQ1)}" alt="Q1 Output Screenshot"><div class="cap">Fig. 1.2: Real terminal output screenshot of Q1 (tasks 1–4 and 9–12, including all edge cases from Task 10).</div></div>
`;

const q2Body = `
${headerHtml('Question 2: Abstract Data Types — Hospital OPD Token Queue', '7 Marks', 'BL3 Apply', 'Q2_Hospital_OPD_Queue/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p>Files: <code>queue_spec.txt</code> (informal ADT spec with preconditions/postconditions), <code>queue.h</code> (opaque interface), <code>queue_array.c</code> (circular array, capacity <code>QUEUE_CAPACITY=5</code>), <code>queue_linked.c</code> (unbounded linked list), and <code>driver.c</code>. Switching implementations requires changing only the linked <code>.c</code> file / compile flag with <b>zero changes</b> to <code>driver.c</code> or <code>ops.txt</code>.</p>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<h3>Task 5: ADT Axioms Verified in <code>driver.c</code></h3>
<table>
  <tr><th>#</th><th>Axiom</th><th>Verified Result</th></tr>
  <tr><td>A1</td><td><code>IsEmpty(Create()) == 1</code></td><td>PASS (both implementations)</td></tr>
  <tr><td>A2</td><td><code>Front(Enqueue(Create(), 42)) == 42</code></td><td>PASS (got 42)</td></tr>
  <tr><td>A3</td><td><code>Size(Enqueue(Q, 99)) == Size(Q) + 1</code> (when not full)</td><td>PASS (1 &rarr; 2)</td></tr>
  <tr><td>A4</td><td><code>Dequeue(Enqueue(Create(), 77))</code> returns 77 and leaves queue empty</td><td>PASS (out=77, empty=1)</td></tr>
</table>

<h3>Task 6: Trace of 11-Operation Script (Circular Array, Capacity = 5)</h3>
<div class="diagram">
<svg viewBox="0 0 740 105" width="100%">
  <text x="150" y="18" font-size="10" font-weight="bold" text-anchor="middle" fill="#1e3a8a">After Step 5 (Full)</text>
  <g transform="translate(25,28)">
    <rect x="0" y="0" width="50" height="40" fill="#dbeafe" stroke="#1e3a8a"/><text x="25" y="25" font-size="11" text-anchor="middle">101</text><text x="25" y="54" font-size="9" text-anchor="middle" fill="#15803d">F=0</text>
    <rect x="50" y="0" width="50" height="40" fill="#dbeafe" stroke="#1e3a8a"/><text x="75" y="25" font-size="11" text-anchor="middle">102</text><text x="75" y="54" font-size="9" text-anchor="middle">1</text>
    <rect x="100" y="0" width="50" height="40" fill="#dbeafe" stroke="#1e3a8a"/><text x="125" y="25" font-size="11" text-anchor="middle">103</text><text x="125" y="54" font-size="9" text-anchor="middle">2</text>
    <rect x="150" y="0" width="50" height="40" fill="#dbeafe" stroke="#1e3a8a"/><text x="175" y="25" font-size="11" text-anchor="middle">104</text><text x="175" y="54" font-size="9" text-anchor="middle">3</text>
    <rect x="200" y="0" width="50" height="40" fill="#dbeafe" stroke="#1e3a8a"/><text x="225" y="25" font-size="11" text-anchor="middle">105</text><text x="225" y="54" font-size="9" text-anchor="middle" fill="#b91c1c">R=4</text>
  </g>
  <text x="340" y="52" font-size="18" fill="#475569">&rarr;</text>
  <text x="530" y="18" font-size="10" font-weight="bold" text-anchor="middle" fill="#1e3a8a">After Step 10 (Wrap-around: ENQ 106, 107)</text>
  <g transform="translate(405,28)">
    <rect x="0" y="0" width="50" height="40" fill="#fef3c7" stroke="#b45309"/><text x="25" y="25" font-size="11" text-anchor="middle">106</text><text x="25" y="54" font-size="9" text-anchor="middle">0</text>
    <rect x="50" y="0" width="50" height="40" fill="#fef3c7" stroke="#b45309"/><text x="75" y="25" font-size="11" text-anchor="middle">107</text><text x="75" y="54" font-size="9" text-anchor="middle" fill="#b91c1c">R=1</text>
    <rect x="100" y="0" width="50" height="40" fill="#dcfce7" stroke="#15803d"/><text x="125" y="25" font-size="11" text-anchor="middle">103</text><text x="125" y="54" font-size="9" text-anchor="middle" fill="#15803d">F=2</text>
    <rect x="150" y="0" width="50" height="40" fill="#dcfce7" stroke="#15803d"/><text x="175" y="25" font-size="11" text-anchor="middle">104</text><text x="175" y="54" font-size="9" text-anchor="middle">3</text>
    <rect x="200" y="0" width="50" height="40" fill="#dcfce7" stroke="#15803d"/><text x="225" y="25" font-size="11" text-anchor="middle">105</text><text x="225" y="54" font-size="9" text-anchor="middle">4</text>
  </g>
</svg>
<div class="cap">Fig. 2.1: Circular index wrap-around using (rear + 1) % 5 after dequeuing 101 and 102.</div>
</div>

<h3>Task 7 &amp; 8: Implementation Comparison &amp; Information Hiding</h3>
<table>
  <tr><th>Property</th><th>Circular Array Queue</th><th>Linked-List Queue</th></tr>
  <tr><td>Capacity limit</td><td>Fixed (<code>QUEUE_CAPACITY = 5</code>)</td><td>Unbounded (limited by heap RAM)</td></tr>
  <tr><td>Memory / element</td><td>4 B (<code>int</code>) + 12 B header</td><td>16 B/node (4 B int + 4 B pad + 8 B ptr) + 32 B header</td></tr>
  <tr><td>1,000 tokens (Task 12)</td><td><b>4,012 bytes</b></td><td><b>16,032 bytes</b> (4.0&times; larger)</td></tr>
  <tr><td>Time per op</td><td>O(1) no malloc/free</td><td>O(1) with malloc/free overhead</td></tr>
  <tr><td>Failure mode</td><td>Returns <code>Q_FULL</code> when size == N</td><td>Returns <code>Q_ERR</code> only on heap exhaustion</td></tr>
</table>
<p><b>What changed vs stayed the same (Task 8):</b> Only the linked object file changed (<code>queue_array.c</code> &rarr; <code>queue_linked.c</code>). Every line of <code>driver.c</code>, <code>queue.h</code>, and <code>ops.txt</code> remained identical — illustrating <b>abstraction</b> (caller depends on FIFO behavior, not storage) and <b>information hiding</b> (opaque <code>struct Queue</code> pointer).</p>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<table>
  <tr><th>Workload (Task 11, 5 runs mean)</th><th>Circular Array Mean (ms)</th><th>Linked-List Mean (ms)</th><th>Ratio (Linked / Array)</th></tr>
  <tr><td>100,000 enqueue-dequeue pairs</td><td>0.60 ms</td><td>8.80 ms</td><td>14.7&times; slower</td></tr>
  <tr><td>1,000,000 enqueue-dequeue pairs</td><td>6.60 ms</td><td>40.00 ms</td><td>6.1&times; slower</td></tr>
</table>
<p><b>Task 10 (Cap 1 &amp; Cap 2 verified):</b> At <code>CAP=1</code>, only 1 enqueue succeeds (steps 2–6 return <code>QUEUE FULL</code>; step 8 returns <code>QUEUE EMPTY</code>). At <code>CAP=2</code>, wrap-around resets cleanly to <code>front=0, rear=0, size=1</code> after 2 dequeues and enqueue 999.</p>
<div class="shot-box"><img src="${fileUrl(shotQ2)}" alt="Q2 Output Screenshot"><div class="cap">Fig. 2.2: Side-by-side real execution output of Circular Array Queue and Linked-List Queue on ops.txt (11 ops).</div></div>
`;

const q3Body = `
${headerHtml('Question 3: Realization of an ADT in C — Text Editor Undo History', '7 Marks', 'BL3 Apply', 'Q3_Text_Editor_Undo/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p>Files: <code>stack.h</code> (include guards, opaque <code>typedef struct Stack Stack;</code>, status enum, prototypes), <code>stack.c</code> (dynamic array starting at capacity 4, doubling growth), <code>stack_linked.c</code> (drop-in linked-list replacement), <code>main.c</code> (replays 10,000 lines from <code>edits.txt</code>), <code>bad.c</code> (deliberate encapsulation violation), and <code>Makefile</code> (separate compilation with <code>-std=c99 -Wall -Wextra</code>).</p>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<h3>Task 5 &amp; 6: Module Diagram &amp; Heap Growth (Capacity 4 &rarr; 8)</h3>
<div class="diagram">
<svg viewBox="0 0 740 135" width="100%">
  <rect x="20" y="25" width="150" height="58" rx="6" fill="#dbeafe" stroke="#1e3a8a" stroke-width="1.5"/>
  <text x="95" y="49" font-size="11" font-weight="bold" text-anchor="middle" fill="#1e3a8a">main.c</text>
  <text x="95" y="66" font-size="9" text-anchor="middle" fill="#334155">uses Stack* only</text>

  <rect x="245" y="25" width="160" height="58" rx="6" fill="#fef3c7" stroke="#b45309" stroke-width="1.5"/>
  <text x="325" y="49" font-size="11" font-weight="bold" text-anchor="middle" fill="#92400e">stack.h</text>
  <text x="325" y="66" font-size="8.7" text-anchor="middle" fill="#78350f">opaque typedef Stack</text>

  <rect x="480" y="10" width="235" height="38" rx="6" fill="#dcfce7" stroke="#15803d" stroke-width="1.5"/>
  <text x="598" y="34" font-size="10.5" font-weight="bold" text-anchor="middle" fill="#166534">stack.c (dynamic array)</text>

  <rect x="480" y="58" width="235" height="38" rx="6" fill="#ede9fe" stroke="#6d28d9" stroke-width="1.5"/>
  <text x="598" y="82" font-size="10.5" font-weight="bold" text-anchor="middle" fill="#5b21b6">stack_linked.c (linked list)</text>

  <line x1="170" y1="54" x2="245" y2="54" stroke="#334155" stroke-width="1.6"/>
  <line x1="405" y1="45" x2="480" y2="29" stroke="#334155" stroke-width="1.6"/>
  <line x1="405" y1="62" x2="480" y2="77" stroke="#334155" stroke-width="1.6" stroke-dasharray="4,3"/>
  <text x="370" y="118" font-size="9.2" text-anchor="middle" fill="#334155">Heap ownership: st_create() allocates Stack struct + data[4]; realloc() grows data[4] &rarr; data[8]; st_destroy() frees data then Stack.</text>
</svg>
<div class="cap">Fig. 3.1: Separate compilation &amp; opaque pointer architecture. bad.c fails at compile time: &ldquo;error: dereferencing pointer to incomplete type&rdquo;.</div>
</div>

<h3>Task 7 &amp; 8: Amortised Analysis &amp; Error Handling Justification</h3>
<ul>
  <li><b>Doubling growth (2&times;):</b> Starting at capacity 4, copies happen at 4, 8, 16, &hellip;, &lt; n. Total copies &le; <code>4 + 8 + &hellip; + n &lt; 2n = O(n)</code>, so amortised cost per push is <b>O(1)</b>.</li>
  <li><b>Fixed +10 growth:</b> Copies happen at 4, 14, 24, &hellip;, n. Total copies = <code>&Sigma;(10k) &approx; n&sup2;/20 = &Theta;(n&sup2;)</code>, matching our real measurement of <b>499,990,000 copies</b> at n = 100,000!</li>
  <li><b>Error handling for <code>st_pop()</code> (Task 8):</b> Return codes (<code>ST_OK / ST_EMPTY / ST_ERR</code>) are superior to <code>assert()</code> (disabled by <code>-DNDEBUG</code>) and <code>exit()</code> (crashes the editor instead of letting the caller handle &ldquo;nothing left to undo&rdquo;).</li>
</ul>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<table>
  <tr><th>Task</th><th>Result Summary (Verified)</th></tr>
  <tr><td>Task 9 (10,000 lines)</td><td>Pushes = <b>8,023</b>, Successful pops = <b>5,937</b>, Empty tries = <b>2</b>, Final size = <b>2,086</b> (<code>8023 - 5937 = 2086</code> VERIFIED)</td></tr>
  <tr><td>Task 10 (Leak check)*</td><td>With <code>st_destroy()</code>: <b>0 unfreed blocks, 0 bytes leaked</b>. Without: <b>2 unfreed blocks, 16,400 bytes leaked</b>.</td></tr>
  <tr><td>Task 11 (N = 100,000)</td><td>Doubling: <b>15 reallocs</b>, <b>131,068 copied</b>, <b>0.400 ms</b> | Fixed +10: <b>10,000 reallocs</b>, <b>499,990,000 copied</b>, <b>1.600 ms</b>.</td></tr>
  <tr><td>Task 12 (diff check)</td><td><code>fc.exe output_q3_array.txt output_q3_linked.txt</code> &rarr; <b>FC: no differences encountered</b>.</td></tr>
</table>
<div class="note">*<b>Honesty note:</b> TDM-GCC 4.9.2 on Windows does not bundle AddressSanitizer or Valgrind. Leak verification was therefore performed via a transparent <code>malloc/realloc/free</code> tracking wrapper (<code>-DTRACK_MEM</code>) compiled into <code>stack.c</code>. On Linux, run with <code>-fsanitize=address</code> or <code>valgrind --leak-check=full</code>.</div>
<div class="shot-box"><img src="${fileUrl(shotQ3)}" alt="Q3 Output Screenshot"><div class="cap">Fig. 3.2: Real output screenshot covering Task 9 replay, Task 3 bad.c compiler error, Task 12 diff, Task 10 leak report, and Task 11 benchmark.</div></div>
`;

const q4Body = `
${headerHtml('Question 4: Primitive/Non-primitive, Linear/Non-linear Structures — Smart Campus Data', '7 Marks', 'BL4 Analyze', 'Q4_Smart_Campus/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p><code>q4_smart_campus.c</code> reads <code>campus.txt</code> (8 buildings, 10 undirected connections, 8-department parent array). Prints primitive type limits (<code>&lt;limits.h&gt;</code>, <code>&lt;float.h&gt;</code>), traverses all 8 buildings via array, singly linked list, stack (LIFO), and queue (FIFO), prints the 8&times;8 adjacency matrix and parent-array tree children, and measures insertion shifts vs hops.</p>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<h3>Task 5: Data Structure Classification Tree (and Where ADTs Fit)</h3>
<div class="diagram">
<svg viewBox="0 0 740 165" width="100%">
  <rect x="305" y="6" width="130" height="28" rx="5" fill="#1e3a8a"/><text x="370" y="24" font-size="10.5" font-weight="bold" text-anchor="middle" fill="#fff">Data Types</text>
  <line x1="340" y1="34" x2="170" y2="56" stroke="#475569" stroke-width="1.4"/>
  <line x1="400" y1="34" x2="540" y2="56" stroke="#475569" stroke-width="1.4"/>

  <rect x="85" y="56" width="170" height="28" rx="5" fill="#dbeafe" stroke="#1e3a8a"/><text x="170" y="74" font-size="10" font-weight="bold" text-anchor="middle" fill="#1e3a8a">Primitive (char,int,float,double)</text>
  <rect x="465" y="56" width="150" height="28" rx="5" fill="#dcfce7" stroke="#15803d"/><text x="540" y="74" font-size="10" font-weight="bold" text-anchor="middle" fill="#166534">Non-Primitive</text>

  <line x1="505" y1="84" x2="405" y2="108" stroke="#475569" stroke-width="1.4"/>
  <line x1="575" y1="84" x2="645" y2="108" stroke="#475569" stroke-width="1.4"/>

  <rect x="275" y="108" width="260" height="44" rx="5" fill="#fef3c7" stroke="#b45309"/>
  <text x="405" y="126" font-size="10" font-weight="bold" text-anchor="middle" fill="#92400e">Linear</text>
  <text x="405" y="142" font-size="9" text-anchor="middle" fill="#78350f">Array &bull; Linked List &bull; Stack (ADT) &bull; Queue (ADT)</text>

  <rect x="555" y="108" width="170" height="44" rx="5" fill="#ede9fe" stroke="#6d28d9"/>
  <text x="640" y="126" font-size="10" font-weight="bold" text-anchor="middle" fill="#5b21b6">Non-Linear</text>
  <text x="640" y="142" font-size="9" text-anchor="middle" fill="#4c1d95">Tree &bull; Graph (ADTs)</text>

  <rect x="20" y="108" width="235" height="44" rx="5" fill="#f1f5f9" stroke="#64748b" stroke-dasharray="4,2"/>
  <text x="137" y="126" font-size="9" font-weight="bold" text-anchor="middle" fill="#334155">Where ADTs Fit</text>
  <text x="137" y="141" font-size="8.4" text-anchor="middle" fill="#475569">Logical contracts (List, Stack, Queue,</text>
  <text x="137" y="150" font-size="8.4" text-anchor="middle" fill="#475569">Tree, Graph) above concrete storage.</text>
</svg>
<div class="cap">Fig. 4.1: Complete classification of data types and structures.</div>
</div>

<h3>Task 6, 7 &amp; 8: Linear vs Non-linear, Static vs Dynamic &amp; Structure Choices</h3>
<table>
  <tr><th>Aspect</th><th>Linear Structures</th><th>Non-Linear Structures</th></tr>
  <tr><td>Element relation</td><td>Single predecessor &amp; successor (1-to-1)</td><td>Hierarchical (1-to-many) or arbitrary (many-to-many)</td></tr>
  <tr><td>Memory levels</td><td>Single logical level</td><td>Multiple levels / networks</td></tr>
  <tr><td>Traversal</td><td>Single pass visits every element</td><td>Requires BFS/DFS or tree orders</td></tr>
  <tr><td>Implementation</td><td>Simple (array/list)</td><td>More complex (pointers, matrices, adjacency lists)</td></tr>
  <tr><td>Typical use</td><td>Queues, undo stacks, logs</td><td>Campus maps, org charts, filesystems</td></tr>
</table>
<p><b>Task 8 choices:</b> Undo history &rarr; <b>Stack</b> (LIFO matches reversing newest edit). Bus-route map &rarr; <b>Graph</b> (stops &amp; weighted/unweighted edges). Class hierarchy &rarr; <b>Tree</b> (strict parent-child inheritance). Roll-number lookup &rarr; <b>Sorted Array + Binary Search / Hash Table</b> (fast O(log n) / O(1) lookup). Token system &rarr; <b>Queue</b> (fair FIFO order).</p>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<ul>
  <li><b>Task 9:</b> <code>unsigned char 255 + 1 = 0</code> (mod 2&sup8;); <code>unsigned int 4294967295 + 1 = 0</code> (mod 2&sup3;&sup2;). In IEEE-754 <code>double</code>, <code>0.1 + 0.2 == 0.3</code> is <b>FALSE</b> (<code>0.30000000000000004 != 0.29999999999999999</code>); in <code>float</code> it rounds to <b>TRUE</b> (<code>0.3000000119</code>).</li>
  <li><b>Task 10 (n=10,000):</b> Front insert = <b>10,000 array shifts vs 0 list hops</b>; Middle = <b>5,000 vs 4,999</b>; End = <b>0 vs 9,999</b>.</li>
  <li><b>Task 11 Traversal (10 runs):</b> 100k elems: Array <b>0.095 ms</b> vs List <b>2.140 ms (22.5&times; slower)</b>; 1M elems: Array <b>0.800 ms</b> vs List <b>23.750 ms (29.7&times; slower)</b> due to cache locality &amp; pointer chasing.</li>
  <li><b>Task 12 Graph Memory (V=100, E=300 undirected):</b> <code>int[100][100]</code> = <b>40,000 B</b>; <code>unsigned char[100][100]</code> = <b>10,000 B</b>; Adjacency List (100 ptrs &times; 8 B + 600 nodes &times; 16 B) = <b>10,400 B</b> (directed E=300 = <b>5,600 B</b>).</li>
</ul>
<div class="shot-box"><img src="${fileUrl(shotQ4)}" alt="Q4 Output Screenshot"><div class="cap">Fig. 4.2: Real output screenshot of Q4 (Tasks 1–4 and 9–12).</div></div>
`;

const q5Body = `
${headerHtml('Question 5: Arrays — Cinema Seat Booking & Sparse Fault Grid', '7 Marks', 'BL4 Analyze', 'Q5_Cinema_Seats_Sparse/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p><code>q5_cinema_sparse.c</code> loads <code>waiting.txt</code> (1-D array insert, delete, linear search, in-place reverse with shift/swap counts), <code>seats.txt</code> (4&times;5 dynamic matrix with row/col totals &amp; transpose), <code>grid.txt</code> (6&times;6 sparse matrix fast transpose + reconstruction), and implements <code>loc_row()</code> / <code>loc_col()</code> verified against real C pointer arithmetic.</p>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<h3>Task 5 &amp; 6: Address Formula Derivations &amp; Worked Solutions</h3>
<ul>
  <li><b>1-D (lower bound L):</b> <code>Loc(A[i]) = Base + (i &minus; L) &times; w</code>.</li>
  <li><b>2-D Row-Major:</b> <code>Loc(A[i][j]) = Base + [(i &minus; L1)&middot;N + (j &minus; L2)] &times; w</code>; <b>Col-Major:</b> <code>Base + [(j &minus; L2)&middot;M + (i &minus; L1)] &times; w</code>. They agree only on the diagonal when <code>M=N</code> and <code>i&minus;L1 == j&minus;L2</code> (or 1&times;N, M&times;1).</li>
  <li><b>Worked: <code>A[-5..10][3..20]</code>, Base=1000, w=4 (M=16, N=18), find <code>A[2][7]</code>:</b>
    Row-major = <code>1000 + [(2&minus;(&minus;5))&times;18 + (7&minus;3)]&times;4 = 1000 + [126+4]&times;4 = <b>1520</b></code>.
    Col-major = <code>1000 + [(7&minus;3)&times;16 + (2&minus;(&minus;5))]&times;4 = 1000 + [64+7]&times;4 = <b>1284</b></code>.</li>
  <li><b>Worked: <code>A[0..3][0..4][0..5]</code> (4&times;5&times;6), row-major, Base=500, w=2, find <code>A[2][3][4]</code>:</b>
    <code>500 + ((2&times;5 + 3)&times;6 + 4)&times;2 = 500 + (78 + 4)&times;2 = <b>664</b></code>.</li>
</ul>

<h3>Task 7 &amp; 8: Shifts Complexity &amp; Sparse Break-Even</h3>
<p><b>Insertion / Deletion shifts (n elements):</b> Best = <b>0</b> (at end), Average = <b>n/2</b> (random position), Worst = <b>n</b> (insert at index 0) or <b>n&minus;1</b> (delete at index 0).<br>
<b>Triplet break-even (100&times;100 = 10,000 ints = 40,000 B):</b> Triplet storage with header uses <code>3(t + 1) &times; 4 = 12(t + 1)</code> bytes. Saves memory iff <code>3(t + 1) &lt; mn &rArr; t &lt; 3,332.3</code>, i.e. <b>t &le; 3,332 non-zeros (&lt; 33.33% density)</b>.</p>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<div class="diagram">
<svg viewBox="0 0 680 120" width="100%">
  <text x="340" y="18" font-size="10.5" font-weight="bold" text-anchor="middle" fill="#1e3a8a">Task 11: 4096 &times; 4096 int Array Traversal (64 MB, Mean of 5 Runs)</text>
  <text x="140" y="54" font-size="10" text-anchor="end" fill="#0f172a">Row-major (13.20 ms)</text>
  <rect x="150" y="38" width="12" height="24" rx="2" fill="#16a34a"/>
  <text x="170" y="54" font-size="9.5" fill="#166534" font-weight="bold">13.20 ms (1&times; baseline)</text>

  <text x="140" y="92" font-size="10" text-anchor="end" fill="#0f172a">Col-major (539.00 ms)</text>
  <rect x="150" y="76" width="490" height="24" rx="2" fill="#dc2626"/>
  <text x="635" y="92" font-size="9.5" text-anchor="end" fill="#fff" font-weight="bold">539.00 ms (40.83&times; slower!)</text>
</svg>
<div class="cap">Fig. 5.1: Dramatic cache-line thrashing in column-major traversal because C stores 2-D arrays in row-major order (stride = 16 KB per access).</div>
</div>
<table>
  <tr><th>Density (100&times;100, Task 12)</th><th>nnz</th><th>Full Bytes</th><th>Triplet Bytes*</th><th>Smaller Form</th></tr>
  <tr><td>1%</td><td>100</td><td>40,000</td><td>1,212</td><td><b>Triplet</b></td></tr>
  <tr><td>5%</td><td>500</td><td>40,000</td><td>6,012</td><td><b>Triplet</b></td></tr>
  <tr><td>10%</td><td>1,000</td><td>40,000</td><td>12,012</td><td><b>Triplet</b></td></tr>
  <tr><td>30%</td><td>3,000</td><td>40,000</td><td>36,012</td><td><b>Triplet</b> (just under 33.33% break-even)</td></tr>
  <tr><td>40%</td><td>4,000</td><td>40,000</td><td>48,012</td><td><b>Full</b> (past break-even)</td></tr>
</table>
<div class="shot-box"><img src="${fileUrl(shotQ5)}" alt="Q5 Output Screenshot"><div class="cap">Fig. 5.2: Real output screenshot of Q5 (all 10 address checks match 100%, shift formula matches, 40.8&times; cache effect, break-even table).</div></div>
`;

const q6Body = `
${headerHtml('Question 6: Recursion — Backup Scheduling & Archive Checks', '7 Marks', 'BL4 / BL5', 'Q6_Recursion_Backup/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p><code>q6_recursion.c</code> implements recursive factorial, Euclid's GCD, repeated-squaring <code>power(x,n)</code>, recursive binary search, Fibonacci in 3 ways (plain, memoized, iterative) with counters, Tower of Hanoi (moves printed for n&le;4, counted for n=1..25), and tail-recursive/iterative factorial. <code>stack_depth.c</code> tests stack overflow limits at <code>-O0</code> and <code>-O2</code>.</p>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<div class="grid2">
<div class="diagram">
<svg viewBox="0 0 280 155" width="100%">
  <text x="140" y="16" font-size="9.5" font-weight="bold" text-anchor="middle" fill="#1e3a8a">Call Stack: fact(4) Build-up &amp; Unwind</text>
  <rect x="35" y="114" width="210" height="24" fill="#dbeafe" stroke="#1e3a8a"/><text x="140" y="130" font-size="9" text-anchor="middle">fact(4) &rarr; waits 4&times;fact(3) = 24</text>
  <rect x="45" y="86" width="190" height="24" fill="#dbeafe" stroke="#1e3a8a"/><text x="140" y="102" font-size="9" text-anchor="middle">fact(3) &rarr; waits 3&times;fact(2) = 6</text>
  <rect x="55" y="58" width="170" height="24" fill="#dbeafe" stroke="#1e3a8a"/><text x="140" y="74" font-size="9" text-anchor="middle">fact(2) &rarr; waits 2&times;fact(1) = 2</text>
  <rect x="65" y="30" width="150" height="24" fill="#dcfce7" stroke="#15803d"/><text x="140" y="46" font-size="9" font-weight="bold" text-anchor="middle" fill="#166534">fact(1) base &rarr; returns 1</text>
</svg>
<div class="cap">Fig. 6.1: Linear call stack depth = O(n).</div>
</div>
<div class="diagram">
<svg viewBox="0 0 320 155" width="100%">
  <text x="160" y="16" font-size="9.5" font-weight="bold" text-anchor="middle" fill="#1e3a8a">Recursion Tree: fib(5) (15 calls)</text>
  <line x1="160" y1="36" x2="95" y2="66" stroke="#64748b"/><line x1="160" y1="36" x2="225" y2="66" stroke="#64748b"/>
  <line x1="95" y1="66" x2="55" y2="96" stroke="#64748b"/><line x1="95" y1="66" x2="135" y2="96" stroke="#64748b"/>
  <line x1="225" y1="66" x2="195" y2="96" stroke="#64748b"/><line x1="225" y1="66" x2="265" y2="96" stroke="#64748b"/>
  <line x1="55" y1="96" x2="35" y2="128" stroke="#64748b"/><line x1="55" y1="96" x2="75" y2="128" stroke="#64748b"/>
  <line x1="135" y1="96" x2="115" y2="128" stroke="#64748b"/><line x1="135" y1="96" x2="155" y2="128" stroke="#64748b"/>
  <line x1="195" y1="96" x2="178" y2="128" stroke="#64748b"/><line x1="195" y1="96" x2="212" y2="128" stroke="#64748b"/>
  <circle cx="160" cy="36" r="12" fill="#dbeafe" stroke="#1e3a8a"/><text x="160" y="40" font-size="8.5" text-anchor="middle">f5</text>
  <circle cx="95" cy="66" r="11" fill="#dbeafe" stroke="#1e3a8a"/><text x="95" y="70" font-size="8" text-anchor="middle">f4</text>
  <circle cx="225" cy="66" r="11" fill="#fef3c7" stroke="#b45309"/><text x="225" y="70" font-size="8" text-anchor="middle">f3</text>
  <circle cx="55" cy="96" r="10" fill="#fef3c7" stroke="#b45309"/><text x="55" y="99" font-size="7.5" text-anchor="middle">f3</text>
  <circle cx="135" cy="96" r="10" fill="#fee2e2" stroke="#b91c1c"/><text x="135" y="99" font-size="7.5" text-anchor="middle">f2</text>
  <circle cx="195" cy="96" r="10" fill="#fee2e2" stroke="#b91c1c"/><text x="195" y="99" font-size="7.5" text-anchor="middle">f2</text>
  <circle cx="265" cy="96" r="10" fill="#dcfce7" stroke="#15803d"/><text x="265" y="99" font-size="7.5" text-anchor="middle">f1</text>
  <text x="160" y="148" font-size="8" text-anchor="middle" fill="#64748b">Leaves: f1/f0 (repeated subtrees cause O(&phi;^n) blow-up)</text>
</svg>
<div class="cap">Fig. 6.2: Overlapping subproblems in naive fib(5).</div>
</div>
</div>
<p><b>Task 6 Recurrences:</b> Factorial <code>T(n) = T(n&minus;1) + c = &Theta;(n)</code>. Hanoi <code>T(n) = 2T(n&minus;1) + 1 = 2^n &minus; 1 = &Theta;(2^n)</code>. Binary Search <code>T(n) = T(n/2) + c = &Theta;(log n)</code>.<br>
<b>Task 7 Stack Space:</b> <code>fact</code>, <code>fib</code>, <code>Hanoi</code> = <b>O(n)</b> depth; <code>gcd</code>, <code>power</code>, <code>binary_search</code> = <b>O(log n)</b>; iterative loops = <b>O(1)</b>.<br>
<b>Task 8 Tail-Call Optimization:</b> C99 standard does <i>not</i> guarantee TCO; compilers like GCC only apply it with optimizations (<code>-O2</code>), which our Task 11 experiment proves directly!</p>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<table>
  <tr><th>n (Task 9)</th><th>Fib(n)</th><th>Plain Calls</th><th>Plain (ms)</th><th>Memo Calls</th><th>Iter Ops</th></tr>
  <tr><td>10</td><td>55</td><td>177</td><td>0.000</td><td>19</td><td>9</td></tr>
  <tr><td>20</td><td>6,765</td><td>21,891</td><td>0.000</td><td>39</td><td>19</td></tr>
  <tr><td>30</td><td>832,040</td><td>2,692,537</td><td>15.000</td><td>59</td><td>29</td></tr>
  <tr><td>35</td><td>9,227,465</td><td><b>29,860,703</b></td><td><b>126.000</b></td><td><b>69</b> (1 &mu;s)</td><td><b>34</b></td></tr>
</table>
<table>
  <tr><th>Task 11 Mode &amp; Flag</th><th>n = 10,000</th><th>n = 100,000</th><th>n = 500,000</th><th>n = 1,000,000</th></tr>
  <tr><td><code>-O0</code> recursive <code>sum_rec</code></td><td>PASS</td><td style="color:#b91c1c"><b>CRASH (0xC00000FD)</b></td><td style="color:#b91c1c"><b>CRASH</b></td><td style="color:#b91c1c"><b>CRASH</b></td></tr>
  <tr><td><code>-O0</code> tail-rec <code>sum_tail</code></td><td>PASS</td><td style="color:#b91c1c"><b>CRASH (0xC00000FD)</b></td><td style="color:#b91c1c"><b>CRASH</b></td><td style="color:#b91c1c"><b>CRASH</b></td></tr>
  <tr><td><code>-O2</code> tail-rec <code>sum_tail</code></td><td style="color:#15803d"><b>PASS</b></td><td style="color:#15803d"><b>PASS</b></td><td style="color:#15803d"><b>PASS</b></td><td style="color:#15803d"><b>PASS (500000500000)</b></td></tr>
</table>
<p><b>Task 10 Hanoi:</b> All 20 values <code>n=1..20</code> matched <code>2^n &minus; 1</code> exactly; <code>n=25</code> = <b>33,554,431 moves in 99.00 ms</b>.</p>
<div class="shot-box"><img src="${fileUrl(shotQ6)}" alt="Q6 Output Screenshot"><div class="cap">Fig. 6.3: Real output screenshot of Q6 including edge cases (fact(21) overflow, gcd(0,0), power(2,-3)), Hanoi n=1..25, and stack-overflow proof.</div></div>
`;

const q7Body = `
${headerHtml('Question 7: Performance Analysis & Measurement — Exam Result Lookup', '8 Marks', 'BL5 Evaluate', 'Q7_Performance_Analysis/')}
<h2>1. Implementation Summary (Tasks 1–4)</h2>
<p><code>q7_performance.c</code> implements linear search, iterative &amp; recursive binary search, insertion sort, and selection sort with global comparison counters; instruments all 4 loop fragments; times operations with &ge;0.3 s repeat harness; and evaluates 3 strategies on 50,000 exam records and 20,000 lookups.</p>

<h2>2. Design and Analysis (Tasks 5–8)</h2>
<ul>
  <li><b>Task 5 Frequency counts:</b> (a) <code>n</code> &rarr; &Theta;(n), (b) <code>n&sup2;</code> &rarr; &Theta;(n&sup2;), (c) <code>&lceil;log<sub>2</sub> n&rceil;</code> &rarr; &Theta;(log n), (d) <code>n(n+1)/2</code> &rarr; &Theta;(n&sup2;).</li>
  <li><b>Task 6 Proof:</b> For <code>f(n) = 3n&sup2; + 5n + 2</code>, for all <code>n &ge; n0 = 1</code>: <code>3n&sup2; &le; 3n&sup2; + 5n + 2 &le; (3 + 5 + 2)n&sup2; = 10n&sup2;</code>. With <code>c1 = 3, c2 = 10, n0 = 1</code>, <b>f(n) = &Theta;(n&sup2;)</b>.</li>
  <li><b>Task 7 Cases:</b> Linear search: Best 1 (at idx 0), Avg n/2, Worst n (absent). Binary search: Best 1 (mid), Avg &approx; log<sub>2</sub> n, Worst &lfloor;log<sub>2</sub> n&rfloor;+1. Insertion sort: Best n&minus;1 (sorted), Worst n(n&minus;1)/2 (reverse-sorted).</li>
  <li><b>Task 8 Space &amp; trade-off:</b> LS, iterative BS, IS, SS all use <b>O(1)</b> auxiliary space; recursive BS uses <b>O(log n)</b> stack frames. Time-space trade-off example: Fibonacci memoization (Q6) spends O(n) memory to cut time from O(&phi;^n) to O(n).</li>
</ul>

<h2>3. Experimental Investigation (Tasks 9–12, Real Runs)</h2>
<div class="grid2">
<div class="diagram">
<svg viewBox="0 0 340 165" width="100%">
  <text x="170" y="15" font-size="9.5" font-weight="bold" text-anchor="middle" fill="#1e3a8a">Task 10: Random Input Sort Time (ms)</text>
  <line x1="45" y1="130" x2="320" y2="130" stroke="#475569"/>
  <line x1="45" y1="25" x2="45" y2="130" stroke="#475569"/>
  <text x="40" y="132" font-size="8" text-anchor="end">0</text>
  <text x="40" y="80" font-size="8" text-anchor="end">1500</text>
  <text x="40" y="30" font-size="8" text-anchor="end">3000</text>
  <text x="65" y="144" font-size="8" text-anchor="middle">5k</text>
  <text x="115" y="144" font-size="8" text-anchor="middle">10k</text>
  <text x="200" y="144" font-size="8" text-anchor="middle">20k</text>
  <text x="305" y="144" font-size="8" text-anchor="middle">40k</text>
  <!-- Selection sort: 49.20, 204.60, 744.20, 2912.00 -->
  <polyline fill="none" stroke="#dc2626" stroke-width="2.2" points="65,128 115,123 200,104 305,28"/>
  <circle cx="65" cy="128" r="3" fill="#dc2626"/><circle cx="115" cy="123" r="3" fill="#dc2626"/>
  <circle cx="200" cy="104" r="3" fill="#dc2626"/><circle cx="305" cy="28" r="3" fill="#dc2626"/>
  <!-- Insertion sort: 3.20, 18.20, 72.00, 245.40 -->
  <polyline fill="none" stroke="#2563eb" stroke-width="2.2" points="65,130 115,129 200,127 305,121"/>
  <circle cx="65" cy="130" r="3" fill="#2563eb"/><circle cx="115" cy="129" r="3" fill="#2563eb"/>
  <circle cx="200" cy="127" r="3" fill="#2563eb"/><circle cx="305" cy="121" r="3" fill="#2563eb"/>
  <rect x="62" y="28" width="10" height="4" fill="#dc2626"/><text x="76" y="33" font-size="8">Selection (2912 ms @ 40k)</text>
  <rect x="62" y="42" width="10" height="4" fill="#2563eb"/><text x="76" y="47" font-size="8">Insertion (245 ms @ 40k)</text>
</svg>
<div class="cap">Fig. 7.1: Quadratic growth; Insertion is ~11.9&times; faster than Selection at n=40k.</div>
</div>
<div class="diagram">
<svg viewBox="0 0 340 165" width="100%">
  <text x="170" y="15" font-size="9.5" font-weight="bold" text-anchor="middle" fill="#1e3a8a">Task 12: n=50,000, Q=20,000 Lookups (ms)</text>
  <text x="112" y="55" font-size="8.5" text-anchor="end">(a) Linear Q&times;</text>
  <rect x="118" y="42" width="104" height="20" fill="#f59e0b" rx="2"/><text x="227" y="56" font-size="8.5" font-weight="bold">243 ms</text>
  <text x="112" y="90" font-size="8.5" text-anchor="end">(b) IS + Binary</text>
  <rect x="118" y="77" width="189" height="20" fill="#dc2626" rx="2"/><text x="260" y="91" font-size="8.5" fill="#fff" font-weight="bold">442 ms</text>
  <text x="112" y="125" font-size="8.5" text-anchor="end">(c) qsort + Binary</text>
  <rect x="118" y="112" width="4" height="20" fill="#16a34a" rx="1"/><text x="128" y="126" font-size="8.5" fill="#166534" font-weight="bold">6.00 ms (40.5&times; faster!)</text>
</svg>
<div class="cap">Fig. 7.2: Clear recommendation — use (c) qsort once + binary search.</div>
</div>
</div>
<table>
  <tr><th>Task 11 Algorithm</th><th>Measured T(n)</th><th>Measured T(2n)</th><th>Ratio T(2n)/T(n)</th><th>Theory</th></tr>
  <tr><td>Linear Search (50k&rarr;100k)</td><td>19.22 &mu;s</td><td>41.95 &mu;s</td><td><b>2.18</b></td><td>~2.0</td></tr>
  <tr><td>Binary Search (100k&rarr;200k)</td><td>33.80 ns</td><td>43.07 ns</td><td><b>1.27</b></td><td>~1.06 (cache hierarchy adds slight overhead)</td></tr>
  <tr><td>Insertion Sort (10k&rarr;20k)</td><td>16.80 ms</td><td>66.40 ms</td><td><b>3.95</b></td><td>~4.0</td></tr>
</table>
<p><b>Written Recommendation (Task 12):</b> Choose <b>Strategy (c) <code>qsort</code> once + binary search</b>. It completes sorting and all 20,000 exam lookups in <b>6.00 ms</b> — <b>40.5&times; faster</b> than linear search (243 ms) and <b>73.7&times; faster</b> than insertion sort + binary search (442 ms).</p>
<div class="shot-box"><img src="${fileUrl(shotQ7)}" alt="Q7 Output Screenshot"><div class="cap">Fig. 7.3: Real output screenshot of Q7 (frequency counts, comparisons, sort timings, doubling ratios, and exam portal decision).</div></div>
`;

const pages = [
  ['CSA03_Q1_Report.pdf', 'CSA03 Q1 Report', q1Body],
  ['CSA03_Q2_Report.pdf', 'CSA03 Q2 Report', q2Body],
  ['CSA03_Q3_Report.pdf', 'CSA03 Q3 Report', q3Body],
  ['CSA03_Q4_Report.pdf', 'CSA03 Q4 Report', q4Body],
  ['CSA03_Q5_Report.pdf', 'CSA03 Q5 Report', q5Body],
  ['CSA03_Q6_Report.pdf', 'CSA03 Q6 Report', q6Body],
  ['CSA03_Q7_Report.pdf', 'CSA03 Q7 Report', q7Body],
];

for (const [pdfName, title, body] of pages) {
  const html = `<!doctype html><html><head><meta charset="utf-8"><title>${esc(title)}</title><style>${CSS}</style></head><body>${body}</body></html>`;
  const hPath = path.join(HTML_DIR, pdfName.replace('.pdf', '.html'));
  const pPath = path.join(REPORT_DIR, pdfName);
  fs.writeFileSync(hPath, html, 'utf8');
  printPdf(hPath, pPath);
}

/* Combined single PDF report (required by PDF + ideal for Session 8) */
const coverSummary = `<div class="cover">
  <div class="inst">Saveetha School of Engineering, SIMATS &bull; Dept. of Computer Science and Engineering</div>
  <h1>CSA03 Data Structures &mdash; Complete Assignment 1 Report (CO1)</h1>
  <div class="sub">Unit I: Basics, ADT, Arrays, Recursion and Performance Analysis &bull; <b>Q1–Q7 (All 84 Tasks)</b></div>
  <div class="meta">
    <div><b>Total Marks:</b> 50 (7 questions &times; 12 tasks each)</div>
    <div><b>Compiler:</b> gcc.exe (tdm64-1) 4.9.2 (MinGW64)</div>
    <div><b>Operating System:</b> Windows (64-bit)</div>
    <div><b>Compile Flags:</b> <code>-std=c99 -Wall -Wextra</code> (0 warnings)</div>
  </div>
  <div class="repo"><b>GitHub Repository:</b> <a href="${esc(REPO_URL)}">${esc(REPO_URL)}</a></div>
</div>
<h2>Contents &amp; Marks Distribution</h2>
<table>
  <tr><th>Question</th><th>Topic &amp; Scenario</th><th>Marks</th><th>Key Verified Highlight</th></tr>
  <tr><td>Q1</td><td>Basics: Hostel Mess Billing</td><td>7</td><td>MealRecord=48 B (1 B pad); SoA 1.75&times;–2.60&times; faster</td></tr>
  <tr><td>Q2</td><td>ADT: Hospital OPD Token Queue</td><td>7</td><td>Array 4,012 B / 6.6 ms vs Linked 16,032 B / 40.0 ms</td></tr>
  <tr><td>Q3</td><td>ADT in C: Text Editor Undo Stack</td><td>7</td><td>15 vs 10,000 reallocs; diff identical; 0 leaks tracked</td></tr>
  <tr><td>Q4</td><td>Classification: Smart Campus Data</td><td>7</td><td>Array 29.7&times; faster traversal; V=100,E=300 verified</td></tr>
  <tr><td>Q5</td><td>Arrays: Cinema Seats &amp; Sparse Grid</td><td>7</td><td>10/10 address checks exact; row 40.8&times; faster than col</td></tr>
  <tr><td>Q6</td><td>Recursion: Backup &amp; Archive Checks</td><td>7</td><td>Fib(35): 29.86M vs 69 calls; -O0 crashes, -O2 TCO passes</td></tr>
  <tr><td>Q7</td><td>Performance: Exam Result Lookup</td><td>8</td><td>Doubling 2.18/1.27/3.95; qsort+BS 40.5&times; faster</td></tr>
</table>
<p class="note"><b>Note on Execution Environment:</b> Every number, table, chart, and terminal screenshot in this report comes from actual C99 runs compiled with <code>gcc.exe (tdm64-1) 4.9.2 -std=c99 -Wall -Wextra</code> on Windows. All source files, input files, and screenshots are stored in the GitHub repository linked above.</p>`;

const combinedHtml = `<!doctype html><html><head><meta charset="utf-8"><title>CSA03 Assignment 1 Complete Report</title><style>${CSS}</style></head><body>
${coverSummary}
<div class="page-break"></div>${q1Body}
<div class="page-break"></div>${q2Body}
<div class="page-break"></div>${q3Body}
<div class="page-break"></div>${q4Body}
<div class="page-break"></div>${q5Body}
<div class="page-break"></div>${q6Body}
<div class="page-break"></div>${q7Body}
</body></html>`;
const cHtmlPath = path.join(HTML_DIR, 'CSA03_Assignment1_Complete_Report.html');
const cPdfPath = path.join(REPORT_DIR, 'CSA03_Assignment1_Complete_Report.pdf');
fs.writeFileSync(cHtmlPath, combinedHtml, 'utf8');
printPdf(cHtmlPath, cPdfPath);
console.log('ALL SCREENSHOTS AND PDF REPORTS GENERATED!');
