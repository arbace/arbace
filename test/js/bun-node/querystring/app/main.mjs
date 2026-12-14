// node:querystring (doc/js/SPEC.md §17.2's JS10.4): parse, stringify, escape and unescape.
import qs from "node:querystring";
const show = (o) => JSON.stringify(Object.entries(o));
console.log(show(qs.parse("a=1&b=2&a=3&c=%E2%82%AC+x&d&=e&f=%zz")), Object.getPrototypeOf(qs.parse("a=1")));
console.log(show(qs.parse("a:1;b:2", ";", ":")), show(qs.parse("a=1&b=2&c=3", null, null, { maxKeys: 2 })));
console.log(qs.stringify({ a: [1, 2], b: "x y", c: true, d: null, e: {}, "€": "é" }), qs.stringify({ a: 1, b: 2 }, ";", ":"), qs.stringify("x"));
console.log(qs.escape("a b&c/é"), qs.unescape("a%20b%zz"), qs.decode === qs.parse, qs.encode === qs.stringify);
