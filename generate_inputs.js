const fs = require('fs');
const path = require('path');

const editsPath = path.join(__dirname, 'Q3_Text_Editor_Undo', 'edits.txt');
let seed = 202601;
function nextRand() {
  seed = (seed * 1664525 + 1013904223) >>> 0;
  return seed;
}

const lines = [];
for (let i = 1; i <= 10000; i++) {
  const r = nextRand() % 10;
  if (r < 2) {
    const undoCount = 1 + (nextRand() % 5);
    lines.push(`U ${undoCount}`);
  } else {
    const actionCode = 1000 + (nextRand() % 9000);
    lines.push(`${actionCode}`);
  }
}
fs.writeFileSync(editsPath, lines.join('\n') + '\n', 'utf8');
console.log(`Generated ${lines.length} lines in ${editsPath}`);
