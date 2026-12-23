"""The literals at each language's own edges (gen.py --literals; doc/core/SPEC.md §32.60): what a front end reads, not what a program
computes. The random programs' literals are all in range, so a reader's fault at the edge never showed in them.

A program holds eight, each printed. Where a source text can be read at run time (Scheme's read, Python's and JavaScript's eval) the
refused ones stand among them, by their error's class; OCaml's refused ones are a program each (REFUSED), judged by refusal alone.
Seeds 1..len(programs(lang)).
"""
P = lambda *n: [str(x) for x in n]
E = [2 ** k + d for k in (7, 8, 15, 16, 30, 31, 32, 52, 53, 61, 62, 63, 64, 70) for d in (-1, 0, 1)]
FLOATS = ("1.7976931348623157e308 1.7976931348623159e308 4.9e-324 2.4703282292062327e-324 2.4703282292062328e-324 2.2250738585072014e-308 "
          "2.2250738585072011e-308 9007199254740993.0 9007199254740992.5 9007199254740993.00000001 1e22 1e23 0.1 0.30000000000000004 "
          "1.00000000000000011102230246251565 1.00000000000000011102230246251566 123456789012345678901234567890.0 5e-1 1E5 1e+5 0.000001 "
          "0.0000001 100000000000000000000.0 1000000000000000000000.0 8.41e21 6.62607015e-34 0e10 1e-400 179769313486231580793e289").split()

OCAML = [("show_i", s) for s in P(*[x for x in E if x <= 2 ** 62], -2 ** 62, 1 - 2 ** 62) + "0x3fffffffffffffff 0x4000000000000000 0x7fffffffffffffff -0x7fffffffffffffff -0x1 0o777777777777777777777 0b1 0B101 0XfF 0O17 1_000_000 0xf_f_ 1__0".split()]
OCAML += [("Int32.to_string", s) for s in "2147483647l 2147483648l -2147483648l 0x7fffffffl 0x80000000l 0xffffffffl -0xffffffffl 0b1l".split()]
OCAML += [("Int64.to_string", s) for s in "9223372036854775807L 9223372036854775808L -9223372036854775808L 0x7fffffffffffffffL 0x8000000000000000L 0xffffffffffffffffL 1_0L".split()]
OCAML += [("Nativeint.to_string", s) for s in "9223372036854775807n 9223372036854775808n -9223372036854775808n 0xffffffffffffffffn".split()]
OCAML += [("show_f", s) for s in FLOATS + "1. 1.e3 0x1p-1074 0x1.8p1 0x1.fffffffffffff8p0 0x1.fffffffffffff7p0 0x1p1024 1_0.5_0 0x1.921fb54442d18p+1 -0.".split()]
OCAML += [("show_s", s) for s in [r'"\065\x41\o101\u{41}\u{3bb}\u{1F600}"', '"a\\\n     b\\ c"', '{|raw \\n "q"|}', '{q|a|}b|q}', "\"\\\"\\\\\\'\\t\\b\\r\\n\"", r'"\255\000"', '"\u00e9"', '"a\nb"']]
OCAML += [("(fun c -> show_i (Char.code c))", s) for s in [r"'\''", "'\"'", r"'\\'", r"'\n'", r"'\000'", r"'\255'", r"'\xff'", r"'\o377'", "' '"]]
REFUSED = {"ocaml": P(2 ** 62 + 1, -2 ** 62 - 1, 2 ** 63, 2 ** 64) + "0x8000000000000000 0xffffffffffffffff -0x8000000000000000 0u10 0u9223372036854775807 "
           "2147483649l -2147483649l 0x100000000l 0u1l 9223372036854775809L -9223372036854775809L 0x10000000000000000L 0u1L "
           "9223372036854775809n 0b2 0o8 0x 0x_ff 1l5 0b 1e 1.5l 0xg".split()
           + [r"'\256'", r'"\256"', r'"\u{110000}"', r'"\u{D800}"', r"'\xg'", "''", '"abc', "function 1 .. 3 -> 0 | _ -> 1", 'function "a" .. "b" -> 0 | _ -> 1', "function 1.5 .. 'c' -> 0 | _ -> 1"]}

