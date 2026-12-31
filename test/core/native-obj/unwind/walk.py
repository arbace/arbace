#!/usr/bin/env python3
"""walk.py OBJDUMP-TEXT OBJECT [red-zone [NAME...]]: every instruction of an x86-64 object's functions, along every way through them, against the object's own .eh_frame (cfi-1229).

What is true is reckoned from the machine's code alone, as objdump writes it: where RSP and RBP stand from the frame's end (the CFA), which registers and which cells of
the frame hold what the caller had in the registers that it finds again. What is told is read from .eh_frame by a small reader of the table, of its own (DWARF 5, 6.4).
At each instruction the two must agree: the CFA, the return address's cell, each kept register. A table isn't compared with another compiler's: it need only be true.
Under RSP nothing is kept: a signal or an interrupt writes there. With `red-zone` (another compiler's code for a program) 128 bytes are, and
the functions NAME are left out.
Status 1 with the first disagreement, a function without a table, or a table of no function.
"""
import re, struct, sys

RED = 128 if sys.argv[3:4] == ['red-zone'] else 0
KEPT = {'rbx': 3, 'rbp': 6, 'r12': 12, 'r13': 13, 'r14': 14, 'r15': 15}
WHOLE = {}
for r, parts in {'rbx': 'rbx ebx bx bl bh', 'rbp': 'rbp ebp bp bpl', 'rsp': 'rsp esp sp spl'}.items():
    for q in parts.split(): WHOLE[q] = r
for r in ('r12', 'r13', 'r14', 'r15'):
    for q in ('', 'd', 'w', 'b'): WHOLE[r + q] = r


def die(*w):
    print(*w); sys.exit(1)


