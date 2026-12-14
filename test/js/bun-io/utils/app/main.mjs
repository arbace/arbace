// Bun's utilities (JS10.5): TOML, semver, escapeHTML, stringWidth, randomUUIDv7, the compression functions
console.log(JSON.stringify(Bun.TOML.parse('title = "x"\n[owner]\nname = "t"\nnums = [1, 2, 3]\n[[items]]\nid = 1\n[[items]]\nid = 2\n')));
console.log(JSON.stringify(Bun.TOML.parse(new TextEncoder().encode("﻿a = true"))));
try { Bun.TOML.parse("a = "); } catch (e) { console.log(e.name, e.message.startsWith("TOML Parse error")); }
try { Bun.TOML.parse(new Uint8Array([0x61, 0x3d, 0xff])); } catch (e) { console.log(e.name, e.message); }
const sv = [["1.2.3", "^1.0.0"], ["2.0.0", "^1.0.0"], ["1.2.3", "~1.2.0"], ["1.3.0", "~1.2.0"], ["1.0.0-beta.2", ">=1.0.0-beta.1 <1.0.0"],
  ["1.0.0-beta.2", "^0.9.0"], ["1.5.0", "1.x || >=2.5.0"], ["2.6.0", "1.x || >=2.5.0"], ["1.2.3", "1.0.0 - 1.2.5"], ["1.2.3", "*"], ["x.y", "*"], ["1.2.3", ">1.2"]];
console.log(sv.map(([v, r]) => v + " " + r + " " + Bun.semver.satisfies(v, r)).join("; "));
console.log(["1.0.0", "1.0.0-alpha", "1.0.0-alpha.1", "1.0.0-beta", "0.9.9", "1.0.0-alpha.beta", "1.0.0-rc.1"].sort(Bun.semver.order).join(" "));
console.log(Bun.escapeHTML(`<a href="x" title='y'>&</a>`), Bun.escapeHTML(42), Bun.escapeHTML("plain"));
console.log(["hello", "中文字", "\u001b[31mred\u001b[0m", "👍🏽", "🇫🇷", "é", "👨‍👩‍👧", "ｆｕｌｌ"].map(s => Bun.stringWidth(s)).join(" "));
console.log(Bun.stringWidth("\u001b[31mred\u001b[0m", { countAnsiEscapeCodes: true }), Bun.stringWidth("±§", { ambiguousIsNarrow: false }));
const ids = Array.from({ length: 5000 }, () => Bun.randomUUIDv7());
console.log(/^[0-9a-f]{8}-[0-9a-f]{4}-7[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/.test(ids[0]), ids.every((u, i) => i === 0 || u > ids[i - 1]));
const fixed = Bun.randomUUIDv7("hex", 1700000000000);
console.log(fixed.slice(0, 13), Bun.randomUUIDv7("buffer", 0).length, Bun.randomUUIDv7("base64url", new Date(0)).length);
try { Bun.randomUUIDv7("hex", 2 ** 48); } catch (e) { console.log(e.name, e.message.includes("281474976710655")); }
const text = "Arbace ".repeat(200);
const gz = Bun.gzipSync(text), df = Bun.deflateSync(text);
console.log(gz[0], gz[1], gz.length < text.length, new TextDecoder().decode(Bun.gunzipSync(gz)) === text);
console.log(df.length < text.length, new TextDecoder().decode(Bun.inflateSync(df)) === text);
console.log(new TextDecoder().decode(Bun.inflateSync(Bun.deflateSync("zlib", { windowBits: 15 }), { windowBits: 15 })), Bun.deflateSync("zlib", { windowBits: 15 })[0]);
