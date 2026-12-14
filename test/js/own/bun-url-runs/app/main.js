// JS11.4: the URL parser takes what its state only appends in runs, percent-encoding passes over what needs none, percent-decoding
// and forgiving-base64 go to the engine's own decoders (a 240 KB data: URL was 7 s to fetch). Seeded URLs, setters, query strings,
// base64 and data: URLs; want.out is the output of the parser before, a code point at a time.
let seed = 12345; const rnd = n => { seed = (Math.imul(seed, 1103515245) + 12345) >>> 0; return (seed >>> 8) % n; };
const pick = a => a[rnd(a.length)];
const bits = ["a", "bc", "Zz9", "/", "//", "\\", "?", "#", "%", "%2", "%41", "%e2%82%ac", "%ff", "%2e", ".", "..", ":", "@", " ", "  ", "\t", "\n", "é", "€", "😀", "\ud800", "\udc00", "\"", "<", ">", "`", "'", "{", "}", "^", "|", "[", "]", "=", "&", "+", ",", ";", "$", "!", "*", "(", ")", "~", "\x7f", "\x01", "\0", "c:", "C|", "-", "_", "x".repeat(40)];
const pre = ["", "http://h", "https://user:p@ss@h.com:8080/", "file:///", "file:", "data:", "data:text/plain,", "blob:", "mailto:", "javascript:", "foo://h/", "foo:/", "ws://", "HTTP:", "a+b-c.1:", "//", "/", "?", "#", "http://[::1]", "http://1.2.3", "ftp://h:21/"];
const text = n => { let s = ""; for (let i = rnd(n); i > 0; i--) s += pick(bits); return s; };
const bases = [undefined, undefined, "http://b.org/x/y?q#f", "file:///c:/d/e", "data:abc", "foo://h/p/q", "mailto:x"];
const esc = s => JSON.stringify(s);
const show = u => [u.href, u.origin, u.protocol, u.username, u.password, u.host, u.pathname, u.search, u.hash].map(esc).join(" ");
for (let i = 0; i < 420; i++) {
  const s = pick(pre) + text(9), b = pick(bases);
  let out; try { out = show(new URL(s, b)); } catch (e) { out = e.name; }
  console.log("u", esc(s), esc(b), out, URL.canParse(s, b));
}
for (let i = 0; i < 160; i++) {
  const u = new URL(pick(["http://u:p@h.com/a/b?c#d", "data:x y?z#w", "file:///c:/x", "foo://h/p", "mailto:a b"])), k = pick(["href", "protocol", "username", "password", "host", "hostname", "port", "pathname", "search", "hash"]), v = text(6);
  let out; try { u[k] = v; out = show(u); } catch (e) { out = e.name; }
  console.log("s", k, esc(v), out);
}
for (let i = 0; i < 60; i++) { const p = new URLSearchParams(text(12)); p.append(text(4), text(4)); console.log("q", esc(String(p)), esc([...p])); }
const b64 = ["QUJD", "QQ", "QQ==", "Q", "=", "/+", "\n", " ", "é", "-", "_", "QR", "AA=A", "//8", "\x00"];
for (let i = 0; i < 60; i++) {
  let s = ""; for (let j = rnd(6); j > 0; j--) s += pick(b64);
  let o; try { o = esc(atob(s)); } catch (e) { o = e.name + e.message; } console.log("a", esc(s), o);
  let t = ""; for (let j = rnd(9); j > 0; j--) t += String.fromCharCode(pick([65, 0, 255, 128, 10, 233, 256, 97])); try { o = btoa(t); } catch (e) { o = e.name + e.message; } console.log("b", esc(t), o);
}
try { btoa(); } catch (e) { console.log(e.message); }
for (const u of ["data:,a%20b%ff%zz%", "data:text/plain,%e2%82%ac é", "data:;base64,QUJD", "data:;base64,QUI", "data:;base64,Q", "data:text/html;charset=x;base64,%51UJD#f", "data:text/css,a?b#c", "data:x", "data: text/plain ,  a ", "data:application/json,{}", "data:;base64,/+8=", "data:text/plain;base64,QQ==%20"]) {
  try { const r = await fetch(u), b = new Uint8Array(await r.arrayBuffer()); console.log(u, r.status, r.headers.get("content-type"), [...b].join(), r.url); } catch (e) { console.log(u, e.name, e.message); }
}
