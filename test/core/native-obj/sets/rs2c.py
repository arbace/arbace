# rs2c.py: a Rust text of c2r's (arbace.kernel.c2r's object units, `bin/core-kernel c2r-objects`) as C, so that a host without rustc can run it: python3 -I rs2c.py UNIT.rs OUT.c
# Arbace's own; the standard library alone; the oracle tier's (sets.py --road rust). It reads the words c2r writes, no more: a function that holds another is left out and named on the standard output,
# `left NAME: WHY`. It knows nothing of the C the text came from and folds nothing: each operation is a statement of its own, in Rust's order (operands left to right, an assignment's value before its place),
# each name an object of its own (Rust's shadowing), each index asked, each conversion Rust's. gcc compiles what it writes with -fwrapv -fno-strict-aliasing.
import re, sys

sys.setrecursionlimit(100000)
TOK = re.compile(r'''\s+|//[^\n]*|(?P<str>b?"(?:\\.|[^"\\])*")|(?P<chr>b?'(?:\\.[^']*|[^'\\])')|(?P<life>'[A-Za-z_]\w*)|(?P<num>0x[0-9a-fA-F_]+(?:[iu](?:8|16|32|64|128|size))?|0b[01_]+(?:[iu]\w+)?|\d[\d_]*(?:\.\d[\d_]*)?(?:[eE][+-]?\d+)?(?:_?(?:[iu](?:8|16|32|64|128|size)|f32|f64))?)|(?P<id>(?:r\#)?[A-Za-z_]\w*)|(?P<op><<=|>>=|\.\.=|::|->|=>|==|!=|<=|>=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|<<|>>|\.\.|[-+*/%&|^!=<>.,;:(){}\[\]\#?@$])''')
INTS = {f'{s}{b}': (b, s == 'i') for s in 'iu' for b in (8, 16, 32, 64, 128)}; INTS['isize'] = (64, True); INTS['usize'] = (64, False)


class Left(Exception): pass


def lex(s):
    out, i = [], 0
    while i < len(s):
        m = TOK.match(s, i)
        if not m: raise Left('a character ' + repr(s[i:i + 20]))
        if m.lastgroup: out.append((m.lastgroup, m[0]))
        i = m.end()
    return out


class P:
    """The reader. Expressions are lists [KIND, ...]; types are tuples, a name's its string."""
    def __init__(p, toks): p.t, p.i = toks, 0
    def at(p, *vs): return p.i < len(p.t) and p.t[p.i][0] != 'str' and p.t[p.i][1] in vs
    def ahead(p, n=1): return p.t[p.i + n][1] if p.i + n < len(p.t) else ''
    def take(p, v=None):
        if p.i >= len(p.t): raise Left('the end')
        k, x = p.t[p.i]
        if v is not None and x != v: raise Left(f'{v} wanted, not {" ".join(t[1] for t in p.t[max(0, p.i - 6):p.i + 4])}')
        p.i += 1; return x
    def got(p, v):
        if p.at(v): p.i += 1; return True
        return False
    def split(p, two, one):   # `>>` closes two
        if p.at(two): p.t[p.i] = ('op', two[1:]); return
        p.take(one)
    def ident(p): x = p.take(); return x[2:] if x.startswith('r#') else x

    def skip(p):
        """A bracketed group, or one token."""
        if p.at('(', '[', '{'):
            d = 0
            while True:
                x = p.t[p.i]
                if x[0] == 'op': d += (x[1] in '([{') - (x[1] in ')]}')
                p.i += 1
                if d == 0: return
        p.i += 1

    def path(p):
        """a::b::<T>, the generic arguments apart: (NAMES, ARGS)."""
        names, args = [p.ident()], []
        while p.at('::'):
            p.take()
            if p.at('<'): args = p.generics()
            else: names.append(p.ident())
        return names, args

    def generics(p):
        p.take('<'); args = []
        while not p.at('>', '>>'):
            if p.t[p.i][0] == 'life': p.take()
            else: args.append(p.type())
            p.got(',')
        p.split('>>', '>'); return args

    def type(p):
        if p.got('*'): m = p.take(); return ('ptr', p.type())
        if p.got('&'):
            if p.i < len(p.t) and p.t[p.i][0] == 'life': p.take()
            p.got('mut'); return ('ptr', p.type())
        if p.got('!'): return '!'
        if p.got('_'): return '_'
        if p.got('['):
            t = p.type()
            if p.got(']'): raise Left('a slice')
            p.take(';'); n = p.expr(); p.take(']'); return ('arr', t, number(n))
        if p.got('('):
            ts = []
            while not p.at(')'): ts.append(p.type()); p.got(',')
            p.take(); return ('tup', *ts) if len(ts) != 1 else ts[0]
        if p.at('unsafe', 'extern', 'fn', 'for'):
            while not p.at('fn'): p.skip()
            p.take(); p.take('('); ps = []; va = False
            while not p.at(')'):
                if p.at('..'): p.take(); p.take('.'); va = True; continue
                if p.ahead() == ':': p.take(); p.take()
                ps.append(p.type()); p.got(',')
            p.take(); return ('fn', tuple(ps), p.type() if p.got('->') else ('tup',), va)
        if p.t[p.i][0] == 'num': return ('n', p.take())
        if p.at('-'): raise Left('a type')
        names, args = p.path()
        if p.at('<'): args = p.generics()
        n = names[-1]
        if n == 'Option' and args: return args[0] if args[0][0] == 'fn' else ('opt', args[0])
        if n in ('Const', 'Volatile') and args: return args[0]   # (c2r_rt's transparent wrappers)
        if n in ('MaybeUninit', 'ManuallyDrop') and args: return args[0]
        if n in ('c_void',): return 'u8'
        if args: raise Left('a type ' + '::'.join(names) + '<..>')
        return tname(names)

    # --- expressions, by precedence
    BIN = [('||',), ('&&',), ('==', '!=', '<', '>', '<=', '>='), ('|',), ('^',), ('&',), ('<<', '>>'), ('+', '-'), ('*', '/', '%')]
    def expr(p, st=True):
        l = p.range(st)
        if p.at('=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='):
            o = p.take(); return ['set', o[:-1], l, p.expr(st)]
        return l
    def range(p, st):
        l = p.bin(0, st)
        if p.at('..', '..='): o = p.take(); return ['range', l, None if p.at(']', ')', '{', ';') else p.bin(0, st), o == '..=']
        return l
    def bin(p, n, st):
        if n == len(p.BIN): return p.cast(st)
        l = p.bin(n + 1, st)
        while p.i < len(p.t) and p.t[p.i][0] == 'op' and p.t[p.i][1] in p.BIN[n]:
            o = p.take(); l = ['bin', o, l, p.bin(n + 1, st)]
        return l
    def cast(p, st):
        l = p.unary(st)
        while p.got('as'): l = ['as', l, p.type()]
        return l
    def unary(p, st):
        if p.at('-', '!', '*'): o = p.take(); return [{'-': 'neg', '!': 'not', '*': 'deref'}[o], p.unary(st)]
        if p.at('&&'): p.t[p.i] = ('op', '&'); return ['ref', p.unary(st)]
        if p.got('&'):
            if p.at('raw') and p.ahead() in ('mut', 'const'): p.take(); p.take()
            else: p.got('mut')
            return ['ref', p.unary(st)]
        return p.post(p.prim(st), st)
    def post(p, e, st):
        while True:
            if p.got('('): e = ['call', e, p.args(')')]
            elif p.got('['): x = p.expr(); p.take(']'); e = ['index', e, x]
            elif p.got('?'): raise Left('?')
            elif p.got('.'):
                k, x = p.t[p.i]
                if k == 'num': p.take(); [e := ['field', e, q] for q in x.split('.')]
                else:
                    x = p.ident(); g = []
                    if p.at('::'): p.take(); g = p.generics()
                    e = ['meth', e, x, p.args(')'), g] if p.got('(') else ['field', e, x]
            else: return e
    def args(p, end):
        out = []
        while not p.at(end): out.append(p.expr()); p.got(',')
        p.take(end); return out

    def prim(p, st):
        if p.i >= len(p.t): raise Left('the end')
        k, x = p.t[p.i]
        if k == 'num': p.take(); return ['num', x]
        if k == 'str': p.take(); return ['str', x]
        if k == 'chr': p.take(); return ['num', str(ord(strbytes(x)[:1])) + 'u8']
        if k == 'life':
            l = p.take(); p.take(':')
            if p.at('loop', 'while'): return p.loop(l)
            return ['block', p.block(), l]
        if x == '(':
            p.take(); es = []; comma = False
            while not p.at(')'): es.append(p.expr()); comma = p.got(',')
            p.take(); return ['paren', es[0]] if len(es) == 1 and not comma else ['tuple', es]
        if x == '[':
            p.take()
            if p.got(']'): return ['array', []]
            e = p.expr()
            if p.got(';'): n = p.expr(); p.take(']'); return ['repeat', e, n]
            es = [e]
            while p.got(','):
                if p.at(']'): break
                es.append(p.expr())
            p.take(']'); return ['array', es]
        if x == '{': return ['block', p.block(), None]
        if x == 'unsafe': p.take(); return ['block', p.block(), None]
        if x == 'const' and p.ahead() == '{': p.take(); return ['block', p.block(), None]
        if x == 'if': return p.cond()
        if x in ('loop', 'while'): return p.loop(None)
        if x == 'for': raise Left('for')
        if x == 'match':
            p.take(); e = p.expr(False); p.take('{'); arms = []
            while not p.at('}'):
                p.got('|'); pats = [p.pat()]
                while p.got('|'): pats.append(p.pat())
                if p.got('if'): raise Left('a guard')
                p.take('=>'); b = p.expr(); p.got(','); arms.append((pats, b))
            p.take(); return ['match', e, arms]
        if x in ('break', 'continue'):
            p.take(); l = p.take() if p.i < len(p.t) and p.t[p.i][0] == 'life' else None
            v = None if p.at(';', '}', ',', ')') or x == 'continue' else p.expr(st); return [x, l, v]
        if x == 'return': p.take(); return ['return', None if p.at(';', '}', ',', ')') else p.expr(st)]
        if x in ('|', '||', 'move'):
            p.got('move'); ps = []
            if not p.got('||'):
                p.take('|')
                while not p.at('|'):
                    n = p.ident()
                    if n == 'mut': n = p.ident()
                    p.take(':'); ps.append((n, p.type())); p.got(',')
                p.take('|')
            r = p.type() if p.got('->') else None; return ['closure', ps, r, p.expr()]
        if x == '<': raise Left('a qualified path')
        if k != 'id': raise Left('an expression: ' + ' '.join(t[1] for t in p.t[max(0, p.i - 5):p.i + 5]))
        names, args = p.path()
        if p.at('!') and p.ahead() in '([{':
            p.take(); i = p.i; p.skip(); return ['macro', names[-1], p.t[i + 1:p.i - 1]]
        if p.at('{') and st and struct_name(names[-1]):
            p.take(); fs = []; base = None
            while not p.at('}'):
                if p.got('..'): base = p.expr(); continue
                f = p.ident(); fs.append((f, p.expr() if p.got(':') else ['path', [f], []])); p.got(',')
            p.take(); return ['struct', tname(names), fs, base]
        return ['path', names, args]
    def pat(p):
        if p.got('_'): return ('any',)
        if p.at('-') or p.t[p.i][0] == 'num':
            a = p.unary(False)
            if p.got('..='): return ('range', a, p.unary(False))
            if p.got('..'): return ('from', a)
            return ('is', a)
        if p.got('..='): return ('upto', p.unary(False))
        names, _ = p.path()
        if p.got('('): q = p.pat(); p.take(')'); return (names[-1], q)
        if names[-1] in ('true', 'false') or len(names) > 1 or names[-1].isupper(): return ('is', ['path', names, []])
        return ('None',) if names[-1] == 'None' else ('bind', p.ident() if names[-1] == 'mut' else names[-1])
    def cond(p):
        p.take('if')
        if p.at('let'):
            p.take(); q = p.pat(); p.take('='); c = p.expr(False); a = p.block()
            return ['match', c, [([q], ['block', a, None]), ([('any',)], p.els() or ['tuple', []])]]
        c = p.expr(False); a = p.block(); return ['if', c, a, p.els()]
    def els(p):
        if not p.got('else'): return None
        return p.cond() if p.at('if') else ['block', p.block(), None]
    def loop(p, l):
        if p.take() == 'loop': return ['loop', l, None, p.block()]
        if p.at('let'): raise Left('while let')
        c = p.expr(False); return ['loop', l, c, p.block()]

    def block(p):
        """([STATEMENT ..], TAIL or None)"""
        p.take('{'); ss = []; tail = None
        while not p.at('}'):
            tail = None
            if p.got(';'): continue
            while p.at('#'): p.take(); p.got('!'); p.skip()
            if p.got('let'):
                q = p.pat() if not p.at('(') else ('tup', p.lets())
                t = p.type() if p.got(':') else None; e = p.expr() if p.got('=') else None; p.take(';'); ss.append(['let', q, t, e]); continue
            if p.at('static', 'const', 'fn', 'struct', 'use', 'extern') and p.ahead() != '{': raise Left('an item in a block')
            i = p.i; braced = p.at('{', 'if', 'match', 'loop', 'while', 'unsafe') or p.t[p.i][0] == 'life'
            if braced:   # (a statement that ends in a brace ends there, but for `.f`)
                e = p.prim(True) if not p.at('if') else p.cond()
                if p.at('.', '?') : p.i = i; e = p.expr()
                elif not p.at('}', ';') and p.t[p.i][0] == 'op' and p.at('as'): p.i = i; e = p.expr()
                elif p.at('}') or p.at(';'): pass
                else: ss.append(e); continue
                if not p.at('}', ';'): p.i = i; e = p.expr()
            else: e = p.expr()
            if p.got(';'): ss.append(e)
            elif p.at('}'): tail = e
            else: raise Left('a statement: ' + ' '.join(t[1] for t in p.t[max(0, p.i - 8):p.i + 6]))
        p.take('}'); return ss, tail
    def lets(p):
        p.take('('); q = []
        while not p.at(')'): q.append(p.pat()); p.got(',')
        p.take(); return q


