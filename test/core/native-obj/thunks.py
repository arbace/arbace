# THEIRS OURS [BARE...]: what the options of thunks.c ask of ours, an amd64 object, beside gcc's of the same text. One line, status 1 with the first thing that is wrong.
#  - the functions both have by one name begin with endbr64 in both or in neither
#  - each function of ours has 16 no-ops before it and one row in __patchable_function_entries, which names their start; there is no other row
#  - no return and no jump or call by a register in our code but in the functions BARE; a call of the thunk of r8 to r15 has the prefix 2e, one of another register none
import re, struct, subprocess, sys


def read(path):
    b = open(path, 'rb').read()
    shoff, = struct.unpack_from('<Q', b, 40)
    n, names = struct.unpack_from('<HH', b, 60)
    secs = [struct.unpack_from('<IIQQQQIIQQ', b, shoff + 64 * i) for i in range(n)]
    data = [b'' if s[1] == 8 else b[s[4]:s[4] + s[5]] for s in secs]
    word = lambda t, o: t[o:t.index(b'\0', o)].decode()
    syms = []
    for i, s in enumerate(secs):
        if s[1] == 2:
            for o in range(0, s[5], 24):
                nm, info, _, shndx, value, size = struct.unpack_from('<IBBHQQ', data[i], o)
                syms.append((word(data[s[6]], nm), info & 15, shndx, value))
    rels = []  # (section, offset, symbol, addend)
    for i, s in enumerate(secs):
        if s[1] == 4:
            for o in range(0, s[5], 24):
                at, info, add = struct.unpack_from('<QQq', data[i], o)
                rels.append((s[7], at, syms[info >> 32], add))
    return [word(data[names], s[0]) for s in secs], secs, data, syms, rels


def wrong(what):
    print(what)
    sys.exit(1)


def functions(o):
    return {y[0]: (y[2], y[3]) for y in o[3] if y[1] == 2 and 0 < y[2] < 0xff00}


theirs, ours, bare = read(sys.argv[1]), read(sys.argv[2]), set(sys.argv[3:])
ft, fo = functions(theirs), functions(ours)
marked = lambda o, at: o[2][at[0]][at[1]:at[1] + 4] == b'\xf3\x0f\x1e\xfa'
both = sorted(set(ft) & set(fo))
if not any(marked(theirs, ft[f]) for f in both) or all(marked(theirs, ft[f]) for f in both):
    wrong('gcc marks all of the functions compared or none: nothing is compared')
for f in both:
    if marked(theirs, ft[f]) != marked(ours, fo[f]):
        wrong(f'{f} begins with{"out" if marked(theirs, ft[f]) else ""} endbr64, not so in gcc\'s')
names, secs, data, syms, rels = ours
rows = sorted((y[2], y[3] + add) for s, at, y, add in rels if names[s] == '__patchable_function_entries')
for f, (s, at) in sorted(fo.items()):
    if at < 16 or data[s][at - 16:at] != b'\x90' * 16:
        wrong(f'{f} has no 16 no-ops before it')
    if rows.count((s, at - 16)) != 1:
        wrong(f'{f} has {rows.count((s, at - 16))} rows that name the no-ops before it')
if len(rows) != len(set(fo.values())):
    wrong(f'{len(rows)} rows for {len(set(fo.values()))} functions')
calls = 0
for s, at, y, add in rels:
    m = re.fullmatch(r'__x86_indirect_thunk_(r\w+)', y[0])
    if m and secs[s][2] & 4:
        calls += 1
        if (data[s][at - 2] == 0x2e) != bool(re.fullmatch(r'r(8|9|1[0-5])', m[1])):
            wrong(f'a call of {y[0]} at {names[s]}+{at - 1:#x} with{"" if data[s][at - 2] == 0x2e else "out"} the prefix cs')
if not calls:
    wrong('no call through a thunk')
f = None
for l in subprocess.run(['objdump', '-d', '--no-show-raw-insn', sys.argv[2]], capture_output=True, text=True, check=True).stdout.splitlines():
    if m := re.fullmatch(r'[0-9a-f]+ <(.*)>:', l):
        f = m[1]
    elif re.search(r'\t(notrack |bnd |cs )*(ret|(call|jmp)q? +\*)', l) and f not in bare:
        wrong(f'a bare branch in {f}:{l.split(":", 1)[1]}')
print(f'{len(both)} functions marked as gcc\'s, {len(rows)} with room, {calls} calls through a thunk')
