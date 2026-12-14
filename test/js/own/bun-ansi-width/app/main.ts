// JS11.4 slice NPM: Bun.stringWidth and Bun.stripANSI as Bun's own tests state them once the npm packages they were compared with
// (string-width, strip-ansi) are written out as plain statements: a code point of no width (Mn, Me, Mc, Cf, the combining blocks
// whole, lone surrogates, Unicode's default ignorables, the conjoining jamo that follow a leading consonant), East Asian Width's
// Wide and Ambiguous tables (Unicode 16 with the 17.0 emoji and Tangut additions), the cluster rules that make a family or a
// keycap one glyph, an escape's grammar (ESC restarts it, CAN, SUB and C1 ST end it and are consumed, an nF escape is one byte
// more, a standalone C1 ST is text), the options read as Bun reads them (an own or inherited property, not Object.prototype's)
// and countAnsiEscapeCodes counting every code point (an ESC and a C1 introducer are zero-width controls).
const out: string[] = [];
const w = (s: string, o?: any) => Bun.stringWidth(s, o);
const say = (k: string, v: unknown) => out.push(k + ": " + JSON.stringify(v));

// marks and ignorables: whole blocks, assigned or not
say("combining blocks", [0x1ab0, 0x1aff, 0x1dc0, 0x20d0, 0x20ff, 0xfe20, 0xfe2f].map(c => w(String.fromCodePoint(c))));
say("Mn Me Mc Cf", [0x0301, 0x0488, 0x093f, 0x00ad, 0x2065, 0x200b, 0xe0020].map(c => w(String.fromCodePoint(c))));
say("lone surrogates", [w("\ud800"), w("\udfff"), w("\ud800".repeat(5))]);
say("jamo", [0x1100, 0x115f, 0x1160, 0x11a8, 0xd7b0, 0xd7cb].map(c => w(String.fromCodePoint(c))));
say("jamo cluster", [w("하"), w("각"), w("각")]);

// widths: the tables
say("wide", [w("中"), w("Ａ"), w("ｱ"), w("ﾊﾞ"), w("\u{1fa8a}"), w("\u{1f6d8}"), w("\u{187f8}"), w("\u{18d80}"), w("☰")]);
say("ambiguous", [w("★☆"), w("★☆", { ambiguousIsNarrow: false }), w("é", { ambiguousIsNarrow: false }), w("­", { ambiguousIsNarrow: false })]);

// clusters
say("emoji", [w("😀"), w("👨‍👩‍👧‍👦"), w("👩🏻‍🔬"), w("👨‍❤️‍💋‍👨"), w("🏳️‍🌈"), w("👍🏽"), w("🇺🇸"), w("🇦")]);
say("selectors", [w("☀️"), w("☀︎"), w("0️"), w("a️"), w("Ω️"), w("Ω️", { ambiguousIsNarrow: false }), w("​️")]);
say("keycaps", [w("1️⃣"), w("#️⃣"), w(" ⃣"), w("⃣")]);
say("sums", [w("क्ष"), w("कि"), w("กำ"), w("é"), w("ั")]);

// escapes
say("abort and consume", [w("text\x1b[3\x1b[0mmore"), w("ab\x1b[31\x18mcd"), w("ab\x1b[31\x9cmcd"), w("\x1b]0;t\x1b[31mtext"), w("a\x1b\x9cb"), w("a\x1bP q\x18b")]);
say("nF one byte", [w("ab\x1b(Bcd"), w("a\x1b()b"), w("a\x1b(\x1b[1mb")]);
say("C1 introducers", [w("\x9b31mhi\x9b39m"), w("\x9d8;;u\x9clink\x9d8;;\x9c"), w("a\x90pay\x9cb"), w("a\x9cb"), w("a\x9bb")]);
say("ESC and a non-sequence", [w("a\x1b\x01b"), w("a\x1b中b"), w("a\x1b\x1bb"), w("\x1b")]);
say("counted", [w("\x1b[31mword\x1b[0m", { countAnsiEscapeCodes: true }), w("\x9b31mhi\x9b39m", { countAnsiEscapeCodes: true })]);
say("transparent", [w("\u{1f469}\x1b[1m‍\x1b[22m\u{1f4bb}"), w("e\x1b[1ḿ"), w("\x1b[4m\u{1f1fa}\x1b[24m\u{1f1f8}")]);

// options: own or inherited, not Object.prototype's
(Object.prototype as any).countAnsiEscapeCodes = true;
(Object.prototype as any).ambiguousIsNarrow = false;
say("polluted", [w("\x1b[31mhello\x1b[39m", {}), w("★", {}), w("\x1b[31mhi", { countAnsiEscapeCodes: true }), w("\x1b[31mhi", { __proto__: { countAnsiEscapeCodes: true } } as any)]);
delete (Object.prototype as any).countAnsiEscapeCodes;
delete (Object.prototype as any).ambiguousIsNarrow;

// speed: a long run is counted without a cluster each
const long = "日\n".repeat(20000);
const t0 = Date.now();
say("long", [w(long), w(long, { countAnsiEscapeCodes: true }), w("日a".repeat(20000), { ambiguousIsNarrow: false })]);
say("long is quick", Date.now() - t0 < 3000);

// stripANSI: the escapes' grammar, a standalone C1 ST kept
const s = (x: string) => Bun.stripANSI(x);
say("strip nF", [s("ab\x1b(Bcd"), s("\x1b()()#;?31mtext"), s("ab\x1b#8d")]);
say("strip aborts", [s("ab\x1b[31\x18mcd"), s("ab\x1b[31\x9cmcd"), s("a\x1b\x9cb"), s("text\x1b[3\x1b[0mmore"), s("\x1b]0;t\x1b[31mtext"), s("a\x1bP q\x18b")]);
say("strip C1 ST", [s("abc\x9c") === "abc\x9c", s("a\x9cb") === "a\x9cb", s("\x9ctext") === "\x9ctext", s("\x9b31mhi") === "hi", s("a\x1b(Bb\x9cc") === "ab\x9cc"]);
say("strip same object", s("hello world") === "hello world");
say("strip width", w("a\x1b(Bb\x9cc") === w(s("a\x1b(Bb\x9cc")));

console.log(out.join("\n"));