STRUCTS, UNIONS, ALIASES = {}, set(), {}
def tname(names):
    n = names[-1]
    if n in INTS or n in ('f32', 'f64', 'bool'): return n
    return ALIASES.get(n, n)
def struct_name(n): return n in STRUCTS
def number(e):
    if e[0] == 'num': return int(re.sub(r'_|[iu](8|16|32|64|128|size)$', '', e[1]), 0)
    if e[0] == 'paren': return number(e[1])
    if e[0] == 'bin' and e[1] in '+-*': a, b = number(e[2]), number(e[3]); return a + b if e[1] == '+' else a - b if e[1] == '-' else a * b
    raise Left('an array of a length that is no number')
def strbytes(x):
    x = x[1:] if x[0] == 'b' else x; x = x[1:-1]
    x = re.sub(r'\\\n\s*', '', x)
    return re.sub(rb'\\(x[0-9a-fA-F]{2}|.)', lambda m: bytes([int(m[1][1:], 16)]) if m[1][:1] == b'x' else {b'n': b'\n', b't': b'\t', b'r': b'\r', b'0': b'\0', b'\\': b'\\', b"'": b"'", b'"': b'"'}[m[1]], x.encode())


UNIT = ('tup',)
class C:
    """The C types, each declared once by a name of its own; an array is a structure, so that it is copied."""
    def __init__(c): c.names, c.out, c.fields, c.later = {}, [], {}, []   # (later: structures only pointed at yet)
    def t(c, t):
        if t in c.names: return c.names[t]
        if isinstance(t, str):
            if t in INTS: b, s = INTS[t]; n = 'T_' + t; c.out.append(f'typedef {"signed" if s else "unsigned"} {({8: "char", 16: "short", 32: "int", 64: "long", 128: "__int128"})[b]} {n};')
            elif t in ('f32', 'f64'): n = 'T_' + t; c.out.append(f'typedef {"float" if t == "f32" else "double"} {n};')
            elif t == 'bool': n = 'T_bool'; c.out.append('typedef _Bool T_bool;')
            elif t in STRUCTS:
                n = c.names[t] = 'S_' + t; kw = 'union' if t in UNIONS else 'struct'; c.out.append(f'typedef {kw} {n} {n};'); fs, al, packed = STRUCTS[t]
                body = ' '.join(f'{c.t(ft)} f_{f};' for f, ft in fs)
                c.out.append(f'{kw} {f"__attribute__((aligned({al})))" if al else ""} {"__attribute__((packed))" if packed else ""} {n} {{ {body} }};')
                return n
            else: raise Left('a type ' + t)
        elif t[0] == 'ptr':
            if isinstance(t[1], str) and t[1] in STRUCTS and t[1] not in c.names:   # (a structure that points at itself)
                n = f'P{len(c.names)}_'; kw = 'union' if t[1] in UNIONS else 'struct'; c.names[t] = n; c.out.append(f'typedef {kw} S_{t[1]} *{n};'); c.later.append(t[1]); return n
            i = c.t(t[1]) if t[1] != UNIT and t[1] != '!' else 'void'; n = f'P{len(c.names)}_'; c.out.append(f'typedef {i} *{n};')
        elif t[0] == 'arr': i = c.t(t[1]); n = f'A{len(c.names)}_'; c.out.append(f'typedef struct {{ {i} a[{t[2]}]; }} {n};')
        elif t[0] == 'tup':
            if t == UNIT: return 'void'
            fs = ' '.join(f'{c.t(x)} f_{i};' for i, x in enumerate(t[1:])); n = f'U{len(c.names)}_'; c.out.append(f'typedef struct {{ {fs} }} {n};')
        elif t[0] == 'opt': i = c.t(t[1]); n = f'O{len(c.names)}_'; c.out.append(f'typedef struct {{ T_bool some; {i} v; }} {n};') if 'bool' in c.names or c.t('bool') else None
        elif t[0] == 'res': i = c.t(t[1]); c.t('bool'); n = f'R{len(c.names)}_'; c.out.append(f'typedef struct {{ T_bool ok; {i} v; }} {n};')
        elif t[0] == 'fn':
            r = 'void' if t[2] in (UNIT, '!') else c.t(t[2]); ps = ', '.join(c.t(x) for x in t[1]); n = f'F{len(c.names)}_'; c.out.append(f'typedef {r} (*{n})({ps + (", ..." if t[3] else "") if ps else "void"});')
        else: raise Left(f'a type {t}')
        c.names[t] = n; return n


