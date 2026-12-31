#!/usr/bin/env python3
"""calls.py SEED N V OUT: OUT.c and OUT.main.c, random functions for native-obj-judge's fixtures of a program's object (--hosted): N signatures and V variadic ones
over integers, floats, doubles, x87 values, aggregates and complex values. Each is called both ways: a_K of OUT.c by main, c_K of main by b_K of OUT.c, every
second one through a pointer. A value is made and shown by its address alone (make_T, show_T of main), so that what is judged is the calls.
test/core/native-obj/hosted-calls.c and .main.c are its output for 3 16 10. With a fifth argument, arm64, values that AAPCS64 has rules of its own for besides: aggregates of one floating
kind of up to four elements, nested, in arrays, of binary128, those of 16 bytes' alignment; a64/hosted-calls.c is its output for 5 20 14 arm64."""
import random, sys
a64 = len(sys.argv) > 5 and sys.argv[5] == 'arm64'
seed, N, V, out = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
R = random.Random(seed)
scalars = {'sc': 'signed char', 'us': 'unsigned short', 'si': 'int', 'ui': 'unsigned', 'sl': 'long', 'ul': 'unsigned long', 'bo': '_Bool', 'pt': 'char *',
           'fl': 'float', 'db': 'double', 'ld': 'long double', 'cf': '_Complex float', 'cd': '_Complex double', 'ti': '__int128'}
structs = {'Sdd': 'double a, b;', 'Sld': 'long a; double b;', 'Sdl': 'double a; long b;', 'Sff': 'float a, b;', 'Sfff': 'float a, b, c;', 'Sfi': 'float a; int b;',
           'Sifd': 'int a; float b; double c;', 'Slll': 'long a, b, c;', 'Sx': 'long double a;', 'Sccc': 'char a, b, c;', 'Sd': 'double a;', 'Sf': 'float a;', 'Scd': 'char a; double b;',
           'Sffff': 'float a, b, c, d;', 'Sddd': 'double a, b, c;', 'Siiff': 'int a, b; float c, d;', 'Sfl': 'float a; long b;', 'Sl': 'long a;', 'Sll': 'long a, b;', 'Sffi': 'float a, b; int c;'}
fields = {'Ud': 'union Ud { double a; long b; };', 'Uf': 'union Uf { float a; int b; };'}
if a64:
    scalars |= {'cl': '_Complex long double'}
    structs |= {'Sdddd': 'double a, b, c, d;', 'Sxx': 'long double a, b;', 'Sxxxx': 'long double a, b, c, d;', 'Sxl': 'long double a; long b;', 'Sddddd': 'double a, b, c, d, e;', 'Sfd': 'float a; double b;'}
    fields |= {'Uaf': 'union Uaf { float a; float v[3]; };', 'Und': 'union Und { struct { double a; struct { double b[2]; } c; } n; double a; };', 'Uti': 'union Uti { long a; __int128 b; };', 'Ual': 'union Ual { long a; long b[2]; } __attribute__((aligned(16)));'}
def ctype(t): return scalars.get(t) or ('union ' if t[0] == 'U' else 'struct ') + t
def names(t): return [x.strip() for d in structs[t].split(';') if d.strip() for x in d.split(None, 2 if d.strip().startswith('long double') else 1)[-1].split(',')]
types = '\n'.join(f'struct {t} {{ {b} }};' for t, b in structs.items()) + '\n' + '\n'.join(fields.values()) + '\n'
alls = list(scalars) + list(structs) + list(fields)
weight = [3 if t in ('fl', 'db', 'si', 'sl') else 2 if t in ('ld', 'Sdd', 'Sld', 'Sdl') else 1 for t in alls]
pick = lambda ts=alls, w=weight: R.choices(ts, w)[0]
fix = lambda s: s.replace('char * *', 'char **').replace('const char **', 'char *const *')
decls = types + fix(''.join(f'void make_{t}({ctype(t)} *p, int k); void show_{t}(const {ctype(t)} *p);\n' for t in alls))
def body(name, ret, ps):
    s = f'{ctype(ret) if ret else "void"} {name}({", ".join(ctype(t) + " p%d" % i for i, t in enumerate(ps)) or "void"}) {{ '
    s += ''.join(f'show_{t}(&p{i}); ' for i, t in enumerate(ps))
    return s + (f'{ctype(ret)} r; make_{ret}(&r, {R.randrange(1000)}); return r; }}' if ret else '}')
