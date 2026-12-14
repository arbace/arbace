// §13.2.8.4 GetTemplateObject: one frozen object per site and realm, its raw strings beside the cooked ones.
function tag(s) { return s; }
function site() { return tag`a${1}b\n`; }
var t1 = site(), t2 = site();
print((t1 === t2) + ' ' + (tag`a${1}b\n` === t1));
print(t1.length + ' ' + t1.raw[1] + ' ' + (t1[1] === 'b\n'));
print(Object.getOwnPropertyDescriptor(t1, '0').writable);