SCHEME = P(*E, *[-x for x in E if x > 2 ** 60]) + FLOATS + (
    "#xff #x-FF #b101 #o17 #d10 #e1.5 #i1/3 #x1/2 1/2 -4/6 6/3 1/0 0/5 +5 -0 -0.0 +inf.0 -inf.0 +nan.0 1. .5 -.5 +.5 1e3 #e1e3 #i10 #e1.2e-3 #x1e3 1e400 -1e400 #e1e22 "
    "0.1e1 1/3. 1e 1.2.3 --1 +- 1+ #xg #b2 1e1.5 #\\a #\\space #\\newline #\\x41 #\\x3bb #\\nul #\\delete #\\tab #\\( #\\x #\\xyz #\\x110000 "
    "#t #f #T |a\\x20;b| a|b\\x20;c|d ab\\x41;c ... -> + - #vu8(1\\x20;2) '() ()").split()
SCHEME += ['"a\\x41;b\\x3bb;"', '"a\\\\b\\"\\n\\t\\a"', '"a\\\n    b"', '"\\q"', '"\\x41"', "#vu8(0 255)", "#vu8(256)", "#(1 #(2) \"x\")", "(1 . 2)", "(1 . (2 . (3)))", "(1 . 2 3)",
           "( . 1)", "[1 2]", "[1 2)", "'a", "`(a ,b ,@c)", "#'x", "#;1 2", "#|x #|y|# z|# 3", "; c\n4", "(1 #;2 3)", ")", "(1"]

PYTHON = P(*E) + FLOATS + ("0x_ff 0xFF 0o17 0b101 1_000 1__0 _1 1_ 00 01 0_0 0b2 0o8 0x 1e 1_0.5_0 1_.5 1. .5 .5e-1 1j 1.5J 0j 1if 1else 0xfor 0777 0b1_01 08.5 0e0 "
    "9007199254740993 1e1_0 1e_1").split() + ["1" + "0" * 5000, "0x" + "f" * 5000 + " % 1000007", r"'\x41\101\u03bb\U0001F600\N{BULLET}'", r"'\777'", r"'\x4'", r"'\u12'",
    r"'\U00110000'", r"'\q\8'", r"b'\x41\377\u03bb'", "b'\xe9'", r"r'\n\''", r"rb'\x41'", "'a' 'b'", "'a' b'b'", "f'{1}' 'b' rf'\\{2}'", "'''a\nb'''", "'a\\\nb'", "'a", r"'\ud800'",
    "u'x'", "ur'x'", "f'{'", "f'}'", "f'{{}}{1!r:>4}'", "f'{1:{2}d}'", "f'{1=}'", "0_7", "1_000j", "...", "-2**2", "2**-1", "-1 .real", "1..real", "1.real"]

JS = P(*E) + FLOATS + ("0xff 0XfF 0b101 0o17 017 08 019 09.5 07.5 1_000 1__0 1_ _1 0_1 0x_f 0b2 0o8 0x 1e 1e+ 1. .5 1.e3 .5e-1 1n 0n 01n 1.5n 1e3n 0xffn 0b1n -1n 1_0n 1n/2n 5.toString "
    "5..toString() 5.0.toFixed(1) 0.0000001 123456789012345680000 1e21 1e-7 3in[] 3if 0xffffffffffffffff 0x1fffffffffffff8 0x20000000000001 0x20000000000003 0b100000000000000000000000000000000000000000000000000001 "
    "9007199254740993n 18446744073709551616n null undefined NaN").split() + [r'"\x41\101\u03bb\u{1F600}\0"', r'"\08"', r'"\8\9"', r'"\x4"', r'"\u12"', r'"\u{110000}"', r'"\q\'"', '"a\\\nb"', '"a\nb"', '"a',
    '"\u2028"', r"`\x41\u{41}${1}`", r"`\1`", r"`\u{`", r"String.raw`\u{`", '"use strict"; 017', '"use strict"; "\\1"', '"use strict"; 08', r'"use strict"; "\0"', "/a/dgimsuy.flags", "/a/gg", "/[/", "/(?<a>.)\\k<a>/u.source",
    "/\\u{1F600}/u.test('\\u{1F600}')", "-2**2", "2**-1", "({a:1,'b':2,3:4,[5]:6,0x10:7})", "({__proto__:null,a:1})", "\\u0061", "var \\u{61}b=3;ab", "<!-- c\n4", "1/*\n*/+1", "a\u2028", "[,]", "[1,,2]"]

