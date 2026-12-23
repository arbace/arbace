# made by test/core/diff/managed/gen.py: seeds 5 to 176
from functools import reduce
class E1(Exception):
  def __init__(self, v): self.v = v
class E2(Exception):
  def __init__(self, v): self.v = v
class Fuel(BaseException): pass
class VA:
  def __init__(self, x): self.x = x
class VB:
  def __init__(self, x, s): self.x = x; self.s = s
class VN:
  def __init__(self, l, r): self.l = l; self.r = r
fuel = lines = 0
nan = float("nan")
inf = float("inf")
def tick():
  global fuel
  fuel -= 1
  if fuel < 0: raise Fuel
def show(x):
  if isinstance(x, VA): return "(A " + show(x.x) + ")"
  if isinstance(x, VB): return "(B " + show(x.x) + " " + repr(x.s) + ")"
  if isinstance(x, VN): return "(N " + show(x.l) + " " + show(x.r) + ")"
  return repr(x)
def out(id, x):
  global lines
  lines += 1
  if lines < 120: print(id, show(x))
def cut_i(x): return x if -10**30 < x < 10**30 else x % 2305843009213693951
def cut_l(l): return l[:9]
def cut_s(s): return s[:24]
def cut_v(v, n=4):
  if isinstance(v, VN): return VN(cut_v(v.l, n - 1), cut_v(v.r, n - 1)) if n else VA(0)
  return VB(v.x, v.s[:24]) if isinstance(v, VB) else v
def ftoi(x): return int(x) if -1e25 < x < 1e25 else 0
def fsqrt(x): return x ** 0.5 if x >= 0 else nan
def fold(f, i, l):
  for x in l: i = f(i, x)
  return i
def vmatch(v, a, b, n):
  if isinstance(v, VA): return a(v.x)
  if isinstance(v, VB): return b(v.x, v.s)
  return n(v.l, v.r)
def caught(e): return type(e).__name__ + (" " + repr(e.v) if isinstance(e, (E1, E2)) else "")
def program(id, f):
  global fuel, lines
  fuel = 3000; lines = 0
  try:
    f()
    print(id, "end")
  except BaseException as e: print(id, "ended", caught(e))
