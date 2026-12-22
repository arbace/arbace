// §13.2.7.3: a regular expression literal makes a new RegExp object each time it is evaluated, though its matcher is
// compiled once at its site (queue 683): each object's identity, lastIndex and own properties are its own, and compile
// (Annex B.2.4.1) on one changes neither the next nor the site.
function lit() { return /a(b)?/g; }
var rs = [];
for (var i = 0; i < 3; i++) {
  var r = lit();
  print(i + ': fresh ' + (rs.indexOf(r) < 0) + ', lastIndex ' + r.lastIndex + ', mark ' + r.mark);
  r.mark = i;
  r.exec(i === 1 ? 'xxab' : 'ab');
  rs.push(r);
}
print('lastIndex ' + rs.map(function (r) { return r.lastIndex; }).join(' ') + ', marks ' + rs.map(function (r) { return r.mark; }).join(' '));
var a = lit(), b = lit();
print('interleaved ' + a.exec('ab ab')[0] + ' ' + b.exec('ab ab').index + ' ' + a.exec('ab ab').index + ' ' + b.lastIndex);
a.compile('c', 'y');
print('compiled ' + a.source + ' ' + a.flags + ' ' + a.test('c') + '; next ' + lit().source + ' ' + lit().flags + ' ' + lit().test('xab'));
var hex = 0;
for (var j = 0; j < 100; j++) if (/^[0-9a-f]$/i.test('0123456789abcdefXYZ'[j % 19])) hex++;
print('hex ' + hex);