HASKELL = [("show (%s :: Integer)", s) for s in P(*E) + "0xff 0XFF 0o17 0b101 1_000 0x_ff 1_000_000".split()]
HASKELL += [("show (%s :: Int)", s) for s in P(2 ** 63 - 1, 2 ** 63, 2 ** 63 + 1, 2 ** 64, 2 ** 64 + 5) + ["-9223372036854775808", "0xffffffffffffffff"]]
HASKELL += [("show (%s :: Word8)", s) for s in P(255, 256, 257, 511)] + [("show (%s :: Int8)", s) for s in P(127, 128, 255)] + [("show (%s :: Word)", s) for s in P(2 ** 64 - 1, 2 ** 64)]
HASKELL += [("show (%s :: Double)", s) for s in FLOATS] + [("show (%s :: Float)", s) for s in "3.4028235e38 3.4028236e38 1.0e-45 7.0e-46 16777217.0 0.1 1.17549435e-38".split()]
HASKELL += [("show %s", s) for s in [r'"\65\x41\o101\955\128512\&1\SOH\SO\&H\DEL\^A\^Z"', r'"a\   \b"', r'"\1234\&5"', r"'\''", "'\"'", r"'\n'", r"'\DEL'", r"'\x10FFFF'", "'\u03bb'", r'"\"\\\a\b\f\v"', '"\u00e9\u03bb"', r'"\200"']]
HASKELL += [("show %s", s) for s in ["(0.1 :: Double)", "(-1 `mod` 3 :: Int)", "((-1) `mod` 3 :: Int)", "(negate 5 `div` 2 :: Int)", "(- 5 `div` 2 :: Int)", "[1,3..9 :: Int]", "(2 ^ 3 ^ 2 :: Integer)"]]


def q(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def items(lang, n):
    """the lines of program n's literals: their texts, each printed or its refusal"""
    if lang == "scheme":
        return [f"(guard (x [#t (out {n} (list 'refused (if (lexical-violation? x) 'lexical 'other)))]) (out {n} (read (open-string-input-port {q("#!r6rs " + s)}))))" for s in SCHEME]
    if lang == "python":
        return [f"  try: out({n}, eval({ascii(s)}))\n  except SyntaxError as x: out({n}, type(x).__name__)" for s in PYTHON]
    if lang == "js":
        return [f"  try {{ out({n}, (0, eval)({q(s)})); }} catch (x) {{ out({n}, \"caught \" + caught(x)); }}" for s in JS]
    if lang == "ocaml":
        return [f"  out {n} ({f} ({s}));" for f, s in OCAML]
    return [f"out {n} ({f % s})" for f, s in HASKELL]


def programs(lang):
    k = 8
    total = len(items(lang, 0))
    out = []
    for n in range(1, (total + k - 1) // k + 1):
        ls = items(lang, n)[(n - 1) * k:n * k]
        if lang == "scheme":
            out.append(f"(define (p{n})\n  " + "\n  ".join(ls) + f")\n(program {n} p{n})\n")
        elif lang == "python":
            out.append(f"def p{n}():\n" + "\n".join(ls) + f"\nprogram({n}, p{n})\n")
        elif lang == "js":
            out.append(f"function p{n}() {{\n" + "\n".join(ls) + f"\n}}\nprogram({n}, p{n});\n")
        elif lang == "ocaml":
            out.append(f"let p{n} () =\n" + "\n".join(ls) + f"\n  ()\nlet () = program {n} p{n}\n")
        else:
            out.append(f"p{n} :: IO ()\np{n} = do {{ " + "\n  ; ".join(ls) + " }\n")
    return out
