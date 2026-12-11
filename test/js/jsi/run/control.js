// §14.13 labelled statements, §14.12 switch (the default in the middle), §14.15 try/finally overriding and resuming
// completions, §14.7 break and continue with labels.
var out = '';
outer: for (var i = 0; i < 3; i++) {
  for (var j = 0; j < 3; j++) { if (j === 1) continue outer; if (i === 2) break outer; out += i + '' + j + ' '; }
}
print(out + i + j);
function sw(v) { var s = ''; switch (v) { case 1: s += 'one '; default: s += 'def '; case 2: s += 'two'; break; case 3: s += 'three'; } return s; }
print(sw(1) + '|' + sw(2) + '|' + sw(3) + '|' + sw(9));
function fin() { try { return 'try'; } finally { print('finally runs'); } }
print(fin());
function over() { try { return 'try'; } finally { return 'finally'; } }
print(over());
function swallow() { for (;;) { try { throw 1; } finally { break; } } return 'swallowed'; }
print(swallow());
try { try { throw new Error('inner'); } finally { print('cleanup'); } } catch (e) { print(e.message); }
