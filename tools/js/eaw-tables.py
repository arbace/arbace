#!/usr/bin/env python3
# East Asian Width tables for js/bun/bun/ansi.ts (Bun.stringWidth, sliceAnsi, wrapAnsi): the ranges of UAX #11's Wide and Fullwidth
# (W, F) and Ambiguous (A) classes as flat [lo, hi, lo, hi, ...] lists, printed as TypeScript. Source: CPython 3.14's unicodedata
# (Unicode 16.0.0, `python3 -I tools/js/eaw-tables.py`), which holds EastAsianWidth.txt of 16.0.0; Unicode 17.0's additions to W
# that the 16.0.0 data lacks are the emoji with Emoji_Presentation=Yes in jdk26u's emoji-data.txt (17.0.0; the regional indicators are
# Emoji_Presentation and Neutral, not wide) and the Tangut components 187F8..187FF and 18D80..18DF2, which UAX #11 puts in W with
# the Tangut blocks (Bun's tests list them). Run with JDK=/path/to/jdk26u when it is not /root/jdk26u. Not part of any gate.
# Sources (nothing is added to the repository): (1) CPython 3.14.10's unicodedata, UCD 16.0.0, the oracle's pinned python
# (tools/pydump/python-apks.sha256, `bin/python3`; its EastAsianWidth.txt is https://www.unicode.org/Public/16.0.0/ucd/EastAsianWidth.txt,
# read here through unicodedata.east_asian_width, the file itself is not on the host); (2) emoji-data.txt of UCD 17.0.0, "Date:
# 2025-07-25, 17:54:31 GMT", https://www.unicode.org/Public/17.0.0/ucd/emoji/emoji-data.txt, as jdk26u (commit baf63fbe4) holds it at
# src/java.base/share/data/unicodedata/emoji/emoji-data.txt, SHA-256 2cb2bb9455cda83e8481541ecf5b6dfda66a3bb89efa3fa7c5297eccf607b72b.
# What it makes: the two flat range lists `wideRanges` (W and F, plus the 17.0 additions) and `ambiguousRanges` (A) that ansi.ts holds.
import os, re, unicodedata as u

jdk = os.environ.get("JDK", "/root/jdk26u")
ep = set()
for line in open(jdk + "/src/java.base/share/data/unicodedata/emoji/emoji-data.txt"):
    m = re.match(r"^([0-9A-F]+)(?:\.\.([0-9A-F]+))?\s*;\s*Emoji_Presentation", line)
    if m:
        ep.update(range(int(m.group(1), 16), int(m.group(2) or m.group(1), 16) + 1))
ep -= set(range(0x1F1E6, 0x1F200))


def runs(pred):
    out, s = [], None
    for c in range(0x110000):
        if pred(c):
            if s is None:
                s = c
        elif s is not None:
            out.append((s, c - 1))
            s = None
    if s is not None:
        out.append((s, 0x10FFFF))
    return out


wide = runs(lambda c: u.east_asian_width(chr(c)) in "FW" or c in ep or 0x187F8 <= c <= 0x187FF or 0x18D80 <= c <= 0x18DF2)
amb = runs(lambda c: u.east_asian_width(chr(c)) == "A")


def fmt(name, rs):
    nums = [("0x%x" % v) for r in rs for v in r]
    lines, cur = [], "  "
    for n in nums:
        if len(cur) + len(n) + 2 > 124:
            lines.append(cur.rstrip())
            cur = "  "
        cur += n + ", "
    lines.append(cur.rstrip())
    return "const %s: number[] = [\n%s\n];" % (name, "\n".join(lines))


print(fmt("wideRanges", wide))
print()
print(fmt("ambiguousRanges", amb))
