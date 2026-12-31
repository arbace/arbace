"""A fault planted in what the shared crate is made of, or in the crate, so that its judges can be asked whether they see it (bin/core-kernel c2r-crate-judge --mutants; the kernel demo's
ladder, --crate-plant). Arbace's own, EPL-1.0. It prints what it changed; status 1 where it finds no place.
  field KERNEL.rs          two neighbouring members of one size in a structure of the crate's change places, its assertion as it was: rustc must refuse the crate
  told KERNEL.rs           the same, and the assertion says so too, as if the forms had lied to both: the code of the units that read them must differ
  helper FORMS.ae ITEMS.tsv UNIT   one operator of a header's function, in the forms of UNIT alone (ITEMS: what the crate holds): it is another text than the crate's now, so
                           it must stay in that unit, whose code differs from its whole text's, and no other unit's may
  type|flags|entry|align OBJECT   that field of the header of one section that a program loads: judge.py must tell it"""
import re, struct, sys

PTR = re.compile(r'\*(?:mut|const) |Option<unsafe extern')
SIZE = {'u8': 1, 'i8': 1, 'bool': 1, 'u16': 2, 'i16': 2, 'u32': 4, 'i32': 4, 'u64': 8, 'i64': 8, 'usize': 8, 'isize': 8}


def size(t): return 8 if PTR.match(t) else SIZE.get(t)


def swapped(text, told):
    """(the text with the two members in the other order, what was done). Of all such pairs the one whose first member the crate's functions read most often (by the members' names), of equals the smallest structure's: a pair nobody reads shows nothing."""
    best = None
    for m in re.finditer(r'\npub struct (\w+) \{\n((?:    pub [^\n]*,\n)+)\}\nconst _: \(\) = assert!\((.*?)\n?\);\n', text, re.S):
        ls = m[2].splitlines()
        for k in range(len(ls) - 1):
            (a, s), (b, t) = (re.fullmatch(r'    pub (?:r#)?(\w+): (.*),', x).groups() for x in ls[k:k + 2])
            if not size(s) or size(s) != size(t): continue
            at = [re.search(r'(offset_of!\(\s*%s,\s*(?:r#)?%s\s*\) == )(\d+)' % (m[1], x), m[3]) for x in (a, b)]
            if not all(at): continue
            n = min(len(re.findall(r'\)\.(?:r#)?%s\b' % x, text)) for x in (a, b))
            if n and (best is None or (n, -len(ls)) > best[0]): best = (n, -len(ls)), m, k, a, b, at
    if not best: raise SystemExit('plant: no structure of the crate has two members of one size that its functions read')
    _, m, k, a, b, at = best
    ls = m[2].splitlines(True); ls[k:k + 2] = ls[k + 1], ls[k]
    said = m[3]
    if told: said = said.replace(at[0][0], at[0][1] + '\0').replace(at[1][0], at[1][1] + at[0][2]).replace('\0', at[1][2])
    return text[:m.start(2)] + ''.join(ls) + text[m.end(2):m.start(3)] + said + text[m.end(3):], 'struct %s: %s and %s have changed places%s' % (m[1], a, b, ', and its assertion says so' if told else '')


def end(t, i):
    """The place behind the form that begins at I of the forms' text T."""
    d = 0
    while True:
        c = t[i]
        if c == '"':
            i += 1
            while t[i] != '"': i += 2 if t[i] == '\\' else 1
        elif c == '\\': i += 1
        elif c in '([{': d += 1
        elif c in ')]}': d -= 1
        i += 1
        if d == 0: return i


OPS = {'==': '!=', '!=': '==', '+': '-', '-': '+', '<': '>=', '<=': '>'}


def helper(text, rows, unit):
    """The forms with one operator changed in the first function of a header's that this unit and another take from the crate."""
    for r in rows:
        if r[0] != unit or r[1] != 'fn' or r[3] != 'crate' or int(r[5]) < 2: continue
        m = re.search(r'\((?:rs/)?(?:pub |unsafe )*(?:rs/)?fn (?:r#)?%s[ \n]' % re.escape(r[2]), text)
        if not m: continue
        e = end(text, m.start())
        for o in re.finditer(r'\((==|!=|<=|<|\+|-) (?=[^)]* )', text[m.start():e]):
            i = m.start() + o.start(1)
            return text[:i] + OPS[o[1]] + text[i + len(o[1]):], 'fn %s, in %s alone: %s for %s' % (r[2], unit, OPS[o[1]], o[1])
    raise SystemExit('plant: no function that %s shares has an operator to change' % unit)


def section(b, how):
    """The object's bytes with one field of a loaded section's header changed: the first with contents that isn't code, else the first."""
    at, = struct.unpack_from('<Q', b, 40); n, names = struct.unpack_from('<HH', b, 60); b = bytearray(b)
    head = lambda i: struct.unpack_from('<IIQQQQIIQQ', b, at + 64 * i)
    have = [i for i in range(n) if head(i)[2] & 2 and head(i)[5]]
    if not have: raise SystemExit('plant: no section that a program loads')
    i = next((i for i in have if not head(i)[2] & 4 and head(i)[1] == 1), have[0]); h = head(i); s = head(names)[4] + h[0]
    where, form, old, new = {'type': (4, '<I', h[1], 0x70000001), 'flags': (8, '<Q', h[2], h[2] ^ 1), 'entry': (56, '<Q', h[9], h[9] + 8), 'align': (48, '<Q', h[8], max(h[8], 1) * 64)}[how]
    struct.pack_into(form, b, at + 64 * i + where, new)
    return bytes(b), '%s of %s: %d for %d' % (how, bytes(b[s:b.index(0, s)]).decode(), new, old)


def main(how, file, *more):
    if how in ('type', 'flags', 'entry', 'align'):
        new, what = section(open(file, 'rb').read(), how); open(file, 'wb').write(new); print(what); return
    t = open(file).read()
    new, what = helper(t, [l.rstrip('\n').split('\t') for l in open(more[0])], more[1]) if how == 'helper' else swapped(t, {'field': False, 'told': True}[how])
    open(file, 'w').write(new)
    print(what)


if __name__ == '__main__': main(*sys.argv[1:])
