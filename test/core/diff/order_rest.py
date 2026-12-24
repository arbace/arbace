"""Random C integer expressions whose operands gcc evaluates in an order the text does not give (c-order-rest-1224): each row an
expression of variables and calls, every call writing every variable, so that the printed value and trace tell the order.
  order_rest.py SEED N MODE    a program of N rows on the standard output
MODE: words joined by +: op (always), con (constants), un (- and ~), comma, cast, bitint, mix (?:, calls' arguments, comparisons,
shifts), or real: the shapes the integer expressions with a call of our C corpora have; with op, every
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
        r = R.random()
        if 'un' in mode and r < .15:
            return f'{R.choice("-~")}({expr(d - 1)})'
        if 'comma' in mode and .15 <= r < .27:
            return f'({call()}, {expr(d - 1)})'
        if 'cast' in mode and .27 <= r < .4:
            return f'(({T[R.choice(KS)]}) {expr(d - 1)})'
        if 'mix' in mode and .4 <= r < .6:
            return R.choice([lambda: f'({leaf()} ? {expr(d - 1)} : {expr(d - 1)})', lambda: f'id{R.choice(KS)} ({expr(d - 1)})',
                             lambda: f'({expr(d - 1)} {R.choice(["<", "==", "<=", "!="])} {expr(d - 1)})',
                             lambda: f'({expr(d - 1)} << ({leaf()} & 3))'])()
        return f'({expr(d - 1)} {R.choice("++*&|^--")} {expr(d - 1)})'

    def shaped(s):
        return ''.join({'V': lambda: f'g{R.choice(KS)}', 'M': lambda: f'a{R.choice(KS)}[1]', 'C': call}[c]() if c in 'VMC' else c for c in s)
    shapes = [s.strip() for s in SHAPES.replace('\n', ' ').split(';')] if 'real' in mode else []
    out = ['#include <stdio.h>']
    out += [f'static {t} g{k}, a{k}[3]; static {t} *p{k} = &g{k};' for k, t in T.items()]
    out += ['static struct { unsigned f : 5, n : 12; int m : 20; unsigned long w : 40; signed char c; short s; } B;',
            'static char tr[99]; static int tn, tick;',
            'static void bump(char c) {', '  tr[tn++] = c; tr[tn] = 0; tick++; int v = 3 * tick + 2;']
    out += [f'  g{k} = a{k}[1] = {"v > 4" if k == "b" else "v"};' for k in T]
    out += ['  B.f = B.n = B.m = B.w = B.c = B.s = v;', '}',
            "static void reset(void) { tick = -1; tn = 0; bump('.'); tick = 0; tn = 0; tr[0] = 0; }"]
    out += [f"static {t} f{k}(void) {{ bump('{k[0]}'); return tick & 3; }} static {t} (*q{k})(void) = f{k}; "
            f"static {t} id{k}({t} x) {{ return x; }}" for k, t in T.items()]
    rows = []
    for j in range(n):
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