def call(fn, ret, ps, proto, ptr, fixed=''):
    s = '{ ' + ''.join(f'{ctype(t)} v{i}; make_{t}(&v{i}, {R.randrange(1000)}); ' for i, t in enumerate(ps))
    if ptr: s += f'{proto("(*volatile f)")} = {fn}; '
    c = f'{"f" if ptr else fn}({", ".join(([fixed] if fixed else []) + ["v%d" % i for i in range(len(ps))])})'
    return s + (f'{ctype(ret)} r = {c}; show_{ret}(&r); ' if ret else c + '; ') + '}'
vtypes = [t for t in alls if t not in ('sc', 'us', 'bo', 'fl', 'cf')]
A, B, M, P = [], [], [], []
# those that a random draw seldom has: a value of two registers where one is left, of either kind
edges = [('Sll', ['sl'] * 5 + ['Sll', 'si', 'db']), ('Sdd', ['db'] * 7 + ['Sdd', 'fl', 'si']), ('Sld', ['si'] * 5 + ['ti', 'Sld', 'sl']), ('Sffff', ['db'] * 7 + ['Sffff'] + ['sl'] * 5 + ['Sdl', 'Sll'])]
if a64: # (what is left of the registers of a kind when an aggregate doesn't fit, and what comes behind it; a pair at an odd register; the stack's odd word)
    edges = [('Sdddd', ['db'] * 6 + ['Sddd', 'db', 'fl', 'Sf']), ('Sxxxx', ['ld'] * 7 + ['Sxx', 'ld', 'db', 'si']), ('Uti', ['si', 'ti', 'sl', 'Uti', 'si', 'ti', 'sl', 'ti']), ('Slll', ['Slll', 'sl', 'Ual'] + ['sl'] * 5 + ['Sll', 'si']),
             ('Und', ['Sffff', 'Uaf', 'Sff', 'Sf', 'fl', 'us', 'ld']), ('cl', ['ld'] * 5 + ['cl', 'cl', 'cf', 'fl']), ('Sfff', ['Sddddd', 'Sxl', 'Sfd', 'cf', 'cd', 'Sdddd', 'cd', 'cf'])]
for k in range(N):
    ret = R.choice([None] + [pick() for _ in range(6)]); ret = 'ld' if ret == 'Sx' and not a64 else ret
    ps = [pick() for _ in range(R.choice([0, 1, 2, 3, 4, 6, 9, 12, 16]))]
    if k < len(edges): ret, ps = edges[k]
    proto = lambda n, ret=ret, ps=ps: f'{ctype(ret) if ret else "void"} {n}({", ".join(ctype(t) for t in ps) or "void"})'
    A.append(body(f'a_{k}', ret, ps)); M.append(body(f'c_{k}', ret, ps)); P += [proto(f'a_{k}') + ';', proto(f'c_{k}') + ';', f'void b_{k}(void);']
    B.append(f'void b_{k}(void) {call(f"c_{k}", ret, ps, proto, k % 2)}'); M.append(f'static void m_{k}(void) {call(f"a_{k}", ret, ps, proto, k % 2)}')
def vbody(name, ps, k):
    fx = ps[:k]
    s = f'int {name}(int n{"".join(", " + ctype(t) + " p%d" % i for i, t in enumerate(fx))}, ...) {{ __builtin_va_list l, m; __builtin_va_start(l, {"p%d" % (k - 1) if k else "n"}); '
    s += ''.join(f'show_{t}(&p{i}); ' for i, t in enumerate(fx))
    for i, t in enumerate(ps[k:]):
        if i == 2: s += '__builtin_va_copy(m, l); '
        s += f'{{ {ctype(t)} x = __builtin_va_arg(l, {ctype(t)}); show_{t}(&x); }} '
    if len(ps) - k > 2: s += f'{{ {ctype(ps[k + 2])} x = __builtin_va_arg(m, {ctype(ps[k + 2])}); show_{ps[k + 2]}(&x); }} '
    return s + f'__builtin_va_end(l); return n + {len(ps)}; }}'
