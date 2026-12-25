"""Random C integer expressions whose operands gcc evaluates in an order the text does not give (c-order-rest-1224): each row an
expression of variables and calls, every call writing every variable, so that the printed value and trace tell the order.
  order_rest.py SEED N MODE    a program of N rows on the standard output
MODE: words joined by +: op (always), con (constants), mul (products by constants), un (- and ~), comma, cast, bitint, mix (?:, calls' arguments, comparisons,
shifts), flt, ptr and cx (floating, pointer and complex operations, one kind a program), pcast (with ptr: casts to other pointers and to integers), or real: the shapes the integer expressions with a call of our C corpora have; with op, every
second row. The judge is gcc 15.2's own output."""
import random, sys

SHAPES = """
  (C + V) ; (C + C) ; (V + C) ; (((C + V) + C) + V) ; (V ^ C) ; (V * C) ; (C ^ M) ; (C * V) ; (C - V) ; (C * C) ; (C +
  M) ; ((C + V) + 1) ; (V - C) ; ((C + C) + C) ; (C * M) ; (C - C) ; (M + C) ; ((((C + C) + C) + C) + C) ; ((((C + V)
  + C) + V) + M) ; (C ^ C) ; (M * C) ; (C - M) ; ((C * 2) + C) ; ((V * 16) + C) ; (C & V) ; (V + ((V & C))) ; (V & C)
  ; ((V + C) + 1) ; ((C - C)) ; (V + (V * C)) ; ((C + C) + 1) ; ((((V * C) + V)) * V) ; (((C + C) + C) + C) ; (((((C +
  C) + C) + C) + C) + C) ; ((C + C) - C) ; (((C - C)) + C) ; ((((((((C + C) + C) + C) + C) + C) + C) + C) + C) ;
  ((((((C + C) + C) + C) + C) + C) + C) ; ((V + V) + C) ; ((C + M) + 1) ; ((1 + C) + C) ; ((V + C) + C) ; (((V + (2 *
  C))) * V) ; (((((((V & ((V ^ V)))) ^ V)) + C) + 1518500249) + C) ; ((((C + C) + C) + C) - 8) ; ((((C * M)) * V) + (C
  * M)) ; (C & (V + V)) ; ((M + C) + 1) ; ((M + C) + M) ; (((C + 1)) & V) ; (V & ~(C)) ; (((C + V)) & V) ; (M & ((~(V)
  | C))) ; (((C + C) + C) + 10) ; ((C + C) + V) ; ((((C - V) - 1)) * M) ; ((C - V) - (2 * M)) ; ((C + 1) + V) ; ((V -
  1) + C) ; (M ^ C) ; ((M + C) - C) ; (M - (V * C)) ; (M + (V * C)) ; (V * ((C + C))) ; ((C - V) + 1) ; (((V + V) + V)
  + C) ; (((M) - C)) ; (V - ((V * C) * V)) ; ((C + M) + M) ; ((V + C) - 1) ; ((V + 4) + C) ; ((2 * M) + C) ; ((V + C))
  ; ((M - (M * C)) - (M * C)) ; ((C + 1) + C) ; ((C - V)) ; ((((C + C) - C) + C) - 2) ; (((M * V) - 1) - C) ; ((C + 1)
  - V) ; ((-(C)) ^ (-(V))) ; ((V - 1) - C) ; ((M * V) - C) ; (((V + C) + 1) + 1) ; (C - (M * 60000)) ; (V & ((C | C)))
  ; ((V + C) + V) ; (((V + C) + C) + C) ; (((C - M)) * 1) ; (C & ~(V)) ; ((1 + C) + V) ; ((((((V ^ V) ^ V)) + C) +
  1859775393) + C) ; ((V * 51) + C) ; ((C + C) - V) ; (V + (((V - V)) * C)) ; (C | V) ; (C ^ V) ; ((C + V) + 2) ; ((M
  * M) + C) ; ((V * V) + C) ; (C | C) ; (C & C) ; (((V * ((2 * (C)))) + V) + 1) ; ((V + 1) - C) ; ((V & C)) ; (M - (M
  * C)) ; ((((V + C) + C) + V) + V) ; ((C + 2) + (((C + 1) + C))) ; ((C + V) + (((1 + V) + V))) ; (((C + C) + C) + 1)
  ; ((C + C) - 257)
"""
TYPES = {'sc': 'signed char', 'uc': 'unsigned char', 'sh': 'short', 'us': 'unsigned short', 'i': 'int', 'u': 'unsigned', 'l': 'long',
         'ul': 'unsigned long', 'b': '_Bool'}