# ---- the object: its sections, functions and tables
b = open(sys.argv[2], 'rb').read()
shoff, = struct.unpack_from('<Q', b, 40); shnum, shstr = struct.unpack_from('<HH', b, 60)
SH = [struct.unpack_from('<IIQQQQIIQQ', b, shoff + 64 * i) for i in range(shnum)]
text = lambda t, o: b[SH[t][4] + o:b.index(b'\0', SH[t][4] + o)].decode()
NAME = [text(shstr, h[0]) for h in SH]
SYM, functions = [], {}
for h in SH:
    if h[1] == 2:
        for i in range(h[5] // 24):
            n, info, _, sec, val, size = struct.unpack_from('<IBBHQQ', b, h[4] + 24 * i); SYM.append((sec, val))
            if info & 15 == 2 and sec: functions[(sec, val)] = (text(h[6], n), size)


def leb(p, signed=False):
    v = s = 0
    while True:
        c = b[p]; p += 1; v |= (c & 127) << s; s += 7
        if c < 128: break
    return (v - (1 << s) if signed and c & 64 else v), p


def told(cie, fde):
    """The rows of one table: [(from this byte on, (register, offset), {register: place})]."""
    (caf, daf, start, end), (p, stop) = cie, fde
    at, cfa, rules, rows, stack, first = 0, None, {}, [], [], None
    for (p, stop, head) in ((start, end, True), (p, stop, False)):
        if not head: first = dict(rules)
        while p < stop:
            op = b[p]; p += 1; hi, lo = op & 0xc0, op & 63; step = None
            if hi == 0x40: step = lo
            elif hi == 0x80: v, p = leb(p); rules[lo] = v * daf
            elif hi == 0xc0: rules.pop(lo, None) if lo not in first else rules.__setitem__(lo, first[lo])
            elif op == 0: pass
            elif op in (2, 3, 4): n = 1 << (op - 2); step = int.from_bytes(b[p:p + n], 'little'); p += n
            elif op == 0x0a: stack.append((cfa, dict(rules)))
            elif op == 0x0b: cfa, rules = stack.pop()
            elif op == 0x0c: r, p = leb(p); o, p = leb(p); cfa = (r, o)
            elif op == 0x0d: r, p = leb(p); cfa = (r, cfa[1])
            elif op == 0x0e: o, p = leb(p); cfa = (cfa[0], o)
            else: die('a table with the operation', hex(op), 'that this reader has not')
            if step: rows.append((at, cfa, dict(rules))); at += step * caf
    rows.append((at, cfa, dict(rules)))
    return rows


tables = {}
if '.eh_frame' in NAME:
    i = NAME.index('.eh_frame'); base, size = SH[i][4], SH[i][5]; moved = {}
    for h in SH:
        if h[1] == 4 and h[7] == i:
            for k in range(h[5] // 24):
                off, info, add = struct.unpack_from('<QQq', b, h[4] + 24 * k); sec, val = SYM[info >> 32]; moved[off] = (sec, val + add)
    p, cies = base, {}
    while p < base + size:
        n, = struct.unpack_from('<I', b, p)
        if n == 0: break
        ident, = struct.unpack_from('<I', b, p + 4); body, stop = p + 8, p + 4 + n
        if ident == 0:
            q = b.index(b'\0', body + 1) + 1
            if b[body + 1:q - 1] != b'zR': die('a table of the kind', b[body + 1:q - 1])
            caf, q = leb(q); daf, q = leb(q, True); ra, q = leb(q); k, q = leb(q)
            if ra != 16: die('the return address by the number', ra)
            cies[p] = (caf, daf, q + k, stop)
        else:
            k, q = leb(body + 8); place = moved[body - base]
            if place in tables: die('two tables of', functions.get(place, place))
            tables[place] = (struct.unpack_from('<I', b, body + 4)[0], told(cies[p + 4 - ident], (q + k, stop)))
        p = stop
for at, (name, size) in functions.items():
    if at not in tables: die('no table of', name)
    if tables[at][0] != size: die('the table of', name, 'is of', tables[at][0], 'bytes, the function of', size)
for at in tables:
    if at not in functions: die('a table of no function at', at)

# ---- the code
insns, sec = {}, None
for l in open(sys.argv[1]):
    m = re.match(r'Disassembly of section (.*):$', l)
    if m: sec = NAME.index(m[1]); insns[sec] = []; continue
    m = re.match(r' *([0-9a-f]+):\t(.*)$', l)
    if m and sec is not None:
        t = re.sub(r'\s*(#.*|<[^>]*>)', '', m[2]).strip(); t = re.sub(r'^((lock|rep\w*|notrack|bnd|data16|[c-g]s)\s+)+', '', t)
        insns[sec].append((int(m[1], 16), t))


def operands(s):
    out, d, x = [], 0, ''
    for c in s:
        if c == ',' and d == 0: out.append(x); x = ''; continue
        d += (c == '(') - (c == ')'); x += c
    return out + [x] if x else out


reg = lambda o: WHOLE.get(o[1:]) if o.startswith('%') else None
UNWRITTEN = re.compile(r'(cmp|test|push|bt|nop|prefetch|call|j|verr|verw|clflush|inv|lgdt|lidt|ptest|ud|int|lfence|mfence|sfence|cld|std|cli|sti)([bwlq]|$|[a-z]*$)')


class Frame:
    """What is true at one instruction: sp and bp their distance up to the CFA (None: not known), held {register: whose value of the caller's}, cells {place from the CFA: whose}."""
    def __init__(s, sp, bp, held, cells): s.sp, s.bp, s.held, s.cells = sp, bp, held, cells
    def key(s): return (s.sp, s.bp, tuple(sorted(s.held.items())), tuple(sorted(s.cells.items())))
    def copy(s): return Frame(s.sp, s.bp, dict(s.held), dict(s.cells))


def cell(f, o):
    m = re.fullmatch(r'(-?0x[0-9a-f]+)?\(%(rsp|rbp)\)', o)
    if not m: return None
    here = f.sp if m[2] == 'rsp' else f.bp
    return None if here is None else int(m[1] or '0', 16) - here


def width(op, args):
    """The bytes that a store writes at most."""
    r = args[0][1:] if len(args) > 1 and args[0].startswith('%') else ''
    if re.fullmatch(r'[re]\w\w|r\d+d?|[a-d][lhx]|[sd]il?|[sb]pl?|r\d+[wb]', r) and op != 'movnti':
        return 8 if r in KEPT or re.fullmatch(r'r\w\w|r\d', r) and not re.fullmatch(r'r\d+[dwb]', r) else 4
    if op in ('stmxcsr', 'fnstcw', 'fstcw'): return 4
    if r.startswith('xmm') and op in ('movss', 'movd', 'movsd', 'movq'): return 4 if op in ('movss', 'movd') else 8  # (the others 16, or taken for it)
    return {'b': 1, 'w': 2, 'l': 4, 'q': 8}.get(op[-1], 16) if op.startswith(('mov', 'add', 'sub', 'and', 'or', 'xor', 'inc', 'dec', 'neg', 'not', 'sh', 'sa')) and not r.startswith('xmm') else 16


def after(f, op, args):
    f = f.copy()
    def lower(n):
        if f.sp is not None: f.sp += n
    def drop():  # what lies under RSP is anybody's
        if f.sp is not None: f.cells = {k: v for k, v in f.cells.items() if k >= -f.sp - RED}
    def give(r, v, dist=None):
        if r == 'rsp': f.sp = dist
        else:
            f.held[r] = v
            if r == 'rbp': f.bp = dist
        drop()
    if op.startswith('push'):
        lower(8)
        if f.sp is not None: f.cells[-f.sp] = f.held.get(reg(args[0])) if args and reg(args[0]) in KEPT else None
    elif op.startswith('pop') and op != 'popcnt' and not op.startswith('popf'):
        v = f.cells.get(-f.sp) if f.sp is not None else None
        lower(-8); r = reg(args[0])
        if r: give(r, v)
        drop()
    elif op.startswith('popf'): lower(-8); drop()
    elif op in ('leave', 'leaveq'):
        f.sp = f.bp; v = f.cells.get(-f.sp) if f.sp is not None else None; lower(-8); give('rbp', v)
    elif op.startswith('xchg') or op.startswith('xadd'):
        x, y = args; vx, vy = f.held.get(reg(x)), f.held.get(reg(y)); cx, cy = cell(f, x), cell(f, y)
        if cx is not None: vx = f.cells.get(cx)
        if cy is not None: vy = f.cells.get(cy)
        if op.startswith('xadd'): vx = None
        for o, c, v in ((x, cx, vy), (y, cy, vx)):
            if reg(o): give(reg(o), v)
            elif c is not None: f.cells[c] = v
    elif op == 'cpuid': give('rbx', None)
    elif args and not UNWRITTEN.fullmatch(op):
        d = args[-1]; r = reg(d); src = args[0]; full = d[1:] == r
        if r:
            if r == 'rsp' and op in ('sub', 'add') and src.startswith('$'):
                n = int(src[1:], 16); n -= (1 << 64) if n >> 63 else 0; lower(n if op == 'sub' else -n); drop()
            elif op.startswith('mov') and len(args) == 2 and full:
                s = reg(src); c = cell(f, src)
                dist = {'rsp': f.sp, 'rbp': f.bp}.get(s) if src[1:] == s else None
                give(r, f.held.get(s) if s and src[1:] == s else f.cells.get(c) if c is not None else None, dist)
            elif op.startswith('lea') and full and cell(f, src) is not None: give(r, None, -cell(f, src))
            else: give(r, None)
        else:
            c = cell(f, d)
            if c is not None:  # a store in the frame: whose value a whole register holds, or nobody's
                for k in [k for k in f.cells if c - 8 < k < c + width(op, args)]: del f.cells[k]
                s = reg(src)
                if op.startswith('mov') and s in KEPT and src[1:] == s: f.cells[c] = f.held.get(s)
    return f


steps, silent = 0, 0
for (sec, start), (name, size) in sorted(functions.items()):
    if name in sys.argv[4:]: continue
    code = {a: (t, n) for (a, t), n in zip(insns[sec], [a for a, _ in insns[sec][1:]] + [start + size]) if start <= a < start + size}
    rows = tables[(sec, start)][1]; seen = {}
    def agree(a, f):
        t = code[a][0]; where = f'{name}+{a - start:x} ({t})'
        _, cfa, rules = [r for r in rows if r[0] <= a - start][-1]
        here = {7: f.sp, 6: f.bp}.get(cfa[0])
        if here is None: die(where + ':', 'the table reckons from the register', cfa[0], 'whose place is not known here')
        if cfa[1] != here: die(where + ':', 'the frame ends', here, 'bytes on, the table says', cfa[1])
        if rules.get(16) != -8: die(where + ':', 'the return address told at', rules.get(16))
        for r, n in KEPT.items():
            if n in rules:
                if f.cells.get(rules[n]) != r: die(where + ':', r, 'is not at', rules[n], 'as the table says')
            elif f.held.get(r) != r: die(where + ':', r, 'has another value, and the table says nothing of it')
    todo = [(start, Frame(8, None, {r: r for r in KEPT}, {}))]; leaps = []
    while True:
        while todo:
            a, f = todo.pop()
            if a not in code: continue  # (a jump out, or the end behind a call that does not return)
            s = seen.setdefault(a, set())
            if f.key() in s: continue
            if len(s) > 64: die(name, 'has more ways to an instruction than this walk follows')
            s.add(f.key()); agree(a, f); steps += 1
            t, behind = code[a]; op, _, rest = t.partition(' '); args = [x.strip() for x in operands(rest.strip())]
            m = re.fullmatch(r'(?:[0-9a-f]+)', args[0]) if op.startswith('j') and args else None
            if m: todo.append((int(args[0], 16), f))
            if op.startswith('jmp'):
                if args[0].startswith('*'): leaps.append(f)
                continue
            if op.startswith('ret') or op == 'ud2': continue
            todo.append((behind, after(f, op, args)))
        # (a jump by a value comes to what nothing else does, behind a way out)
        left = [a for a in sorted(code) if a not in seen and code[a][0].partition(' ')[0] not in ('nop', 'nopw', 'nopl', 'xchg', 'int3', 'cs')]
        if not left or not leaps: break
        todo = [(left[0], f) for f in leaps]
    silent += len(left)
print(f'{len(functions)} functions, {steps} steps' + (f', {silent} instructions that nothing comes to' if silent else ''))