def p5():
  v1 = 0
  v2 = (-1.5)
  v3 = v1
  def f4(p5, p6, p7):
    v8 = cut_i((len(([1] * 5)) * (p6 + v1)))
    v14 = vmatch(VA((v1 // 3)), lambda m9: (v3 // 1), lambda m10, m11: (p7 - 100), lambda m12, m13: v8)
    v14 = cut_i(reduce(lambda a16, x15: ((1 + v1) - v14), vmatch(VN(VB(p5, '0'), VN(VA(100), VA(5))), lambda m17: ([256, 255, 9223372036854775808, (-257)] if True else [100, (-3), (-3), 100]), lambda m18, m19: list(map(lambda x22: m18, [5, 100, 18446744073709551614, 7])), lambda m20, m21: [255, 255, (-7)]), ((lambda x23: v3)(p7) + (v8 if False else v8))))
    return (max(p5, 7) - ftoi(v2))
  def f24(n25):
    tick()
    if (n25 <= 0):
      return (1e308 / v2)
    v26 = f24((n25 - 2))
    v26 = (abs(float(v3)) * ((v26 - v26) * (3.0 / v2)))
    i27 = -1
    while i27 < 2:
      i27 += 1
      tick()
      v28 = ('Zz9' == '')
    return f24((n25 - 1))
  def f29(p30, p31):
    nonlocal v1, v2, v3
    if ((v3 == (-2)) or True):
      raise E1(cut_i((v3 << 2)))
    v32 = (fsqrt(v2) != (-v2))
    try:
      v3 = ((v1 >> 61) | vmatch(VA(1073741822), lambda m33: p30, lambda m34, m35: m34, lambda m36, m37: v3))
      for i38 in range(5):
        tick()
        v2 = v2
        v39 = i38
        v40 = 'a'
        if (((-4611686018427387904) != i38) and v32):
          return (v2 if v32 else v2)
      try:
        v41 = 'Zz9'
      finally:
        v1 = 2
    except (E1, E2, ZeroDivisionError, IndexError, OverflowError, ValueError):
      v43 = [(-1073741825), v3, (v1 ^ v1)]
    return v2
  def f44():
    nonlocal v1, v2, v3
    try:
      try:
        v2 = (2.5 * 1e-7)
      except E2 as xe46:
        e46 = xe46.v
        if (e46 == e46):
          raise E1(f4(v1, v3, v1))
        v1 = ((-9007199254740994) - v1)
      for i47 in range(4):
        tick()
        out(5, reduce(lambda a49, x48: v3, [(-2147483648), 255, (-258)], i47))
        v50 = [2147483646]
        v52 = (lambda x51: v1)
      v1 = cut_i(((v1 if (v1 > 5) else (-2147483649)) * reduce(lambda a54, x53: x53, [0, 10, 7, 1152921504606846974], v1)))
    except E1 as xe55:
      e55 = xe55.v
      v3 = (lambda x56: (v3 + 3))((v1 >> 1))
    try:
      for i57 in range(5):
        tick()
        v2 = fsqrt((-inf))
      try:
        v2 = (v2 / v2)
        v1 = len([(-7), (-1), 2147483649, 256])
      finally:
        v58 = 0.0
      if (not ((v3 == v3) and (v1 <= (-1)))):
        v59 = v3
        v1 = (v3 - v59)
        out(5, (lambda x60: v59)((10 // (-1))))
      else:
        out(5, (len('Zz9') if (1e308 < v2) else v1))
        out(5, ((v1 - 5) if ((v1 > v1) or ((-9007199254740994) < 1)) else (v3 * (-1073741826))))
        v61 = '0'
      if (v1 <= v3):
        return (v2 * 123456789012345680.0)
    finally:
      v62 = [][::-1]
    return ((v2 * v2) * (0.5 * v2))
  try:
    def f(x63):
      for i64 in range(3):
        try:
          try:
            if i64 == 1: raise E1(x63)
            try:
              if ((x63 > i64) and True):
                raise E2(str(x63))
              v65 = i64
              v3 = cut_i(vmatch(VN(VA(100), VA((-9223372036854775808))), lambda m66: 0, lambda m67, m68: 2, lambda m69, m70: v1))
              v3 = cut_i(((-1) * v1))
            finally:
              v3 = (v3 // (-3))
              def k71(x72):
                nonlocal v3
                v73 = VA((-2))
                v3 = 1152921504606846977
                return ([x72] * 2)[0]
          except E1 as e:
            raise KeyError(i64) from e
          else: out(5, 'else')
        except LookupError as e:
          out(5, (repr(e), type(e.__cause__).__name__, type(e.__context__).__name__, e.__suppress_context__))
          break
        finally:
          try:
            v74 = (v2 < v2)
          except E1 as e: out(5, e.v)
          x63 += 1
      try: e
      except NameError as n: out(5, type(n).__name__)
      return x63
    out(5, f(((v1 & v3) & (v3 + 2147483646))))
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    class M(type):
      def __prepare__(n, b, **k): out(5, ('prep', n, sorted(k))); return {'z': 1}
      def __new__(m, n, b, d, **k):
        d['w'] = ([v1] * 5)[0]
        return super().__new__(m, n, b, d)
      def __init__(c, n, b, d, **k): super().__init__(n, b, d); c.k = k.get('k', 0)
      def __call__(c, *a):
        o = super().__call__(*a)
        o.t = len(a)
        return o
      def __len__(c): return 7
      def __getattr__(c, a): return a * 2
      @property
      def p(c): return c.w
    class A(metaclass=M, k=3):
      y = z + 1
      def __init__(self, *a): self.a = a
    class B(A):
      z = 9
    b = B((-reduce(lambda a76, x75: v1, [3, 1073741824, 1, 2], v3)), 2)
    out(5, (A.y, A.z, B.z, A.w == B.w, A.k, B.k, b.t, b.a, len(B), B.qq, B.p == B.w, type(B).__name__, isinstance(b, A), hasattr(b, 'p'), [c.__name__ for c in B.__mro__]))
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    def g():
      for i77 in range(5):
        if i77 == 3: return
        yield i77
    r = []
    try:
      for v in g(): r.append(v)
    except Exception as e: out(5, (type(e).__name__, type(e.__cause__).__name__))
    out(5, r)
    c = (lambda: (yield 3))()
    out(5, (next(c), c.gi_frame is None, next(c, None), c.gi_frame is None))
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    class W:
      def __init__(self, v): self.v = v
      def __await__(self):
        r = yield self.v
        return r * 2
    class C:
      async def __aenter__(self): return await W('en')
      async def __aexit__(self, t, v, tb):
        await W(('ex', t and t.__name__))
        return False
    class I:
      def __init__(self, n): self.n = n
      def __aiter__(self): return self
      async def __anext__(self):
        if self.n == 0: raise StopAsyncIteration
        self.n -= 1
        return await W(self.n)
    async def ag(a78):
      try:
        yield a78
        yield await W((-([v1] * 2)[9]))
      finally:
        out(5, 'agf')
    async def main(x79):
      async with C() as c:
        out(5, c)
        if ((not False) and (((-3) != v3) if (v3 != v1) else (v3 > v1))): raise E1(x79)
        async for i80 in I(3):
          if i80 == 0: break
          for i81 in range(4):
            tick()
            v82 = v3
            v1 = (lambda x83: v1)(v82)
            out(5, (-vmatch(VB(v82, 'xyz'), lambda m84: m84, lambda m85, m86: i81, lambda m87, m88: v82)))
            v89 = VA(9223372036854775810)
        else: out(5, 'else')
      r = [v + 1 async for v in ag(x79)]
      return (r, [await W(k) for k in (1, 2)])
    co = main(([7] * 3)[0])
    v, k = None, 0
    try:
      while k < 20:
        v = co.send(v)
        out(5, v)
        k += 1
        v = k
    except StopIteration as e: out(5, e.value)
    except E1 as e: out(5, ('e1', e.v))
    finally: co.close()
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    a90, f91, s92 = (len(([v3] * 2)) ^ 4611686018427387904), ((0.0 if (v3 == v1) else (-inf)) if (v2 == v2) else fsqrt(v2)), (('' + 'xyz') + ('q"uo\\te' + 'q"uo\\te'))
    out(5, f'{a90:,}|{a90:_x}|{a90:#b}|{a90:>+30}|{f91:10.3e}|{f91:.4g}|{f91!r:>12}|{s92!r:^20}|{a90 = }|{f91:{12}.{3}f}|{"n" f"{a90}"}|{{}}')
    out(5, ('%5d|%-8s|%x|%.2f|%%|%c|%r|%+.1e' % (a90 % 1000, 'ab', abs(a90), 2.675, 65, s92, 12345.678), '{0}{1!r}{0:>4}{k[1]}'.format(1, 'z', k=[5, 6]), format(True, 'd'), format(0.1 + 0.2, '.17g'), repr(1e16), repr(1e-5), repr(123456789012345680.0)))
    out(5, (s92.join('abc'), s92.replace('a', 'bb', 1), s92.partition('a'), s92.title(), s92.strip('az'), s92.ljust(5, '*'), s92.zfill(4), s92.isalpha(), s92.encode(), 'aXbX'.rsplit('X', 1), 'a\tb'.expandtabs(4), 'ß'.upper(), 'abc' < 'abd' < 'b', '\u00e9' == 'é', ascii('é'), 'a,b,,c'.split(','), ' a  b '.split(), 'x\ny\r\nz'.splitlines(), s92.startswith(('a', 'x')), 'abcabc'.count('bc'), s92.translate({97: 'Q', 120: None})))
    out(5, 'abc'.index(s92))
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    out(5, v1)
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    out(5, v2)
  except BaseException as x:
    out(5, 'caught ' + caught(x))
  try:
    out(5, v3)
  except BaseException as x:
    out(5, 'caught ' + caught(x))
program(5, p5)

def p9():
  v1 = 'tab\tnl\n'
  v2 = 7
  v3 = [4611686018427387903, 100, 2, (-1)]
  def f4(p5, p6, p7):
    v8 = str((p6 // (-3)))
    return (vmatch(VN(VA(100), VA((-3))), lambda m9: (-0.0), lambda m10, m11: (-inf), lambda m12, m13: 4611686018427387904.0) < float(v2))
  try:
    a14, f15, s16 = ((-v2) & (lambda x17: (-2))((-9223372036854775806))), ((-(-0.0)) * (0.5 * (-1.5))), ((v1 + v1) + ('q"uo\\te' + v1))
    out(9, f'{a14:,}|{a14:_x}|{a14:#b}|{a14:>+30}|{f15:10.3e}|{f15:.4g}|{f15!r:>12}|{s16!r:^20}|{a14 = }|{f15:{12}.{3}f}|{"n" f"{a14}"}|{{}}')
    out(9, ('%5d|%-8s|%x|%.2f|%%|%c|%r|%+.1e' % (a14 % 1000, 'ab', abs(a14), 2.675, 65, s16, 12345.678), '{0}{1!r}{0:>4}{k[1]}'.format(1, 'z', k=[5, 6]), format(True, 'd'), format(0.1 + 0.2, '.17g'), repr(1e16), repr(1e-5), repr(123456789012345680.0)))
    out(9, (s16.join('abc'), s16.replace('a', 'bb', 1), s16.partition('a'), s16.title(), s16.strip('az'), s16.ljust(5, '*'), s16.zfill(4), s16.isalpha(), s16.encode(), 'aXbX'.rsplit('X', 1), 'a\tb'.expandtabs(4), 'ß'.upper(), 'abc' < 'abd' < 'b', '\u00e9' == 'é', ascii('é'), 'a,b,,c'.split(','), ' a  b '.split(), 'x\ny\r\nz'.splitlines(), s16.startswith(('a', 'x')), 'abcabc'.count('bc'), s16.translate({97: 'Q', 120: None})))
    out(9, 'abc'.index(s16))
  except BaseException as x:
    out(9, 'caught ' + caught(x))
  try:
    def f(n18):
      es = [E1(n18), ValueError('v'), ExceptionGroup('in', [KeyError(1), E1(2)])]
      try:
        raise ExceptionGroup('g', es[:1])
      except* E1 as g:
        out(9, ('e1', len(g.exceptions), type(g.exceptions[-1]).__name__))
        if (n18 <= v2):
          raise E1(v2)
      except* (ValueError, KeyError) as g: out(9, ('vk', len(g.exceptions)))
      else: out(9, 'else')
      finally: out(9, 'fin')
      return ([v2] * 3)[0]
    out(9, f((5 + (v2 % v2))))
    try:
      try: raise E1(1)
      except* E1: raise E2('new')
    except BaseException as e: out(9, (type(e).__name__, str(e)[:40], type(getattr(e, 'exceptions', [e])[0]).__name__))
    try:
      try: raise ExceptionGroup('z', [E1(5), TypeError()])
      except* TypeError: pass
    except ExceptionGroup as e: out(9, (e.message, len(e.exceptions), e.exceptions[0].v, e.split(E1)[1]))
  except BaseException as x:
    out(9, 'caught ' + caught(x))
  try:
    try:
      v2 = ftoi(abs(((-0.0) - 3.0)))
      if ((nan / 2.5) == ((-0.0) * 9007199254740993.0)):
        v19 = ((v2 > v2) if (4611686018427387904 < v2) else (v2 == v2))
        if v19:
          raise E2((v1 + v1))
        try:
          out(9, (v2 // (18446744073709551615 - v2)))
          if (v2 != v2):
            raise E2(vmatch((VA((-1073741825)) if v19 else VA(255)), lambda m20: v1, lambda m21, m22: v1, lambda m23, m24: 'tab\tnl\n'))
        finally:
          out(9, VN(VA(10), VA((-1152921504606846974))))
          v25 = v2
      else:
        out(9, v2)
        v26 = ([(4611686018427387905 % v2)] * 4)
        try:
          v27 = (-0.0)
          v28 = v2
          v29 = v28
        except E1 as xe30:
          e30 = xe30.v
          out(9, (v1 + v1))
    finally:
      v3 = [(lambda x32: x31)(2) for x31 in [1][::-1]]
  except BaseException as x:
    out(9, 'caught ' + caught(x))
  try:
    def f(n33):
      es = [E1(n33), ValueError('v'), ExceptionGroup('in', [KeyError(1), E1(2)])]
      try:
        raise ExceptionGroup('g', es[:2])
      except* E1 as g:
        out(9, ('e1', len(g.exceptions), type(g.exceptions[-1]).__name__))
        nonlocal v1
        v1 = cut_s(((v1 + v1) + (v1 + v1)))
      except* (ValueError, KeyError) as g: out(9, ('vk', len(g.exceptions)))
      else: out(9, 'else')
      finally: out(9, 'fin')
      return ((lambda x34: x34)((-7)) % (-1))
    out(9, f(((-5) + (v2 if (v2 > v2) else (-1)))))
    try:
      try: raise E1(1)
      except* E1: raise E2('new')
    except BaseException as e: out(9, (type(e).__name__, str(e)[:40], type(getattr(e, 'exceptions', [e])[0]).__name__))
    try:
      try: raise ExceptionGroup('z', [E1(5), TypeError()])
      except* TypeError: pass
    except ExceptionGroup as e: out(9, (e.message, len(e.exceptions), e.exceptions[0].v, e.split(E1)[1]))
  except BaseException as x:
    out(9, 'caught ' + caught(x))
  try:
    out(9, v1)
  except BaseException as x:
    out(9, 'caught ' + caught(x))
  try:
    out(9, v2)
  except BaseException as x:
    out(9, 'caught ' + caught(x))
  try:
    out(9, v3)
  except BaseException as x:
    out(9, 'caught ' + caught(x))
program(9, p9)

v1_39 = 'a'
def f2_39(n3):
  tick()
  if (n3 <= 0):
    return (0.5 - 0.5)
  out(39, ([n3] * 5)[0])
  return ((1e21 * 1e-7) + f2_39((n3 - 1)))
def p39():
  global v1_39
  try:
    def g(x5):
      y6 = 0
      while True:
        try:
          x5 = yield (x5, y6)
          if (y6 != (-1)):
            continue
        except E1 as e:
          y6 = e.v
          if y6 > 3: return y6
        except GeneratorExit:
          out(39, 'ge')
          raise
        finally:
          y6 += 1
    it = g((fold(lambda a8, x7: a8, 3, [100, (-257), 257, (-3)]) * (2 - 5)))
    try:
      out(39, next(it))
      for v in (([(-1)] * 5)[9], 5):
        out(39, it.send(v))
      out(39, it.throw(E1(1)))
      try: it.close()
      except RuntimeError as e: out(39, str(e))
      out(39, next(it, 'over'))
    finally:
      try: it.close()
      except RuntimeError: pass
  except BaseException as x:
    out(39, 'caught ' + caught(x))
  try:
    out(39, f2_39(1))
  except BaseException as x:
    out(39, 'caught ' + caught(x))
  try:
    out(39, f2_39(1))
  except BaseException as x:
    out(39, 'caught ' + caught(x))
  try:
    a9 = list(range(10))
    i10, j11 = max(((-2) if ((-9007199254740992) <= (-7)) else 7), fold(lambda a14, x13: a14, 9223372036854775810, [])) % 13 - 6, ((-7) - reduce(lambda a16, x15: a16, [], 9007199254740991)) % 13 - 6
    for k in (-3, 2, None):
      out(39, (a9[i10:j11:k], tuple(a9)[:j11:k], 'abcdefghij'[i10::k], b'abcdefghij'[i10:j11:k], range(20)[i10:j11:k], slice(i10, j11, k).indices(10)))
    b12 = a9[:]
    try:
      b12[i10::-2] = [5, 258, 0]
    except ValueError as e: out(39, str(e))
    out(39, b12)
    del b12[::3]
    out(39, b12)
    b12[i10:j11] = [77, 78]
    b12[2:2] = 'xy'
    b12[-1:] = []
    out(39, b12)
    try: a9[::0]
    except ValueError as e: out(39, str(e))
    class S:
      def __getitem__(self, k): return k
    out(39, (S()[1:2, ..., ::3], S()[i10], S()[:]))
    m = bytearray(b'abcdef')
    m[1::2] = b'XYZ'
    out(39, m)
  except BaseException as x:
    out(39, 'caught ' + caught(x))
  try:
    v1_39 = v1_39
  except BaseException as x:
    out(39, 'caught ' + caught(x))
  try:
    class A:
      def f(self, n): return ['A', n]
      def __init__(self, **k): self.k = sorted(k)
    class B(A):
      def f(self, n): return ['B'] + super().f(n + 1)
      def __init__(self, b=1, **k): super().__init__(**k); self.b = b
    class C(A):
      def f(self, n): return ['C'] + super().f((vmatch(VA((-7)), lambda m17: m17, lambda m18, m19: n, lambda m20, m21: n) + (n // n)))
      def __init__(self, c=2, **k): super().__init__(**k); self.c = c
    class D(B, C):
      def f(self, n):
        g = lambda: super(D, self).f(n)
        return ['D', __class__.__name__] + g()
    d = D(b=(-9223372036854775809), c=5)
    out(39, (d.f(0), super(B, d).f(9), d.b, d.c, d.k, [c.__name__ for c in D.__mro__]))
    class F(int):
      def __add__(self, o): return F(int(self) - int(o))
      __radd__ = __add__
      def __repr__(self): return 'F' + str(int(self))
      def __hash__(self): return 1
      def __lt__(self, o): return int(self) > int(o)
      def __bool__(self): return False
      def __index__(self): return 2
    x = F(vmatch(VN(VA((-1)), VN(VA((-257)), VA((-2147483650)))), lambda m22: m22, lambda m23, m24: (1152921504606846976 if ((-3) > m23) else (-2)), lambda m25, m26: 0))
    out(39, (x + 1, 1 + x, x * 2, x < 3, 3 < x, sorted([x, F(3), F(8)]), x or 'or', [5, 6, 7][x] if x < F(-9) else 0, {x: 1}.get(int(x))))
    try: class_bad = type('Z', (A, B), {})
    except TypeError as e: out(39, 'mro')
  except BaseException as x:
    out(39, 'caught ' + caught(x))
  try:
    out(39, v1_39)
  except BaseException as x:
    out(39, 'caught ' + caught(x))
program(39, p39)

v1_96 = (-7)
v2_96 = 'q"uo\\te'
v3_96 = []
def f4_96(n6, p7, p8, p9):
  if (n6 <= 0):
    return p7
  if ((v2_96 if (p7 > n6) else v2_96) == (v2_96 if (n6 == p7) else 'tab\tnl\n')):
    return f4_96((n6 - 1), cut_i(((p7 * 3) if (not (v1_96 > v1_96)) else len(([p7] * 4)))), ((123456789012345680.0 * (-inf)) / (1e-7 / 3.0)), ((p8 / p8) / (p8 + p9)))
  return g5_96((n6 - 1), cut_i((((-7) ^ n6) if (n6 == p7) else (v1_96 * 2))), float(vmatch(VB(p7, v2_96), lambda m10: 4611686018427387906, lambda m11, m12: (-258), lambda m13, m14: 0)), (float(p7) * (p8 - p8)))
def g5_96(n15, p16, p17, p18):
  if (n15 <= 0):
    return p16
  if ((n15 // p16) > ([v1_96] * 3)[5]):
    return g5_96((n15 - 1), cut_i(((lambda x19: p16)(1073741825) * 3)), (vmatch(VB(p16, '0'), lambda m22: p18, lambda m23, m24: inf, lambda m25, m26: p18) * (p17 * p17)), abs((-p18)))
  return f4_96((n15 - 1), min(((-1152921504606846976) - 100), (lambda x27: v1_96)(n15)), ((p17 * p18) / (0.5 * 1e-7)), (-(0.1 / p18)))
def p96():
  try:
    out(96, f4_96(150, cut_i((v1_96 * (-9223372036854775806))), (1e-7 / inf), (2.5 + 123456789012345680.0)))
  except BaseException as x:
    out(96, 'caught ' + caught(x))
  try:
    class ND:
      def __get__(self, i, o): return ('nd', i is None, o.__name__)
    class DD:
      def __get__(self, i, o=None): return ('dd', i is None)
      def __set__(self, i, v):
        if v == 3: raise AttributeError('no')
        i.__dict__['got'] = v
      def __delete__(self, i): out(96, 'del')
    class A:
      n = ND(); d = DD()
      __slots__ = ('s', '__dict__')
      @classmethod
      def c(cls, a28): return (cls.__name__, (v1_96 if (v1_96 <= a28) else 255))
      @staticmethod
      def st(a28, *b): return (a28, b)
      @property
      def p(self): return self.got
      @p.deleter
      def p(self): del self.got
    class B(A): pass
    o = B()
    o.__dict__['n'] = 5
    o.__dict__['d'] = 6
    o.d = vmatch(VA(2147483649), lambda m29: (258 + m29), lambda m30, m31: (v1_96 * v1_96), lambda m32, m33: 2)
    out(96, (o.n, B.n, o.d, B.d, o.got, o.c(1), B.c(2), o.st(1, 2), o.p))
    del o.d, o.p
    for f in (lambda: o.p, lambda: o.s, lambda: setattr(o, 'd', 3), lambda: setattr(o, 'p', 1), lambda: o.zz):
      try: out(96, f())
      except AttributeError as e: out(96, 'AE')
    o.s = 1
    out(96, (o.s, sorted(o.__dict__), A.st.__name__, o.c.__self__ is B))
  except BaseException as x:
    out(96, 'caught ' + caught(x))
  try:
    log = []
    def t(k, v=0):
      log.append(k)
      return v
    class L:
      def __init__(self, n): self.n = n
      def __getitem__(self, k): log.append(('get', self.n, k)); return ((v1_96 - v1_96) & (v1_96 + v1_96))
      def __setitem__(self, k, v): log.append(('set', self.n, k, v))
      def __setattr__(self, k, v): log.append(k); object.__setattr__(self, k, v)
      def __contains__(self, k): log.append('in'); return k == 2
    a, b = L('a'), L('b')
    a[t(1, 'i')] += t(2, 5)
    a[t(3)], b[t(4)] = t(5, 6), t(6, 7)
    a[0] = b[1] = a.q = t(7, 8)
    x = t('l', 1) < t('m', 0) < t('n', 2)
    y = {t('k1', 1): t('v1'), t('k2', 1): t('v2', 3)}
    z = t('f', max)(t('a1', 1), *t('a2', [2]), key=t('a3', None))
    w = 2 in a and 3 not in b
    u = [t(('c', i)) for i in range(2) if t(('i', i), True)]
    def d(f): log.append('dec'); return f
    @t('d1', d)
    @t('d2', d)
    def h(p=t('dp', 4)) -> t('ann'): return p
    out(96, log)
    out(96, (x, y, z, w, h()))
    assert t('as', (v1_96 > f4_96(7, 9223372036854775810, 1e-7, (-1.5)))), t('msg', 'm')
  except BaseException as x:
    out(96, 'caught ' + caught(x))
  try:
    def inner(n34):
      try:
        x35 = yield n34
        out(96, ('in', x35))
        yield (lambda x36: cut_i((v1_96 * 5)))((x35 * x35))
      except E1 as e:
        out(96, ('caught', e.v))
        return e.v * 2
      finally:
        out(96, 'fin')
      return 5
    def outer():
      r = yield from inner(((v1_96 - v1_96) + fold(lambda a38, x37: 7, v1_96, v3_96)))
      s = yield from [r, 1]
      t = yield from ()
      return (r, s, t)
    o = outer()
    next(o)
    try:
      out(96, o.throw(E2, E2('q')))
      while True: out(96, next(o))
    except StopIteration as e: out(96, e.value)
    except E2 as e: out(96, e.v)
    out(96, list(o))
    try: o.throw(ValueError('late'))
    except ValueError as e: out(96, str(e))
  except BaseException as x:
    out(96, 'caught ' + caught(x))
  try:
    out(96, v1_96)
  except BaseException as x:
    out(96, 'caught ' + caught(x))
  try:
    out(96, v2_96)
  except BaseException as x:
    out(96, 'caught ' + caught(x))
  try:
    out(96, v3_96)
  except BaseException as x:
    out(96, 'caught ' + caught(x))
program(96, p96)

v1_176 = (-258)
def f2_176(p3):
  global v1_176
  v1_176 = cut_i((-(lambda x4: (v1_176 | x4))(((-18446744073709551618) * p3))))
  return cut_l(([ftoi(1e21)] + [p3, *[]]))
def p176():
  try:
    d5 = {k: fold(lambda a7, x6: vmatch(VA(255), lambda m8: m8, lambda m9, m10: x6, lambda m11, m12: a7), (0 | v1_176), ([(-9223372036854775809)] + [7])) for k in [x13 for x13 in [0, *[257, 9223372036854775808, 0]] if (v1_176 <= 4611686018427387904)]}
    d5['a'] = d5.pop(1, 'none')
    d5 |= {2: 'two', True: 't', 1.0: 'f'}
    out(176, d5)
    out(176, (list(d5.items())[-2:], d5.get(9), d5.setdefault('q', []), list(reversed(d5))[:3], d5.keys() & {1, 2, 'a'} == {1, 2, 'a'}, 1 in d5, len(d5)))
    try:
      for k in d5: d5[str(k) + 'z'] = 1
    except RuntimeError as e: out(176, str(e))
    s = set(([0, 4611686018427387902] + [v1_176 for x14 in []]))
    out(176, (sorted(s | {3}), sorted(s & {1, 2, 3}), sorted(s ^ {1, 2}), s <= s | {5}, s.isdisjoint({99}), frozenset(s) == s, len(s)))
    out(176, ({**d5, 'a': 1} == d5, [*s] == list(s), dict(zip('ab', range(5))), dict.fromkeys('aba', 0), {(1, 2): 3}[1, 2]))
    out(176, d5.popitem())
    d5.missing
    
  except BaseException as x:
    out(176, 'caught ' + caught(x))
  try:
    log = []
    def t(k, v=0):
      log.append(k)
      return v
    class L:
      def __init__(self, n): self.n = n
      def __getitem__(self, k): log.append(('get', self.n, k)); return ([v1_176] * 4)[9]
      def __setitem__(self, k, v): log.append(('set', self.n, k, v))
      def __setattr__(self, k, v): log.append(k); object.__setattr__(self, k, v)
      def __contains__(self, k): log.append('in'); return k == 2
    a, b = L('a'), L('b')
    a[t(1, 'i')] += t(2, 5)
    a[t(3)], b[t(4)] = t(5, 6), t(6, 7)
    a[0] = b[1] = a.q = t(7, 8)
    x = t('l', 1) < t('m', 0) < t('n', 2)
    y = {t('k1', 1): t('v1'), t('k2', 1): t('v2', 3)}
    z = t('f', max)(t('a1', 1), *t('a2', [2]), key=t('a3', None))
    w = 2 in a and 3 not in b
    u = [t(('c', i)) for i in range(2) if t(('i', i), True)]
    def d(f): log.append('dec'); return f
    @t('d1', d)
    @t('d2', d)
    def h(p=t('dp', 4)) -> t('ann'): return p
    out(176, log)
    out(176, (x, y, z, w, h()))
    assert t('as', ((lambda x15: v1_176)(v1_176) < (v1_176 - (-2)))), t('msg', 'm')
  except BaseException as x:
    out(176, 'caught ' + caught(x))
  try:
    a16, b17 = (v1_176 if ((9007199254740994 <= v1_176) and (v1_176 == v1_176)) else len([10, (-1)])), v1_176
    n = b17 % 131
    out(176, (a16 >> n, -a16 >> n, (a16 << n) + 1, -(a16 << n) >> (n + 1), ~a16 >> 1, a16 & -b17, a16 | ~b17, a16 ^ (-1 << n), (a16 << 64) & ((1 << 70) - 1), -a16 & 0xffffffff))
    try: out(176, a16 >> b17 if b17 < 500 else 'big')
    except ValueError as e: out(176, str(e))
    out(176, (abs(a16).to_bytes(20, 'big').hex(), int.from_bytes(b'\xff\x01\x80', 'little', signed=True), (-a16).bit_length(), a16.bit_count(), pow(3, -5, 1000003), int('-0b101', 0), int('zz', 36), a16.as_integer_ratio(), (-7) ** 3, 7 ** -2, True + True, a16.__rsub__(1)))
    out(176, (10 ** 40 // 3 ** 20, -10 ** 40 % 7 ** 21, divmod(-10 ** 30, 10 ** 15 + 1), 10 ** 25 / 10 ** 24, float(10 ** 22), 2 ** 200 > 1e60, 10 ** 16 == 1e16, 10 ** 23 == 1e23, round(12345678901234567890, -5), round(2.5), round(-0.5), round(2.675, 2), int(-3.99), hash(2 ** 61 - 1), hash(-1), str(3 ** 200)[-9:]))
    out(176, 1 << 10000 > a16 ** 3)
  except BaseException as x:
    out(176, 'caught ' + caught(x))
  try:
    class R:
      subs = []
      def __init_subclass__(cls, /, tag=None, **kw):
        super().__init_subclass__(**kw)
        R.subs.append((cls.__name__, tag))
    class D:
      def __set_name__(self, o, n): self.n = n; out(176, (o.__name__, n))
      def __get__(self, i, o): return self if i is None else i.__dict__.get(self.n, ((lambda x18: x18)(v1_176) - (v1_176 >> 31)))
      def __set__(self, i, v): i.__dict__[self.n] = v
    class P(R, tag=(('0' + 'Zz9') + ('' + 'xyz'))):
      a = D(); b = D()
    class Q(P): pass
    q = Q()
    q.a = (v1_176 + (v1_176 + (-3)))
    out(176, (R.subs, q.a, q.b, Q.a is P.a, sorted(q.__dict__)))
  except BaseException as x:
    out(176, 'caught ' + caught(x))
  try:
    x = 'g'
    class A:
      x = 'c'
      y = [x for _ in range(2)]
      z = (lambda: x)()
      def f(self): return x
    def o(n19):
      x = n19
      class B:
        y = x
        def g(self): return x
      def h():
        nonlocal x
        x = ([v1_176] * 4)[0]
        return [(lambda k=x: (k, x, i))() for i in range(2)]
      r = h()
      return (B.y, B().g(), r, x)
    out(176, (A.y, A.z, A().f(), o(fold(lambda a22, x21: vmatch(VN(VA((-254)), VA(2)), lambda m23: x21, lambda m24, m25: v1_176, lambda m26, m27: x21), v1_176, ([v1_176] + [(-7), (-1), 1073741822])))))
    fs = [lambda i=i: (i, j) for i in range(2) for j in range(3)]
    out(176, [f() for f in fs])
    def p(a, /, b, *, c=3, **k): return (a, b, c, k)
    out(176, p(1, 2, a=5))
    for c20 in (lambda: p(1), lambda: p(1, 2, 3), lambda: p(a=1, b=2), lambda: p(1, 2, b=3)):
      try: c20()
      except TypeError as e: out(176, str(e))
    (m, [n, *q]), r = [2, [3]], None
    out(176, (m, n, q, r))
    try: a, b = [2, (-3), 100, 0]
    except ValueError as e: out(176, str(e))
  except BaseException as x:
    out(176, 'caught ' + caught(x))
  try:
    class P:
      __match_args__ = ('x', 'y')
      def __init__(self, x, y): self.x, self.y = x, y
    def f(o):
      match o:
        case P(a28, P(_, b29)) if ((7 if (v1_176 < v1_176) else (-1)) != (b29 & v1_176)): return ('pp', a28, b29)
        case P(x=0) | P(y=0): return 'zero'
        case P(a28): return ('p', ([a28] * 3)[0])
        case (1 | 2 as n, *_, {'k': [a28, _], **r}): return (n, a28, r)
        case {'t': str(s), 'u': None}: return s
        case [[], [a28]] | [[a28], []]: return a28
        case float(x) if x != x: return 'nan'
        case bool() | None: return 'b'
        case -5 | 'x' | 2.5: return 'lit'
        case int() | float(): return 'num'
        case (): return 'empty'
        case _: return type(o).__name__
    out(176, [f(o) for o in (P(((lambda x30: v1_176)(v1_176) if (1e-7 < (-1.5)) else (lambda x31: 1)((-2))), P(1, v1_176)), P(0, 1), P(3, 0), P((-((-9007199254740993) - v1_176)), 4), [1, 5, {'k': [5, 2], 'z': 3}], (2, {'k': (1, 2)}), {'t': 'q', 'u': None, 'v': 1}, [[], [4]], [[5], ()], 1e308, True, -5, 'x', 2.5, (max(3, v1_176) + v1_176), [], (), 'ab', {1}, {'t': 1})])
  except BaseException as x:
    out(176, 'caught ' + caught(x))
  try:
    out(176, v1_176)
  except BaseException as x:
    out(176, 'caught ' + caught(x))
program(176, p176)