BITINTS = {'b1': '_BitInt(17)', 'b4': '_BitInt(40)', 'v4': 'unsigned _BitInt(40)', 'v1': 'unsigned _BitInt(17)'}


def main():
    seed, n, mode = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3].split('+')
    R = random.Random(seed)
    T = dict(TYPES, **(BITINTS if 'bitint' in mode else {}))
    KS = [k for k in T if k != 'b'] + (list(BITINTS) * 2 if 'bitint' in mode else [])

    def var():
        k, r = R.choice(KS), R.random()
        return (f'g{k}' if r < .6 else f'*p{k}' if r < .7 else f'a{k}[1]' if r < .78 else 'B.' + R.choice('fnmwcs') if r < .95 else 'gb')

    def call():
        return f'{R.choice("fffq")}{R.choice(KS + ["b"])} ()'

    def leaf():
        return R.choice('12357') if 'con' in mode and R.random() < .2 else var() if R.random() < .5 else call()

    def expr(d):
        if d == 0:
            return leaf()
        if 'mul' in mode and R.random() < .3:
            return f'({expr(d - 1)} * {R.choice(["2", "4", "4", "8", "12", "16", "-4", "-12", "6", "4u", "8l"])})'
        r = R.random()
        if 'un' in mode and r < .15:
            return f'{R.choice("-~")}({expr(d - 1)})'
        if 'comma' in mode and .15 <= r < .27:
            return f'({call() if R.random() < .6 else f"say ({expr(d - 1)})"}, {expr(d - 1)})'
        if 'cast' in mode and .27 <= r < .4:
            return f'(({T[R.choice(KS)]}) {expr(d - 1)})'
        if 'mix' in mode and .4 <= r < .6:
            return R.choice([lambda: f'({leaf()} ? {expr(d - 1)} : {expr(d - 1)})', lambda: f'id{R.choice(KS)} ({expr(d - 1)})',
                             lambda: f'({expr(d - 1)} {R.choice(["<", "==", "<=", "!="])} {expr(d - 1)})',
                             lambda: f'({expr(d - 1)} << ({leaf()} & 3))'])()
        return f'({expr(d - 1)} {R.choice("++*&|^--")} {expr(d - 1)})'

    small = lambda: R.choice(['1', '2', '3', 'gi', 'gl', 'gu', 'gsh', 'fi ()', 'fl ()', 'fu ()', 'fi ()', 'fsh ()'])
    signed = lambda: small().replace('u', 'l')
    comma = lambda x: f'({call() if R.random() < .6 else f"say ({small()} + {small()})"}, {x})'

    def flt(d):
        r = R.random()
        if d == 0:
            return R.choice(['1.0', '2.0', '-1.0', '0.0', '0.5']) if r < .15 else small() if r < .22 else R.choice(['gd', 'gd', 'gd', 'gf', 'gL', 'fd ()', 'fd ()', 'fd ()', 'ff ()', 'fL ()'])
        if r < .15:
            return f'-({flt(d - 1)})'
        if r < .25:
            return comma(flt(d - 1))
        if r < .32:
            return f'(({R.choice(["float", "double", "int", "long double"])}) {flt(d - 1)})'
        if r < .40:
            return f'({small()} ? {flt(d - 1)} : {flt(d - 1)})'
        if r < .48:
            return f'({flt(d - 1)} {R.choice(["<", "==", ">", "!="])} {flt(d - 1)})'
        return f'({flt(d - 1)} {R.choice("++--**/")} {flt(d - 1)})'

    def ptr(d):
        r = R.random()
        if d == 0:
            return R.choice(['gP', 'gP', 'hP', 'fP ()', 'fP ()', 'fQ ()', 'mem', '(&gP[gi])'])
        if r < .15:
            return comma(ptr(d - 1))
        if r < .22:
            return f'({small()} ? {ptr(d - 1)} : {ptr(d - 1)})'
        if r < .3:
            return f'(&{ptr(d - 1)}[{small()}])' if r < .27 else f'({small()} + {ptr(d - 1)})'
        if pcast and r < .5:
            return R.choice([lambda: f'((int *) ((char *) {ptr(d - 1)} {R.choice("+-")} 4 * {small()}))', lambda: f'((int *) (const int *) {ptr(d - 1)})'])()
        i = lambda: R.choice([small, small, lambda: comma(small()), lambda: f'({signed()} {R.choice("+-*")} {signed()})', lambda: f'(int) ({ptr(d - 1)} - {ptr(d - 1)})'])()
        return f'({ptr(d - 1)} {R.choice("+++-")} {i()})'

    pcast = 'pcast' in mode

    def ptrs(d):
        r = R.random()
        if pcast and R.random() < .15:
            c, k = R.choice(['', '(char *) ', '(const int *) ']), lambda: R.choice(['2', '3', '(fi (), 2)', 'gi', small()])
            xy = [f'{c}(gP + {small()})', f'{c}(gP + {k()})']
            R.shuffle(xy)
            return f'{xy[0]} {R.choice(["==", "<", "!=", ">="])} {xy[1]}'
        if pcast and R.random() < .6:
            c = R.choice(['char *', 'const int *', 'void *', 'unsigned *', 'short *', 'long', 'long', 'unsigned long', 'int'])
            c2 = 'int *' if c == 'const int *' and R.random() < .5 else c
            y = 'mem' if R.random() < .3 else ptr(d - 1)
            e = f'({c}) {ptr(d)} {R.choice(["-", "-", "-", "-", "==", "<"])} ({c2}) {y}'
            return f'({e}) + {small()}' if R.random() < .3 else e
        x = ptr(d)
        return f'{x} - mem' if r < .5 else f'({x} - {ptr(d - 1)}) + {small()}' if r < .7 else f'{x} {R.choice(["==", "<", "!=", ">="])} {ptr(d - 1)}'

    def cx(d):
        r = R.random()
        if d == 0:
            return R.choice(['gz', 'gz', 'fz ()', 'fz ()', 'gzf', 'fzf ()'] if fcx else ['gzi', 'fzi ()', 'fzi ()'])
        if r < .15:
            return f'-({cx(d - 1)})'
        if r < .28:
            return comma(cx(d - 1))
        if r < .34:
            return f'({small()} ? {cx(d - 1)} : {cx(d - 1)})'
        if r < .6:
            q = R.choice(['gd', 'fd ()', 'fd ()', 'gf', 'ff ()', '2.0', '-fd ()', '-gd'] if fcx else ['gi', 'fi ()', '2', '1', '-fi ()'])
            a, b = R.choice([(cx(d - 1), q), (q, cx(d - 1))])
            return f'({a} {R.choice("++-*")} {b})'
        return f'({cx(d - 1)} {R.choice("+++--*")} {cx(d - 1)})'

    def shaped(s):
        return ''.join({'V': lambda: f'g{R.choice(KS)}', 'M': lambda: f'a{R.choice(KS)}[1]', 'C': call}[c]() if c in 'VMC' else c for c in s)
    shapes = [s.strip() for s in SHAPES.replace('\n', ' ').split(';')] if 'real' in mode else []
    out = ['#include <stdio.h>']
    out += [f'static {t} g{k}, a{k}[3]; static {t} *p{k} = &g{k};' for k, t in T.items()]
    out += ['static struct { unsigned f : 5, n : 12; int m : 20; unsigned long w : 40; signed char c; short s; } B;',
            'static char tr[99]; static int tn, tick;',
            'static void bump(char c) {', '  tr[tn++] = c; tr[tn] = 0; tick++; int v = 3 * tick + 2;']
    out += [f'  g{k} = a{k}[1] = {"v > 4" if k == "b" else "v"};' for k in T]
    other = [m for m in ('flt', 'ptr', 'cx') if m in mode]
    G = {'flt': ' gd = v; gf = v + 1; gL = v + 2;', 'ptr': ' gP = mem + v; hP = mem + v + 1;', 'cx': ' gz = v + 2.0i; gzf = v + 1.0fi; gzi = v + 1i; gd = v; gf = v + 1;'}
    C = {'flt': ['d', 'f', 'L'], 'ptr': ['P'], 'cx': ['z', 'zf', 'zi', 'd', 'f']}
    X = {'d': 'double', 'f': 'float', 'L': 'long double', 'P': 'int *', 'z': '_Complex double', 'zf': '_Complex float', 'zi': '_Complex int'}
    if other:
        out[1:1] = ['static int mem[999], *hP, *fQ(void);'] + [f'static {X[k]} g{k}; static {X[k]} f{k}(void);' for k in dict.fromkeys(k for m in other for k in C[m])]
        out += [G[m] for m in other]
    out += ['  B.f = B.n = B.m = B.w = B.c = B.s = v;', '}', 'static int say(long long x) { tr[tn++] = (char)(65 + (x & 15)); tr[tn] = 0; return 1; }',
            "static void reset(void) { tick = -1; tn = 0; bump('.'); tick = 0; tn = 0; tr[0] = 0; }"]
    out += [f"static {t} f{k}(void) {{ bump('{k[0]}'); return tick & 3; }} static {t} (*q{k})(void) = f{k}; "
            f"static {t} id{k}({t} x) {{ return x; }}" for k, t in T.items()]
    if other:
        out += [f"static {X[k]} f{k}(void) {{ bump('{k[0]}'); return {'mem + ' if k == 'P' else ''}(tick & 3); }}" for k in dict.fromkeys(k for m in other for k in C[m])]
        out += ["static int *fQ(void) { bump('Q'); return mem + 7; }"] if 'ptr' in other else []
    rows = []
    for j in range(n):
        fcx = R.random() < .8
        o = other and (R.choice(other) if len(other) > 1 else other[0])
        while other:
            d = R.choice([1, 2, 2, 3])
            e = {'flt': flt, 'ptr': ptrs, 'cx': cx}[o](d)
            if ' ()' in e:
                break
        if other:
            r = R.random()
            if o == 'cx':
                t = '_Complex double' if fcx else '_Complex int'
                rows.append(f'  {{ reset(); {t} v = {e}; printf("{j} %.9g %.9g %s\\n", (double)__real__ v, (double)__imag__ v, tr); }}' if r < .7 else
                            f'  {{ reset(); double v = __real__ ({e}) {R.choice("+-*")} {R.choice(["gd", "fd ()", "gi", "fi ()"])}; printf("{j} %.9g %s\\n", v, tr); }}')
            else:
                t = 'long' if o == 'ptr' else R.choice(['double', 'double', 'float', 'long double', 'int'])
                rows.append(f'  {{ reset(); {t} v = {e}; printf("{j} %.9g %s\\n", (double)v, tr); }}')
            continue
        while True:
            e = shaped(shapes[j // (1 + ('op' in mode)) % len(shapes)]) if shapes and (j % 2 or 'op' not in mode) else expr(R.choice([1, 2, 2, 3]))
            if ' ()' in e:
                break
        r = R.random()
        if r < .55:
            rows.append(f'  {{ reset(); {T[R.choice(KS)]} v = {e}; printf("{j} %lld %s\\n", (long long)v, tr); }}')
        elif r < .8:
            v = var()
            rows.append(f'  {{ reset(); {v} {R.choice("+-*&|^")}= {e}; printf("{j} %lld %s\\n", (long long){v}, tr); }}')
        else:
            v = var()
            rows.append(f'  {{ reset(); long long v = ({v} = {e}); printf("{j} %lld %lld %s\\n", v, (long long){v}, tr); }}')
    for i in range(0, n, 20):
        out += [f'static void r{i}(void) {{'] + rows[i:i + 20] + ['}']
    out += ['int main(void) {'] + [f'  r{i}();' for i in range(0, n, 20)] + ['  return 0;', '}']
    print('\n'.join(out))


main()