class F:
    """One function's statements."""
    n = 0
    def __init__(f, c, g): f.c, f.g, f.out, f.loops, f.ret, f.tys = c, g, [], [], None, {}
    def new(f, base='t'): F.n += 1; return f'{base}_{F.n}'
    def put(f, s): f.out.append(s)
    def tmp(f, t, x):
        if t == UNIT or t == '!': f.put(x + ';'); return ''
        n = f.new(); f.put(f'{f.c.t(t)} {n} = {x};'); return n

    # --- types without a statement written: None where only the place it stands in says it
    def ty(f, e, env):
        k = e[0]
        if k == 'num':
            m = re.search(r'([iu](?:8|16|32|64|128|size)|f32|f64)$', e[1]) if not e[1].startswith('0x') else re.search(r'([iu](?:8|16|32|64|128|size))$', e[1])
            return m[1] if m else 'f64?' if re.search(r'[.eE]', e[1]) and not e[1].startswith('0x') else None
        if k == 'paren': return f.ty(e[1], env)
        if k == 'str': return ('ptr', ('arr', 'u8', len(strbytes(e[1]))))
        if k == 'path':
            n = e[1][-1]
            if len(e[1]) == 1 and n in env: return env[n][1]
            if n in ('true', 'false'): return 'bool'
            if n == 'None': return None
            if len(e[1]) == 2 and e[1][0] in INTS and n in ('MIN', 'MAX', 'BITS'): return e[1][0] if n != 'BITS' else 'u32'
            v = f.g.vals.get(f.g.key(e[1]));
            if v is None: raise Left('a name ' + '::'.join(e[1]))
            return v[1]
        if k in ('neg',): return f.ty(e[1], env)
        if k == 'not': return f.ty(e[1], env)
        if k == 'deref':
            t = f.ty(e[1], env)
            if t is None or t[0] != 'ptr': raise Left(f'a pointee of {t}')
            return t[1]
        if k == 'ref': return ('ptr', f.ty(e[1], env) or 'i32')
        if k == 'as': return e[2]
        if k == 'field':
            t = f.ty(e[1], env)
            if isinstance(t, tuple) and t[0] == 'ptr': t = t[1]
            if isinstance(t, tuple) and t[0] == 'tup' and e[2].isdigit(): return t[1 + int(e[2])]
            if t in STRUCTS:
                for n, x in STRUCTS[t][0]:
                    if n == e[2]: return x
            if e[2] == '0': return t   # (c2r_rt's transparent wrapper)
            raise Left(f'a member {e[2]} of {t}')
        if k == 'index':
            t = f.ty(e[1], env)
            if isinstance(t, tuple) and t[0] == 'ptr': t = t[1]
            if not (isinstance(t, tuple) and t[0] == 'arr'): raise Left(f'an element of {t}')
            return t[1]
        if k == 'bin': return 'bool' if e[1] in ('==', '!=', '<', '>', '<=', '>=', '&&', '||') else f.ty(e[2], env) if e[1] in ('<<', '>>') else f.ty(e[2], env) or f.ty(e[3], env)
        if k == 'set': return UNIT
        if k in ('break', 'continue', 'return'): return '!'
        if k == 'struct': return e[1]
        if k == 'tuple':
            ts = [f.ty(x, env) or 'i32' for x in e[1]]; return ('tup', *ts)
        if k == 'array': return ('arr', next((t for t in (f.ty(x, env) for x in e[1]) if t), 'i32'), len(e[1]))
        if k == 'repeat': return ('arr', f.ty(e[1], env) or 'i32', number(e[2]))
        if k == 'if': return f.join([f.blockty(e[2], env), f.ty(e[3], env) if e[3] else UNIT])
        if k == 'block':
            t = f.blockty(e[1], env)
            return t if not e[2] else f.join([t] + [f.ty(v, env) if v else UNIT for v in f.breaks(e[1], e[2])]) if t == '!' else t
        if k == 'loop': return UNIT if e[2] else f.join([f.ty(v, env) if v else UNIT for v in f.breaks(e[3], e[1], True)] or ['!'])
        if k == 'match':
            t0 = f.ty(e[1], env); return f.join([f.ty(b, f.bound(ps, t0, env)) for ps, b in e[2]])
        if k == 'call': return f.callty(e, env)
        if k == 'meth': return f.methty(e, env)
        if k == 'macro': return '!' if e[1] in ('panic', 'unreachable') else 'usize' if e[1] == 'offset_of' else UNIT
        if k == 'closure': return ('fn', tuple(t for _, t in e[1]), e[2] or UNIT, False)
        raise Left('an expression ' + k)
    def join(f, ts):
        ts = [t for t in ts if t != '!']
        return next((t for t in ts if t is not None), None) if ts else '!'
    def bound(f, ps, t, env):
        for q in ps:
            if q[0] in ('Some', 'Ok', 'Err') and q[1][0] == 'bind': env = {**env, q[1][1]: ('?', t if t[0] == 'fn' else t[1])}
            if q[0] == 'bind': env = {**env, q[1]: ('?', t)}
        return env
    def breaks(f, b, label, loop=False):
        out = []
        def go(x, inner):
            if isinstance(x, (list, tuple)):
                if len(x) == 3 and x[0] == 'break' and (x[1] == label if x[1] else loop and not inner): out.append(x[2])
                if x and x[0] == 'closure': return
                for y in x: go(y, inner or (bool(x) and x[0] == 'loop'))
        go(b, False); return out
    def blockty(f, b, env):
        key = id(b)
        if key in f.tys: return f.tys[key]
        ss, tail = b; e2 = env; never = False
        for s in ss:
            if s[0] == 'let': e2 = f.letty(s, e2)
            elif s[0] in ('return', 'break', 'continue') or (s[0] in ('if', 'block', 'match', 'loop', 'macro', 'call') and f.ty(s, e2) == '!'): never = True
        t = f.ty(tail, e2) if tail else '!' if never else UNIT
        if never: t = '!' if t in (UNIT, None) else t
        f.tys[key] = t; return t
    def letty(f, s, env):
        q, t, e = s[1:]
        if q[0] == 'tup':
            t = t or f.ty(e, env)
            for x, y in zip(q[1], t[1:]): env = {**env, x[1]: ('?', y)} if x[0] == 'bind' else env
            return env
        if q[0] != 'bind': return env
        return {**env, q[1]: ('?', f.lettype(q, t, e, env))}
    def lettype(f, q, t, e, env):
        t = t or (f.ty(e, env) if e else None) or 'i32'; return 'f64' if t == 'f64?' else t

    # --- values: a C expression that no later statement changes, and its type
    def val(f, e, env, want=None):
        k = e[0]
        if k == 'num':
            t = f.ty(e, env); t = want if t in (None, 'f64?') and want and not isinstance(want, tuple) and want != '!' else 'f64' if t == 'f64?' else t or 'i32'; x = re.sub(r'_', '', e[1])
            if t in ('f32', 'f64'): return f'(({f.c.t(t)}){re.sub(r"(f32|f64)$", "", x)})', t
            v = int(re.sub(r'(?<!^0x)([iu](8|16|32|64|128|size))$', '', x), 0); b, s = INTS.get(t, (32, True))
            if t not in INTS: raise Left(f'a number as {t}')
            v &= 2**b - 1
            return (f'(({f.c.t(t)}){v}ul)' if v < 2**64 else f'(({f.c.t(t)})(((unsigned __int128){v >> 64}ul << 64) | {v & 2**64 - 1}ul))'), t
        if k == 'paren': return f.val(e[1], env, want)
        if k == 'path':
            n = e[1][-1]
            if len(e[1]) == 1 and n in env: return f.tmp(env[n][1], env[n][0]) if env[n][1][0] != 'fn' or env[n][2:] == () else env[n][0], env[n][1]
            if n in ('true', 'false'): f.c.t('bool'); return '1' if n == 'true' else '0', 'bool'
            if n == 'None':
                if want and want[0] == 'fn': return f'(({f.c.t(want)})0)', want
                raise Left('None')
            t = f.ty(e, env)
            if len(e[1]) == 2 and e[1][0] in INTS:
                b, s = INTS[e[1][0]]; v = b if n == 'BITS' else (2**(b - 1) if s else 0) if n == 'MIN' else 2**(b - s) - 1; return f.val(['num', str(v) + t], env)
            v = f.g.vals[f.g.key(e[1])]
            if v[2] == 'fn': return f'(&{v[0]})', v[1]
            return f.tmp(t, v[0]), t
        if k in ('deref', 'field', 'index'):
            if k == 'field' and not f.is_place(e[1]):
                x, t = f.val(e[1], env); ft = f.ty(e, env); return (x if t == ft and e[2] == '0' and t not in STRUCTS else f'{x}.f_{e[2]}'), ft
            p, t = f.place(e, env); return f.tmp(t, p), t
        if k == 'ref':
            if e[1][0] == 'path' and not (len(e[1][1]) == 1 and e[1][1][0] in env) and f.g.vals.get(f.g.key(e[1][1]), (0, 0, 0))[2] == 'fn': return f.val(e[1], env)
            if e[1][0] == 'str': return f.val(e[1], env)
            if not f.is_place(e[1]):
                x, t = f.val(e[1], env, want[1] if want and want[0] == 'ptr' else None); n = f.new(); f.put(f'{f.c.t(t)} {n} = {x};'); return f'(&{n})', ('ptr', t)
            p, t = f.place(e[1], env); return f.tmp(('ptr', t), f'&{p}'), ('ptr', t)
        if k == 'str':
            b = strbytes(e[1]); t = ('arr', 'u8', len(b)); n = f.new('str'); f.put(f'static {f.c.t(t)} {n} = {{{{{", ".join(map(str, b))}}}}};'); return f'(&{n})', ('ptr', t)
        if k == 'neg':
            if e[1][0] == 'num':
                t = f.ty(e[1], env); t = want if t in (None, 'f64?') and want else 'f64' if t == 'f64?' else t or 'i32'; x, t = f.val(e[1], env, t); return f'(({f.c.t(t)})-{x})', t
            x, t = f.val(e[1], env, want); return f.tmp(t, f'({f.c.t(t)})-{x}'), t
        if k == 'not': x, t = f.val(e[1], env, want); return f.tmp(t, f'!{x}' if t == 'bool' else f'({f.c.t(t)})~{x}'), t
        if k == 'as': return f.conv(e, env)
        if k == 'bin': return f.bin(e, env, want)
        if k == 'set':
            _, o, l, r = e
            if l[0] == 'path' and l[1] == ['_']: f.val(r, env); return '', UNIT
            if not o:
                t = f.ty(l, env); x, xt = f.val(r, env, t);
                if xt == '!': return '', '!'
                p, t = f.place(l, env); f.put(f'{p} = {x};')
            else:
                t = f.ty(l, env); x, xt = f.val(r, env, t if o not in ('<<', '>>') else None); p, t = f.place(l, env); f.put(f'{p} = {f.op(o, p, x, t, xt)};')
            return '', UNIT
        if k == 'return':
            if e[1]:
                x, t = f.val(e[1], env, f.ret)
                if t == '!': return '', '!'
                f.put('return;' if t == UNIT else f'return {x};')
            else: f.put('return;')
            return '', '!'
        if k in ('break', 'continue'):
            l = next((l for l in reversed(f.loops) if (l[0] == e[1] if e[1] else l[3])), None)
            if not l: raise Left(f'{k} out of {e[1]}')
            if k == 'break':
                if e[2]:
                    x, t = f.val(e[2], env, l[4])
                    if t == '!': return '', '!'
                    if x: f.put(f'{l[5]} = {x};')
                f.put(f'goto {l[1]};')
            else: f.put(f'goto {l[2]};')
            return '', '!'
        if k == 'block': return f.block(e, env, want)
        if k == 'if': return f.cond(e, env, want)
        if k == 'loop': return f.loop(e, env, want)
        if k == 'match': return f.match(e, env, want)
        if k == 'struct':
            n = f.new(); f.put(f'{f.c.t(e[1])} {n}; __builtin_memset(&{n}, 0, sizeof {n});'); ft = dict(STRUCTS[e[1]][0])
            if e[3]: x, _ = f.val(e[3], env, e[1]); f.put(f'{n} = {x};')
            for m, v in e[2]:
                x, _ = f.val(v, env, ft[m])
                if x: f.put(f'{n}.f_{m} = {x};')
            return n, e[1]
        if k == 'tuple':
            if not e[1]: return '', UNIT
            w = want[1:] if want and want[0] == 'tup' and len(want) == len(e[1]) + 1 else [None] * len(e[1]); vs = [f.val(x, env, y) for x, y in zip(e[1], w)]
            t = ('tup', *(v[1] for v in vs)); return f.tmp(t, f'({f.c.t(t)}){{{", ".join(v[0] for v in vs)}}}'), t
        if k in ('array', 'repeat'):
            w = want[1] if want and want[0] == 'arr' else None; w = w or f.ty(e, env)[1]; t = ('arr', w, len(e[1]) if k == 'array' else number(e[2])); n = f.new(); f.put(f'{f.c.t(t)} {n}; __builtin_memset(&{n}, 0, sizeof {n});')
            if k == 'array':
                for i, v in enumerate(e[1]): x, _ = f.val(v, env, w); f.put(f'{n}.a[{i}] = {x};')
            elif not (e[1][0] == 'num' and number(e[1]) == 0) and t[2]: x, _ = f.val(e[1], env, w); f.put(f'for (unsigned long i_ = 0; i_ < {t[2]}; i_++) {n}.a[i_] = {x};')
            return n, t
        if k == 'call': return f.call(e, env, want)
        if k == 'meth': return f.meth(e, env, want)
        if k == 'macro': return f.macro(e, env)
        raise Left('a value ' + k)

    def is_place(f, e):
        while e[0] in ('field', 'index', 'paren'): e = e[1]
        return e[0] in ('path', 'deref')
    def place(f, e, env):
        """A C lvalue; what it holds of expressions is worked out before."""
        k = e[0]
        if k == 'paren': return f.place(e[1], env)
        if k == 'path':
            if len(e[1]) == 1 and e[1][0] in env: n = env[e[1][0]]; return n[0], n[1]
            t = f.ty(e, env); return f.g.vals[f.g.key(e[1])][0], t
        if k == 'deref':
            x, t = f.val(e[1], env)
            if t[0] != 'ptr': raise Left(f'a pointee of {t}')
            return f'(*{x})', t[1]
        if k == 'field':
            p, t = f.place(e[1], env) if f.is_place(e[1]) else f.val(e[1], env)
            if isinstance(t, tuple) and t[0] == 'ptr': p, t = f'(*{p})', t[1]
            ft = f.ty(e, env); return (p if e[2] == '0' and t == ft and t not in STRUCTS else f'{p}.f_{e[2]}'), ft
        if k == 'index':
            p, t = f.place(e[1], env) if f.is_place(e[1]) else f.val(e[1], env)
            if isinstance(t, tuple) and t[0] == 'ptr': p, t = f'(*{p})', t[1]
            i, _ = f.val(e[2], env, 'usize'); f.put(f'if ({i} >= {t[2]}ul) __builtin_trap();'); return f'{p}.a[{i}]', t[1]
        x, t = f.val(e, env); n = f.new(); f.put(f'{f.c.t(t)} {n} = {x};'); return n, t

    def conv(f, e, env):
        t = e[2]; st = f.ty(e[1], env); x, st = f.val(e[1], env, t if st is None and t in INTS else None)
        if t == '_': return x, st
        if isinstance(t, tuple) and t[0] == 'ptr' and t[1] == '_': t = ('ptr', st[1])
        if st in ('f32', 'f64') and t in INTS:
            b, s = INTS[t]; hi = f'{2**(b - s)}.0' ; lo = f'-{2**(b - 1)}.0' if s else '0.0'; ct = f.c.t(t); top = f.val(['num', str(2**(b - s) - 1) + t], env)[0]; bot = f.val(['num', str(2**(b - 1) if s else 0) + t], env)[0]
            return f.tmp(t, f'{x} != {x} ? ({ct})0 : {x} >= {hi} ? {top} : {x} <= {lo} ? {bot} : ({ct}){x}'), t
        if st == '!': return '', '!'
        return f.tmp(t, f'({f.c.t(t)}){x}'), t

    def op(f, o, a, b, t, bt):
        ct = f.c.t(t)
        if t in ('f32', 'f64'):
            if o == '%': raise Left('% of a float')
            return f'({ct})({a} {o} {b})'
        if t == 'bool': return f'({a} {o} {b})'
        if t not in INTS: raise Left(f'{o} of {t}')
        n, s = INTS[t]
        if o in ('<<', '>>'): return f'({ct})({a} {o} ((unsigned long){b} & {n - 1}))'
        if o in '/%': return f'({b} == 0{f" || ({b} == -1 && {a} == ({ct})((unsigned __int128)1 << {n - 1}))" if s else ""} ? (__builtin_trap(), ({ct})0) : ({ct})({a} {o} {b}))'
        return f'({ct})({a} {o} {b})'
    def bin(f, e, env, want):
        _, o, l, r = e
        if o in ('&&', '||'):
            n = f.new(); f.c.t('bool'); x, t = f.val(l, env, 'bool'); f.put(f'T_bool {n} = {x or 0};'); f.put(f'if ({"" if o == "&&" else "!"}{n}) {{'); y, yt = f.val(r, env, 'bool')
            if yt != '!': f.put(f'{n} = {y};')
            f.put('}'); return n, 'bool'
        lt = f.ty(l, env)
        if o in ('<<', '>>'): x, t = f.val(l, env, want); y, yt = f.val(r, env, None); return f.tmp(t, f.op(o, x, y, t, yt)), t
        t = lt or f.ty(r, env)
        if t in (None, 'f64?'): t = want if want and want != 'bool' else 'f64' if t else 'i32'
        x, xt = f.val(l, env, t); y, yt = f.val(r, env, t)
        if '!' in (xt, yt): return '', '!'
        if o in ('==', '!=', '<', '>', '<=', '>='): f.c.t('bool'); return f.tmp('bool', f'{x} {o} {y}'), 'bool'
        return f.tmp(t, f.op(o, x, y, t, yt)), t

    def body(f, b, env, want):
        """A block's statements inside braces already open: its value and type."""
        ss, tail = b
        for s in ss:
            if s[0] != 'let': f.val(s, env, UNIT); continue
            q, t, e = s[1:]
            if q[0] == 'tup':
                x, t = f.val(e, env, t)
                for i, y in enumerate(q[1]):
                    if y[0] == 'bind': n = f.new('v_' + y[1]); f.put(f'{f.c.t(t[1 + i])} {n} = {x}.f_{i};'); env = {**env, y[1]: (n, t[1 + i])}
                continue
            if q[0] == 'any': f.val(e, env, t); continue
            if e and e[0] == 'closure':
                n = f.new('v_' + q[1]); ps = [(p, f.new('v_' + p), pt) for p, pt in e[1]]; r = e[2] or UNIT; keep = f.out, f.loops, f.ret; f.out, f.loops, f.ret = [], [], r
                x, xt = f.val(e[3], {**env, **{p: (m, pt) for p, m, pt in ps}}, r)
                if x and xt != '!': f.put(f'return {x};')
                inner = f.out; f.out, f.loops, f.ret = keep; f.put(f'{f.c.t(r)} {n}({", ".join(f.c.t(pt) + " " + m for _, m, pt in ps) or "void"}) {{'); f.out += inner; f.put('}')
                env = {**env, q[1]: (n, ('fn', tuple(pt for _, _, pt in ps), r, False), 'closure')}; continue
            if e and e[0] == 'call' and e[1][0] == 'path' and e[1][1][-1] in ('uninit', 'zeroed') and e[1][1][-2:-1] == ['MaybeUninit']:
                t = t if t not in (None, '_') else f.uninit(q[1], ss[ss.index(s) + 1:] + ([tail] if tail else []), env)
                n = f.new('v_' + q[1]); f.put(f'{f.c.t(t)} {n};' if t != UNIT else f'char {n};'); env = {**env, q[1]: (n, t)}; continue
            t = f.lettype(q, t, e, env); n = f.new('v_' + q[1])
            if e is None: f.put(f'{f.c.t(t)} {n};')
            else:
                x, xt = f.val(e, env, t)
                if t == UNIT: env = {**env, q[1]: (n, t)}; continue
                f.put(f'{f.c.t(t)} {n}{" = " + x if xt != "!" else ""};')
            env = {**env, q[1]: (n, t)}
        if tail is None: return '', f.blockty(b, env) if ss and ss[-1][0] != 'let' else UNIT
        x, t = f.val(tail, env, want); return x, t
    def uninit(f, name, rest, env):
        """The type of an uninitialized object: that of the closure whose answer goes into it."""
        out = []
        def go(x):
            if isinstance(x, (list, tuple)):
                if x and x[0] == 'call' and x[1][0] == 'path' and x[1][1][-1].startswith('c2r_down_') and name in str(x[2][2]): out.append(x[2][1][1][1][-1])
                for y in x: go(y)
        go(rest)
        if not out: raise Left('an uninitialized object of no type')
        return env[out[0]][1][2]

    def held(f, want, e, env):
        """The object an `if`'s, a block's value goes into, or None; its type."""
        t = f.ty(e, env); t = want if t is None else t; t = 'i32' if t is None else 'f64' if t == 'f64?' else t
        if t in (UNIT, '!'): return None, t
        n = f.new(); f.put(f'{f.c.t(t)} {n};'); return n, t
    def into(f, n, x, t):
        if n and t != '!': f.put(f'{n} = {x};')
    def block(f, e, env, want):
        l = e[2]; n, t = f.held(want, e, env)
        if l: out = f.new('out'); f.loops.append((l, out, None, False, t, n))
        f.put('{'); x, xt = f.body(e[1], env, t if n else want); f.into(n, x, xt); f.put('}')
        if l: f.loops.pop(); f.put(f'{out}:;')
        return n or '', t
    def cond(f, e, env, want):
        n, t = f.held(want, e, env); x, xt = f.val(e[1], env, 'bool')
        if xt == '!': return '', '!'
        f.put(f'if ({x}) {{'); y, yt = f.body(e[2], env, t if n else want); f.into(n, y, yt); f.put('}')
        if e[3]: f.put('else {'); y, yt = f.val(e[3], env, t if n else want); f.into(n, y, yt); f.put('}')
        return n or '', t
    def loop(f, e, env, want):
        n, t = f.held(want, e, env); out, on = f.new('out'), f.new('on'); f.put(f'for (;;) {{ {on}:;'); f.loops.append((e[1], out, on, True, t, n))
        if e[2]: x, xt = f.val(e[2], env, 'bool'); f.put(f'if (!{x}) goto {out};') if xt != '!' else None
        f.put('{'); f.body(e[3], env, UNIT); f.put('}'); f.loops.pop(); f.put(f'}} {out}:;'); return n or '', t
    def match(f, e, env, want):
        n, t = f.held(want, e, env); x, st = f.val(e[1], env); end = f.new('out'); any_ = False
        for ps, b in e[2]:
            cs = []; env2 = env; pre = []
            for q in ps:
                k = q[0]; num = lambda y: f.val(y, env, st)[0]
                if k == 'any': cs.append('1')
                elif k == 'is': cs.append(f'{x} == {num(q[1])}')
                elif k == 'range': cs.append(f'({x} >= {num(q[1])} && {x} <= {num(q[2])})')
                elif k == 'from': cs.append(f'{x} >= {num(q[1])}')
                elif k == 'upto': cs.append(f'{x} <= {num(q[1])}')
                elif k == 'None': cs.append(f'!{x}' if st[0] == 'fn' else f'!{x}.some')
                elif k == 'bind': cs.append('1'); env2 = {**env, q[1]: (x, st)}
                elif k in ('Some', 'Ok', 'Err'):
                    cs.append(x if st[0] == 'fn' else f'{x}.some' if k == 'Some' else f'{x}.ok' if k == 'Ok' else f'!{x}.ok')
                    if q[1][0] == 'bind': m = f.new('v_' + q[1][1]); it = st if st[0] == 'fn' else st[1]; pre.append(f'{f.c.t(it)} {m} = {x if st[0] == "fn" else x + ".v"};'); env2 = {**env, q[1][1]: (m, it)}
                    elif q[1][0] != 'any': raise Left('a pattern in a pattern')
                else: raise Left('a pattern ' + k)
            f.put(f'if ({" || ".join(cs)}) {{'); [f.put(p) for p in pre]; y, yt = f.val(b, env2, t if n else want); f.into(n, y, yt); f.put(f'goto {end}; }}')
        f.put(f'__builtin_trap(); {end}:;'); return n or '', t

    # --- calls
    def generic(f, e, env): return e[1][2][0] if e[1][0] == 'path' and e[1][2] else None
    def callty(f, e, env):
        c = e[1]
        if c[0] == 'path' and not (len(c[1]) == 1 and c[1][0] in env):
            n, k = c[1][-1], f.g.key(c[1])
            if k in f.g.vals: return f.g.vals[k][1][2]
            if c[1][0] == 'core' or len(c[1]) > 1:
                g = f.generic(e, env)
                if n in ('null_mut', 'null'): return ('ptr', g) if g and g != '_' else None
                if n in ('size_of', 'align_of', 'size_of_val'): return 'usize'
                if n == 'zeroed': return g
                if n == 'transmute': return c[2][1]
                if n in ('read_volatile', 'read', 'read_unaligned'): return f.ty(e[2][0], env)[1]
                if n in ('write_volatile', 'write', 'write_unaligned', 'fence', 'compiler_fence', 'copy', 'copy_nonoverlapping', 'write_bytes'): return UNIT
                if n == 'from_ptr' : return ('atomic', f.ty(e[2][0], env)[1])
                if n == 'black_box': return f.ty(e[2][0], env)
                if n == 'inside': return ('ptr', f.ty(e[2][0], env)[1][1])   # (c2r_rt's: an array's element held to the structure round the array, doc/core/SPEC.md §15.92)
                if n in ('abort', 'unreachable_unchecked'): return '!'
                if n == 'from_bits': return c[1][-2]
            if n.startswith('c2r_down_'): return UNIT
            if n in ('Some', 'Const'): return f.ty(e[2][0], env)
            raise Left('a call of ' + '::'.join(c[1]))
        t = f.ty(c, env)
        if t and t[0] == 'fn': return t[2]
        raise Left(f'a call of {t}')
    def call(f, e, env, want):
        c, as_ = e[1], e[2]
        if c[0] == 'path' and not (len(c[1]) == 1 and c[1][0] in env):
            n, k = c[1][-1], f.g.key(c[1])
            if k in f.g.vals: v = f.g.vals[k]; return f.invoke(v[0], v[1], as_, env)
            t = f.callty(e, env); g = f.generic(e, env)
            if n in ('null_mut', 'null'): t = t or (want if want and want[0] == 'ptr' else ('ptr', 'u8')); return f'(({f.c.t(t)})0)', t
            if n in ('size_of', 'align_of'): return f'((T_usize){"sizeof" if n == "size_of" else "_Alignof"}({f.c.t(g)}))' if f.c.t('usize') else '', 'usize'
            if n == 'zeroed': t = t if t and t != '_' else want; m = f.new(); f.put(f'{f.c.t(t)} {m}; __builtin_memset(&{m}, 0, sizeof {m});'); return m, t
            if n == 'transmute': x, xt = f.val(as_[0], env, c[2][0]); m, a = f.new(), f.new(); f.put(f'{f.c.t(xt)} {a} = {x}; {f.c.t(t)} {m}; _Static_assert(sizeof {a} == sizeof {m}, ""); __builtin_memcpy(&{m}, &{a}, sizeof {m});'); return m, t
            if n in ('read_volatile', 'read', 'read_unaligned'): x, xt = f.val(as_[0], env); return f.tmp(t, f'*(volatile {f.c.t(t)} *){x}'), t
            if n in ('write_volatile', 'write', 'write_unaligned'): x, xt = f.val(as_[0], env); y, _ = f.val(as_[1], env, xt[1]); f.put(f'*(volatile {f.c.t(xt[1])} *){x} = {y};'); return '', UNIT
            if n in ('fence', 'compiler_fence'): f.put('__sync_synchronize();'); return '', UNIT
            if n in ('copy', 'copy_nonoverlapping'): x, xt = f.val(as_[0], env); y, _ = f.val(as_[1], env); z, _ = f.val(as_[2], env, 'usize'); f.put(f'__builtin_memmove({y}, {x}, {z} * sizeof *{x});'); return '', UNIT
            if n == 'write_bytes': x, xt = f.val(as_[0], env); y, _ = f.val(as_[1], env, 'u8'); z, _ = f.val(as_[2], env, 'usize'); f.put(f'__builtin_memset({x}, {y}, {z} * sizeof *{x});'); return '', UNIT
            if n == 'from_ptr': return f.val(as_[0], env)[0], t
            if n == 'black_box': return f.val(as_[0], env)
            if n == 'inside':
                x, xt = f.val(as_[0], env); i, at, whole = [f.val(a, env, 'usize')[0] for a in as_[1:]]; z = f'sizeof({f.c.t(t[1])})'
                f.put(f'if ({i} + {at} / {z} >= {at} / {z} + ({whole} - {at}) / {z}) __builtin_trap();'); return f'(({f.c.t(t)})((T_usize){x} + {i} * {z}))', t
            if n in ('abort', 'unreachable_unchecked'): f.put('__builtin_trap();'); return '', '!'
            if n in ('Some', 'Const'): return f.val(as_[0], env, want)
            if n.startswith('c2r_down_'):   # (the stack taken for arrays of variable length: the function goes on in its closure, which gets the room)
                z, _ = f.val(as_[0], env, 'usize'); r, rt = f.val(as_[2], env); fn = as_[1][1][1][-1]; v = env[fn]; m = f.new()
                f.put(f'T_u8 *{m} = __builtin_alloca_with_align({z} + 16, 128);'); f.c.t('u8'); f.put(f'{"" if v[1][2] == UNIT else "*" + r + " = "}{v[0]}({m});'); return '', UNIT
            raise Left('a call of ' + '::'.join(c[1]))
        if c[0] == 'path': v = env[c[1][0]]; return f.invoke(f'{v[0]}', v[1], as_, env)
        x, t = f.val(c, env); return f.invoke(f'(*{x})', t, as_, env)
    def invoke(f, n, t, as_, env):
        ps = t[1]; xs = []
        for i, a in enumerate(as_):
            x, xt = f.val(a, env, ps[i] if i < len(ps) else None)
            if xt == '!': return '', '!'
            xs.append(x)
        return f.tmp(t[2], f'{n}({", ".join(xs)})'), t[2]

    SAME = {'wrapping_add', 'wrapping_sub', 'saturating_sub', 'wrapping_mul', 'wrapping_neg', 'wrapping_shl', 'wrapping_shr', 'wrapping_div', 'wrapping_rem', 'wrapping_abs', 'swap_bytes', 'rotate_left', 'rotate_right', 'abs', 'min', 'max', 'clone', 'cast_mut', 'cast_const', 'byte_add', 'wrapping_byte_add', 'wrapping_byte_sub', 'add', 'sub', 'offset', 'wrapping_offset', 'to_be', 'to_le'}
    def methty(f, e, env):
        m = e[2]; t = f.ty(e[1], env)
        if t and t[0] == 'atomic': return t[1] if m not in ('store', 'compare_exchange', 'compare_exchange_weak') else UNIT if m == 'store' else ('res', t[1])
        if m in f.SAME: return t or (f.ty(e[3][0], env) if e[3] and 'sh' not in m else None)
        if m in ('assume_init',): return t
        if m == 'unwrap': return t if t[0] == 'fn' else t[1]
        if m == 'as_mut_ptr': return ('ptr', t if t[0] != 'arr' or f.uninits(e[1]) else t[1])
        if m == 'as_ptr': return ('ptr', t[1])
        if m in ('is_null', 'is_some', 'is_none', 'is_nan', 'is_infinite', 'is_sign_negative'): return 'bool'
        if m in ('read', 'read_volatile', 'read_unaligned'): return t[1]
        if m in ('write', 'write_volatile', 'write_unaligned', 'write_bytes', 'copy_from'): return UNIT
        if m in ('leading_zeros', 'trailing_zeros', 'count_ones'): return 'u32'
        if m == 'cast': return ('ptr', e[4][0] if e[4] else 'u8')
        if m == 'unsigned_abs': return 'u' + t[1:]
        if m == 'to_bits': return 'u32' if t == 'f32' else 'u64'
        if m.startswith('overflowing_'): return ('tup', t, 'bool')
        if m in ('addr',): return 'usize'
        raise Left('a method ' + m)
    def uninits(f, e): return e[0] == 'path' and e[1][-1].startswith('c2r_r')
    def meth(f, e, env, want):
        _, r, m, as_, g = e; t = f.methty(e, env); rt = f.ty(r, env)
        if m == 'as_mut_ptr': p, pt = f.place(r, env); return (f'(&{p})' if t[1] == pt else f'(&{p}.a[0])') if pt != UNIT else f'((void *)&{p})', t
        if m == 'as_ptr' and rt[0] == 'arr': p, _ = f.place(r, env); return f'(&{p}.a[0])', t
        if m == 'assume_init' and t == UNIT: return '', UNIT
        if m == 'write' and rt[0] != 'ptr': y, _ = f.val(as_[0], env, rt); p, _ = f.place(r, env); f.put(f'{p} = {y};'); return '', UNIT   # (MaybeUninit's)
        x, rt = f.val(r, env, want if rt is None else None); t = t or rt
        if rt and rt[0] == 'atomic':
            vs = [f.val(a, env, rt[1])[0] for a in as_ if not (a[0] == 'path' and a[1][-1] in ('SeqCst', 'Relaxed', 'Acquire', 'Release', 'AcqRel'))]; o = '__ATOMIC_SEQ_CST'
            if m == 'load': return f.tmp(t, f'__atomic_load_n({x}, {o})'), t
            if m == 'store': f.put(f'__atomic_store_n({x}, {vs[0]}, {o});'); return '', UNIT
            if m == 'swap': return f.tmp(t, f'__atomic_exchange_n({x}, {vs[0]}, {o})'), t
            if m in ('compare_exchange', 'compare_exchange_weak'): n = f.new(); f.put(f'{f.c.t(t)} {n}; {n}.v = {vs[0]}; {n}.ok = __atomic_compare_exchange_n({x}, &{n}.v, {vs[1]}, 0, {o}, {o});'); return n, t
            if m in ('fetch_add', 'fetch_sub', 'fetch_and', 'fetch_or', 'fetch_xor', 'fetch_nand'): return f.tmp(t, f'__atomic_{m}({x}, {vs[0]}, {o})'), t
            raise Left('an atomic ' + m)
        if m == 'unwrap': f.put(f'if (!{x}{"" if rt[0] == "fn" else ".some" if rt[0] == "opt" else ".ok"}) __builtin_trap();'); return (x if rt[0] == 'fn' else x + '.v'), t
        ct = f.c.t(rt) if rt != UNIT else ''; a = lambda i, w: f.val(as_[i], env, w)[0]
        if m in ('clone', 'cast_mut', 'cast_const', 'assume_init', 'to_le'): return x, t
        if rt[0] == 'ptr':
            if m in ('add', 'wrapping_add', 'offset', 'wrapping_offset'): y = a(0, 'usize' if 'add' in m else 'isize'); return f.tmp(t, f'({ct})((unsigned long){x} + (unsigned long){y} * sizeof *{x})'), t
            if m in ('sub', 'wrapping_sub'): y = a(0, 'usize'); return f.tmp(t, f'({ct})((unsigned long){x} - (unsigned long){y} * sizeof *{x})'), t
            if m in ('byte_add', 'wrapping_byte_add'): y = a(0, 'usize'); return f.tmp(t, f'({ct})((unsigned long){x} + {y})'), t
            if m == 'wrapping_byte_sub': y = a(0, 'usize'); return f.tmp(t, f'({ct})((unsigned long){x} - {y})'), t
            if m == 'is_null': f.c.t('bool'); return f.tmp('bool', f'{x} == 0'), 'bool'
            if m in ('read', 'read_volatile', 'read_unaligned'): return f.tmp(t, f'*(volatile {f.c.t(t)} *){x}') if t != UNIT else '', t
            if m in ('write', 'write_volatile', 'write_unaligned'): y = a(0, rt[1]); f.put(f'*(volatile {f.c.t(rt[1])} *){x} = {y};'); return '', UNIT
            if m == 'cast': return f.tmp(t, f'({f.c.t(t)}){x}'), t
            if m == 'addr': f.c.t('usize'); return f.tmp('usize', f'(T_usize){x}'), 'usize'
            if m == 'write_bytes': y = a(0, 'u8'); z = a(1, 'usize'); f.put(f'__builtin_memset({x}, {y}, {z} * sizeof *{x});'); return '', UNIT
        if rt[0] == 'fn' and m in ('is_some', 'is_none'): f.c.t('bool'); return f.tmp('bool', f'{x} {"!=" if m == "is_some" else "=="} 0'), 'bool'
        if rt in INTS:
            n, s = INTS[rt]; w = re.match(r'(wrapping|overflowing)_(\w+)$', m); u = f'({f.c.t("u" + rt[1:])})'
            if w and w[2] in ('shl', 'shr'): y = a(0, 'u32'); return f.tmp(t, f.op('<<' if w[2] == 'shl' else '>>', x, y, rt, 'u32')), t
            if w and w[1] == 'wrapping':
                if w[2] == 'neg': return f.tmp(t, f'({ct})-{x}'), t
                if w[2] == 'abs': return f.tmp(t, f'({ct})({x} < 0 ? -{x} : {x})'), t
                y = a(0, rt); o = {'add': '+', 'sub': '-', 'mul': '*', 'div': '/', 'rem': '%'}[w[2]]
                if o in '/%' and s: return f.tmp(t, f'{y} == 0 ? (__builtin_trap(), ({ct})0) : {y} == -1 ? ({ct}){"-" + x if o == "/" else 0} : ({ct})({x} {o} {y})'), t
                if o == '*' and n == 16: return f.tmp(t, f'({ct})((unsigned){x} * (unsigned){y})'), t
                return f.tmp(t, f.op(o, x, y, rt, rt)), t
            if w: y = a(0, rt); q = f.new(); f.c.t(t); f.put(f'{f.c.t(t)} {q}; {q}.f_1 = __builtin_{w[2]}_overflow({x}, {y}, &{q}.f_0);'); return q, t
            if m == 'count_ones' and n <= 64: return f.tmp('u32', f'__builtin_popcountl((unsigned long){u}{x})'), t
            if m == 'trailing_zeros' and n <= 64: return f.tmp('u32', f'{x} ? __builtin_ctzl((unsigned long){u}{x}) : {n}'), t
            if m == 'leading_zeros' and n <= 64: return f.tmp('u32', f'{x} ? __builtin_clzl((unsigned long){u}{x}) - {64 - n} : {n}'), t
            if m in ('swap_bytes', 'to_be'): return f.tmp(t, x if n == 8 else f'({ct})__builtin_bswap{n}({x})'), t
            if m in ('rotate_left', 'rotate_right'): y = a(0, 'u32'); l, h = ('<<', '>>') if m == 'rotate_left' else ('>>', '<<'); return f.tmp(t, f'({ct})(({u}{x} {l} ({y} & {n - 1})) | ({u}{x} {h} (-{y} & {n - 1})))'), t
            if m == 'unsigned_abs': return f.tmp(t, f'{x} < 0 ? {u}-{x} : {u}{x}'), t
            if m == 'saturating_sub' and not INTS[rt][1]: y = a(0, rt); return f.tmp(t, f'{x} > {y} ? {x} - {y} : 0'), t
            if m in ('min', 'max'): y = a(0, rt); return f.tmp(t, f'{x} {"<" if m == "min" else ">"} {y} ? {x} : {y}'), t
        if rt in ('f32', 'f64'):
            if m == 'abs': return f.tmp(t, f'({ct})__builtin_fabs({x})'), t
            if m == 'is_nan': f.c.t('bool'); return f.tmp('bool', f'{x} != {x}'), 'bool'
            if m == 'to_bits': q = f.new(); f.put(f'{f.c.t(t)} {q}; {{ {ct} b_ = {x}; __builtin_memcpy(&{q}, &b_, sizeof b_); }}'); return q, t
        raise Left(f'a method {m} of {rt}')

    def macro(f, e, env):
        if e[1] in ('panic', 'unreachable'): f.put('__builtin_trap();'); return '', '!'
        if e[1] in ('assert', 'debug_assert'): p = P(list(e[2])); x, _ = f.val(p.expr(), env, 'bool'); f.put(f'if (!{x}) __builtin_trap();'); return '', UNIT
        if e[1] == 'offset_of':
            p = P(list(e[2])); t = p.type(); p.take(','); fs = [p.ident()]
            while p.got('.'): fs.append(p.ident())
            f.c.t('usize'); return f'((T_usize)__builtin_offsetof({f.c.t(t)}, {".".join("f_" + x for x in fs)}))', 'usize'
        if e[1] == 'asm': return f.asm(e, env)
        raise Left(e[1] + '!')
    def asm(f, e, env):
        """asm! for arm64, for gcc's assembler: the lines, general registers in and out, and labels. For x86-64: `att`."""
        p = P(list(e[2])); lines, ops, opts = [], [], []
        while p.i < len(p.t):
            if p.t[p.i][0] == 'str': lines.append(strbytes(p.take()).decode())
            elif p.at('options'): p.take(); i = p.i; p.skip(); opts = [t[1] for t in p.t[i:p.i]]
            elif p.at('clobber_abi'): raise Left('asm! with clobber_abi')
            else:
                n = None
                if p.ahead() == '=': n = p.ident(); p.take()
                d = p.ident()
                if d == 'label': ops.append((n, d, None, p.block(), None))
                elif d in ('sym', 'const'): ops.append((n, d, None, p.expr(), None))
                else:
                    p.take('('); r = strbytes(p.take()).decode() if p.t[p.i][0] == 'str' else p.ident(); p.take(')'); a = p.expr() if not p.at('_') else (p.take(), None)[1]; ops.append((n, d, r, a, (p.expr() if not p.at('_') else (p.take(), None)[1]) if p.got('=>') else a))
            p.got(',')
        if [l.split()[0] for l in lines] in (['ud2'], ['brk']): f.put('__builtin_trap();'); return '', '!'   # (where c2r left out a call that its reading finds dead)
        if 'att_syntax' in opts: return f.att(lines, ops, env, opts)
        outs, ins, labels, clob, after, names = [], [], [], ['memory', 'cc'], [], {}
        for i, (n, d, r, a, b) in enumerate(ops):
            n = n or f'o{i}_'; con = {'reg': 'r', 'vreg': 'w'}.get(r)
            if d == 'label': l = f.new('asm'); labels.append((l, a)); names[n] = ('l', l); continue
            if d == 'const': names[n] = ('c', number(a)); continue
            if d == 'sym': names[n] = ('c', f.g.vals[f.g.key(a[1])][3]); continue
            if con is None:
                if a is None: clob.append(r); continue
                raise Left('asm! with the register ' + r)
            names[n] = ('o', n)
            if d == 'in': x, t = f.val(a, env); ins.append(f'[{n}] "{con}"({x})'); continue
            if d == 'const': continue
            if d in ('inout', 'inlateout'): x, t = f.val(a, env)
            else: x, t = None, f.ty(b, env) if b else 'u64'
            q = f.new(); f.put(f'{f.c.t(t)} {q}{" = " + x if x else ""};'); outs.append(f'[{n}] "{"+" if x else "="}{"&" if d in ("out", "inout") else ""}{con}"({q})')
            if b: after.append((b, q, t))
        def sub(m):
            if m[0] in ('{{', '}}'): return m[0][0]
            k, v = names[list(names)[int(m[1])] if m[1].isdigit() else m[1]]
            return f'%l[{v}]' if k == 'l' else str(v) if k == 'c' else f'%{m[2] or ""}[{v}]'
        t = '\\n'.join(re.sub(r'\{\{|\}\}|\{(\w+)(?::(\w))?\}', sub, l.replace('%', '%%')).replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\t', ' ') for l in lines)
        f.put(f'__asm__ {"goto" if labels else "volatile"}("{t}" : {", ".join(outs)} : {", ".join(ins)} : {", ".join(chr(34) + c + chr(34) for c in clob)}{" : " + ", ".join(l for l, _ in labels) if labels else ""});')
        def store():
            for b, q, qt in after: pl, _ = f.place(b, env); f.put(f'{pl} = {q};')
        store()
        if labels:
            end = f.new('out'); f.put(f'goto {end};')
            for l, b in labels: f.put(f'{l}:; {{'); store(); f.body(b, env, UNIT); f.put(f'goto {end}; }}')
            f.put(f'{end}:;')
        return '', '!' if 'noreturn' in opts else UNIT
    def att(f, lines, ops, env, opts):
        """asm! of x86-64: the few instructions the sets have, each a C statement, so that this text too runs on any machine."""
        regs, labels, after = {}, {}, []
        for i, (n, d, r, a, b) in enumerate(ops):
            n = n or str(i)
            if d == 'label': labels[n] = (f.new('asm'), a); continue
            if d == 'const': regs[n] = (None, f'{number(a)}l', 'i64'); continue
            if d == 'sym': regs[n] = (None, f'&{f.g.vals[f.g.key(a[1])][0]}', 'i64'); continue
            x, t = f.val(a, env) if d in ('in', 'inout', 'inlateout') else (None, f.ty(b, env) if b else 'u64'); q = f.new(); f.put(f'{f.c.t(t)} {q}{" = " + x if x else ""};'); regs[n] = (q, q, t)
            if d != 'in' and b: after.append((b, q))
        zf, end = f.new('zf'), f.new('out'); own = {}; f.put(f'int {zf} = 0;')
        flat = [x.strip() for l in lines for x in re.split(r'[\n;]', l)]; flat = [x for x in flat if x and x[0] != '#']; marks = {}
        for i, x in enumerate(flat):
            if re.fullmatch(r'\d+:', x): marks.setdefault(x[:-1], []).append((i, f.new('asm')))
        def opnd(x, w):
            ct = {1: 'char', 4: 'int', 8: 'long', 'f': 'float'}[w]; m = re.fullmatch(r'\$(-?\w+)', x)
            if m: return f'(({ct}){m[1]}l)'
            m = re.fullmatch(r'\{(\w+)(?::\w)?\}', x)
            if m: return regs[m[1]][1] if m[1] in regs else 0
            m = re.fullmatch(r'(?:(-?\d+)?\(\{(\w+)(?::\w)?\}\)|\{(\w+)\}([+-]\d+)?\(%rip\))', x)
            if m: return f'(*(volatile {ct} *)((unsigned long){regs[m[2] or m[3]][1]} + {int(m[1] or m[4] or 0)}))'
            raise Left('asm! of x86-64 with ' + x)
        for i, x in enumerate(flat):
            if re.fullmatch(r'\d+:', x): f.put(next(l for j, l in marks[x[:-1]] if j == i) + ':;'); continue
            o, _, rest = x.partition(' '); xs = [y.strip() for y in re.split(r',(?![^(]*\))', rest)]
            if o in ('jmp', 'jz', 'je', 'jnz', 'jne'):
                m = re.fullmatch(r'(\d+)([bf])', xs[0])
                if m: js = [q for q in marks[m[1]] if (q[0] > i) == (m[2] == 'f')]; to = js[0 if m[2] == 'f' else -1][1]
                else: to = labels[re.fullmatch(r'\{(\w+)\}', xs[0])[1]][0]
                f.put({'jmp': '', 'jz': f'if ({zf}) ', 'je': f'if ({zf}) ', 'jnz': f'if (!{zf}) ', 'jne': f'if (!{zf}) '}[o] + f'goto {to};'); continue
            w = {'b': 1, 'l': 4, 'q': 8}.get(o[-1]); k = o[:-1]
            if o == 'cvtsi2ssl': f.put(f'{opnd(xs[1], "f")} = (float)(int){opnd(xs[0], 4)};')
            elif k == 'mov': f.put(f'{opnd(xs[1], w)} = {opnd(xs[0], w)};')
            elif k == 'add': f.put(f'{opnd(xs[1], w)} += {opnd(xs[0], w)}; {zf} = {opnd(xs[1], w)} == 0;')
            elif k == 'test': f.put(f'{zf} = ({opnd(xs[0], w)} & {opnd(xs[1], w)}) == 0;')
            else: raise Left('asm! of x86-64: ' + x)
        def store():
            for b, q in after: pl, _ = f.place(b, env); f.put(f'{pl} = {q};')
        store(); f.put(f'goto {end};')
        for l, b in labels.values(): f.put(f'{l}:; {{'); store(); f.body(b, env, UNIT); f.put(f'goto {end}; }}')
        f.put(f'{end}:;'); return '', '!' if 'noreturn' in opts else UNIT


class G:
    """The unit: its names."""
    def __init__(g): g.vals = {}
    def key(g, names):
        names = [n for n in names if n not in ('crate', 'self', 'super')]; return names[-1]


def unit(text):
    toks = lex(text); p = P(toks); c, g = C(), G(); fns, statics, left = [], [], []; STRUCTS.clear(); UNIONS.clear(); ALIASES.clear(); c.t('u8'); c.t('usize'); c.t('bool')
    # (the structures' names first: a brace behind one begins a value)
    for i in range(len(toks) - 1):
        if toks[i][1] in ('struct', 'union') and toks[i + 1][0] == 'id': STRUCTS[toks[i + 1][1]] = None
        if toks[i][1] == 'union' and toks[i + 1][0] == 'id': UNIONS.add(toks[i + 1][1])
    def attrs():
        a = []
        while p.at('#'): p.take(); p.got('!'); i = p.i; p.skip(); a.append(' '.join(t[1] for t in p.t[i + 1:p.i - 1]))
        return a
    def upto(v):
        while not p.at(v): p.skip()
        p.take()
    def params():
        p.take('('); ps = []; va = False
        while not p.at(')'):
            attrs()
            if p.at('..'): p.take(); p.take('.'); va = True; continue
            m = p.got('mut'); n = p.ident()
            p.take(':')
            if p.at('..'): raise Left('a variadic function')
            ps.append((n, p.type())); p.got(',')
        p.take(); return ps, va
    def sym(a, n):
        for x in a:
            m = re.search(r'(?:export_name|link_name) = "([^"]*)"', x)
            if m: return m[1]
        return n
    def items(end):
        while p.i < len(p.t) and not p.at('}'):
            start = p.i; a = attrs();
            if p.i >= len(p.t): break
            if p.got('pub') and p.at('('): p.skip()
            try:
                if p.at('mod'): p.take(); p.ident(); p.take('{'); items('}'); p.take('}')
                elif p.at('use', 'extern') and p.ahead() in ('crate',) or p.at('use'): upto(';')
                elif p.at('impl') or p.at('unsafe') and p.ahead() == 'impl' or p.at('macro_rules', 'trait'):
                    while not p.at('{'): p.skip()
                    p.skip()
                elif p.at('unsafe', 'extern') and [t[1] for t in p.t[p.i:p.i + 4] if t[1] not in ('unsafe', 'extern') and t[0] != 'str'][:1] == ['{']:
                    while not p.at('{'): p.skip()
                    p.take('{')
                    while not p.at('}'):
                        a = attrs(); p.got('pub'); p.got('safe') or p.got('unsafe'); w = p.take();
                        if w == 'static': p.got('mut')
                        n = p.ident(); s = sym(a, n)
                        if w == 'static': p.take(':'); t = p.type(); p.take(';'); g.vals[n] = ('R_' + n, t, 'var', s); statics.append((n, t, None, s, 'extern'))
                        elif w == 'fn':
                            p.take('('); ps = []; va = False
                            while not p.at(')'):
                                if p.at('..'): p.take(); p.take('.'); va = True; continue
                                p.ident(); p.take(':'); ps.append(p.type()); p.got(',')
                            p.take(); r = p.type() if p.got('->') else UNIT; p.take(';'); g.vals[n] = ('R_' + n, ('fn', tuple(ps), r, va), 'fn', s); fns.append((n, None, s, 'extern'))
                        else: raise Left('an extern ' + w)
                    p.take('}')
                elif p.at('struct', 'union'):
                    p.take(); n = p.ident()
                    if p.at('<'):
                        STRUCTS.pop(n, None); d = 0
                        while True:   # (its parameters, `<F: FnMut()>`)
                            d += p.at('<') - p.at('>'); p.skip()
                            if not d: break
                        while not p.at('(', '{', ';'): p.skip()
                        p.skip(); p.got(';'); continue
                    if p.got(';'): STRUCTS[n] = ([], None, False); continue
                    al = next((m[1] for x in a for m in [re.search(r'align \( (\d+) \)', x)] if m), None); pk = any(re.search(r'\bpacked\b', x) for x in a)
                    if p.at('('):
                        p.take(); fs = []
                        while not p.at(')'): attrs(); p.got('pub'); fs.append((str(len(fs)), p.type())); p.got(',')
                        p.take(); p.got(';')
                    else:
                        p.take('{'); fs = []
                        while not p.at('}'):
                            attrs()
                            if p.got('pub') and p.at('('): p.skip()
                            m = p.ident(); p.take(':'); fs.append((m, p.type())); p.got(',')
                        p.take()
                    STRUCTS[n] = (fs, al, pk)
                elif p.at('type'): p.take(); n = p.ident(); p.take('='); ALIASES[n] = p.type(); p.take(';')
                elif p.at('static') or p.at('const') and p.ahead() != 'fn' and p.ahead() != 'unsafe':
                    w = p.take(); p.got('mut'); n = p.take()
                    if n == '_': upto(';'); continue
                    p.take(':'); t = p.type(); p.take('='); i = p.i; upto(';'); ex = any('no_mangle' in x or 'export_name' in x for x in a); g.vals[n] = ('R_' + n, t, 'var', sym(a, n)); statics.append((n, t, toks[i:p.i - 1], sym(a, n), 'global' if ex else 'own'))
                elif p.at('fn', 'unsafe', 'extern', 'const'):
                    while not p.at('fn'): p.skip()
                    p.take(); n = p.ident()
                    if p.at('<'):   # (generic: the stack's way down, which `call` knows)
                        while not p.at('{'): p.skip()
                        p.skip(); continue
                    try: ps, va = params(); r = p.type() if p.got('->') else UNIT
                    except Left:
                        while not p.at('{'): p.skip()
                        p.skip(); raise
                    ex = any('no_mangle' in x or 'export_name' in x for x in a); i = p.i; p.skip(); g.vals[n] = ('R_' + n, ('fn', tuple(t for _, t in ps), r, va), 'fn', sym(a, n)); fns.append((n, (ps, r, toks[i:p.i]), sym(a, n), 'global' if ex else 'own'))
                else: raise Left('an item: ' + ' '.join(t[1] for t in p.t[p.i:p.i + 8]))
            except Left as x:
                left.append((' '.join(t[1] for t in p.t[start:start + 12]), str(x)))
                if p.i == start or str(x).startswith('an item'): raise
    items(None)
    decls, bodies, init = [], [], F(c, g)
    names = {}
    for n, t, v, s, how in statics:
        ct = c.t(t); decls.append(f'{"extern " if how == "extern" else "static " if how == "own" else ""}{ct} R_{n}{f" __asm__({chr(34)}{s}{chr(34)})" if how != "own" else ""};')
    for n, d, s, how in fns:
        t = g.vals[n][1]
        try: ps = ', '.join(c.t(x) for x in t[1]) + (', ...' if t[3] else ''); r = 'void' if t[2] in (UNIT, '!') else c.t(t[2])
        except Left as x: left.append((n, str(x))); continue
        decls.append(f'{"static " if how == "own" else ""}{r} R_{n}({ps or "void"}){f" __asm__({chr(34)}{s}{chr(34)})" if how != "own" else ""};')
    for n, t, v, s, how in statics:
        if v is None: continue
        try:
            x, _ = init.val(P(list(v)).expr(), {}, t)
            if x: init.put(f'__builtin_memcpy((void *)&R_{n}, &(__typeof__(R_{n})){{{x}}}, sizeof R_{n});' if isinstance(t, str) and t not in STRUCTS or t[0] in ('ptr', 'fn') else f'__builtin_memcpy((void *)&R_{n}, &{x}, sizeof R_{n});')
        except Left as x: left.append((n, str(x)))
    for n, d, s, how in fns:
        if not d: continue
        ps, r, body = d; f = F(c, g); f.ret = r; env = {}; args = []
        try:
            for q, t in ps: m = f.new('v_' + q); env[q] = (m, t); args.append(f'{c.t(t)} {m}')
            x, t = f.body(P(list(body)).block(), env, r)
            if x and t != '!': f.put(f'return {x};')
        except (Left, KeyError, TypeError, IndexError, ValueError) as x: left.append((n, str(x) if isinstance(x, Left) else f'{type(x).__name__} {x}')); f.out = ['return -77777;' if r == 'i32' else '__builtin_trap();']
        bodies.append(f'{"static " if how == "own" else ""}{"void" if r in (UNIT, "!") else c.t(r)} R_{n}({", ".join(args) or "void"}) {{\n' + '\n'.join(f.out) + '\n}')
    for t in c.later: c.t(t)
    return '\n'.join(c.out + decls + bodies + ['__attribute__((constructor)) static void R_statics_(void) {'] + init.out + ['}', '']), left


if __name__ == '__main__':
    text, left = unit(open(sys.argv[1], encoding='utf-8').read()); open(sys.argv[2], 'w', encoding='utf-8').write(text)
    for n, w in left: print(f'left {n}: {w}')