for k in range(N, N + V):
    f = R.choice([0, 0, 1, 2, 5]); ps = [pick() for _ in range(f)] + [pick(vtypes, [weight[alls.index(t)] for t in vtypes]) for _ in range(R.choice([1, 2, 3, 6, 10, 14]))]
    proto = lambda n, ps=ps, f=f: f'int {n}(int{"".join(", " + ctype(t) for t in ps[:f])}, ...)'
    A.append(vbody(f'a_{k}', ps, f)); M.append(vbody(f'c_{k}', ps, f)); P += [proto(f'a_{k}') + ';', proto(f'c_{k}') + ';', f'void b_{k}(void);']
    B.append(f'void b_{k}(void) {call(f"c_{k}", "si", ps, proto, k % 2, str(k))}'); M.append(f'static void m_{k}(void) {call(f"a_{k}", "si", ps, proto, k % 2, str(k))}')
make, show = [], []
pats = {'fl': '(float) ((k * 37 - 9000) / 8.0f)', 'db': '(k * 1234567 - 400000000) / 1024.0', 'ld': '(k * 1234567 - 400000000) / 3.0L', 'pt': '(char *) (k * 4097L)', 'bo': 'k & 1',
        'cf': '__builtin_complex(k / 4.0f, -k / 2.0f)', 'cd': '__builtin_complex(k / 5.0, -k / 7.0)', 'ti': '((__int128) (k * 77L - 30000) << 60) + k'}
pats['cl'] = '__builtin_complex(k / 3.0L, -k / 11.0L)'
fmt = {'fl': ('%a', '(double) *p'), 'db': ('%a', '*p'), 'ld': ('%La', '*p'), 'pt': ('%p', '*p'), 'cf': ('%a,%a', '(double) __real__ *p, (double) __imag__ *p'), 'cd': ('%a,%a', '__real__ *p, __imag__ *p'), 'cl': ('%La,%La', '__real__ *p, __imag__ *p'),
       'ti': ('%lx:%lx', '(long) (*p >> 64), (long) *p')}
for t in scalars:
    make.append(f'void make_{t}({ctype(t)} *p, int k) {{ *p = {pats.get(t, "k * 7919L - 3000000")}; }}')
    f, a = fmt.get(t, ('%ld', '(long) *p')); show.append(f'void show_{t}(const {ctype(t)} *p) {{ printf(" {t}={f}", {a}); }}')
for t in list(structs) + list(fields):
    ns = names(t) if t in structs else ['a']
    make.append(f'void make_{t}({ctype(t)} *p, int k) {{ {" ".join(f"p->{n} = k * {i + 3} / 2.0 + {i};" for i, n in enumerate(ns))} }}')
    show.append(f'void show_{t}(const {ctype(t)} *p) {{ printf(" {t}={" ".join(["%La"] * len(ns))}", {", ".join(f"(long double) p->{n}" for n in ns)}); }}')
open(out + '.c', 'w').write('/* Our own writing: test/core/native-obj/hosted/calls.py %d %d %s.\n * nobj-with: --hosted\n * nobj-regs: body\n' % (seed, N, str(V) + (' arm64' if a64 else ''))
    + ''.join(f' * nobj-mutant: {m}\n' for m in (() if a64 else ('aggr-integer', 'aggr-split', 'aggr-pair', 'float-as-double', 'call-al', 'va-floats', 'va-first', 'va-float-step', 'va-stack', 'va-save')))
    + ''.join(f' * nobj-mutant-arm64: {m}\n' for m in ('aggr-split', 'aggr-late', 'aggr-pair', 'aggr-hidden', 'aggr-even', 'float-as-double', 'vec-seven', 'vec-late', 'vec-narrow', 'vec-half', 'vec-result', 'va-floats', 'va-first', 'va-first-vec', 'va-float-step', 'va-stack', 'va-save') if a64 or m not in ('aggr-late', 'aggr-hidden')) + ' */\n'
    + decls + '\n'.join(P) + '\n' + '\n'.join(A + B) + '\n')
open(out + '.main.c', 'w').write('/* Our own writing: the other side of %s.c, by the same program. */\n#include <stdio.h>\n' % out.split('/')[-1] + decls + '\n'.join(P) + '\n' + fix('\n'.join(make + show)) + '\n' + '\n'.join(M)
    + '\nint main(void) {\n' + '\n'.join(f'  printf("\\n{k}a"); m_{k}(); printf("\\n{k}b"); b_{k}();' for k in range(N + V)) + '\n  puts(""); return 0;\n}\n')
