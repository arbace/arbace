// CR11's JavaScript sample of lone surrogates (doc/core/SPEC.md §29.10; queue 797d, H1 of 797's review): a string, a property
// key, a template and a regular expression's subject holding unpaired surrogates, beside a pair and other escapes. Each code
// unit is printed, so the run's printed output differs from jsi's when the text the evaluator reads loses one (UTF-8 writes ?,
// a reader's U+FFFD).
var a = "\uD800", z = "\uDFFF", b = "\uD83D\uDE00", c = "😀", d = "\u2028|\x00|\u0007|\\\"|\t";
var e = { "\uDC00k": 1 }, t = `x\uD801y`, p = "\uDBFF\uDBFF";
function units(s) { var r = []; for (var i = 0; i < s.length; i++) r.push(s.charCodeAt(i)); return r.join(","); }
print([a.length, units(a), units(z), b.length, b.codePointAt(0), c === b, d.length, JSON.stringify(d)].join(" "));
print([units(Object.keys(e)[0]), units(t), units(p), units(a + z), units(z + a)].join(" "));
print([/^.$/u.test(a), /^.$/u.test(z), /^.$/u.test(b), escape(a + b + d + z)].join(" "));
