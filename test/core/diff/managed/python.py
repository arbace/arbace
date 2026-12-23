# made by test/core/diff/managed/gen.py: seeds 18 to 421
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
v1_18 = 10
def f2_18(p3):
  global v1_18
  v4 = ([v1_18] * 5)
  for i5 in range(3):
    tick()
    if ((-inf) == (1e21 * (-0.0))):
      out(18, v1_18)
      v4[(v1_18 % len(v4))] = ((v1_18 + 1) + (lambda x6: x6)(2))
      v1_18 = (-7)
      out(18, (i5 * i5))
    v4[((7 - p3) % len(v4))] = p3
    try:
      if (p3 > i5):
        continue
      if (i5 == p3):
        return (i5 // 3)
    except E1 as xe7:
      e7 = xe7.v
      v4[(-1)] = (lambda x8: (e7 // (-3)))((0 + (-18446744073709551615)))
  return len(('0' if (v1_18 < p3) else 'tab\tnl\n'))
def f9_18(p10, p11):
  out(18, (vmatch(VA((-7)), lambda m12: 4611686018427387904, lambda m13, m14: 7, lambda m15, m16: 3) << 13))
  out(18, (not ((2.5 != 5e-324) if (0.5 <= 0.1) else ((7 > p10) or (v1_18 < 255)))))
  out(18, 9007199254740993)
  return vmatch(VA((v1_18 if (v1_18 <= v1_18) else (-18446744073709551615))), lambda m17: (255 if (p10 != v1_18) else p10), lambda m18, m19: (m18 % (-3)), lambda m20, m21: p10)
def f22_18(n23):
  tick()
  if (n23 <= 0):
    return ((n23 == (-1)) and (100 <= v1_18))
  v24 = f22_18((n23 - 1))
  v25 = ([v1_18] * 1)
  return ((v1_18 <= v1_18) or f22_18((n23 - 1)))
def p18():
  global v1_18
  try:
    out(18, f22_18(1))
  except BaseException as x:
    out(18, 'caught ' + caught(x))
  try:
    out(18, f2_18(f2_18(v1_18)))
  except BaseException as x:
    out(18, 'caught ' + caught(x))
  try:
    v1_18 = cut_i((((v1_18 if ((-18446744073709551618) < 10) else v1_18) + v1_18) * (reduce(lambda a27, x26: 7, [(-3), (-3)], v1_18) ^ 5)))
  except BaseException as x:
    out(18, 'caught ' + caught(x))
  try:
    out(18, v1_18)
  except BaseException as x:
    out(18, 'caught ' + caught(x))
program(18, p18)

def p138():
  v1 = (-inf)
  v2 = [2]
  v3 = v2
  def f4(n5, p6, p7):
    nonlocal v3
    tick()
    if (n5 <= 0):
      return (1 - n5)
    out(138, n5)
    for i9 in range(4):
      tick()
      if (n5 > n5):
        out(138, VN(VA(5), VA(5)))
        v10 = VA((-3))
        v3 = cut_l(([3] + v2))
        v11 = (-3)
      else:
        v12 = (-1152921504606846978)
        v13 = ([1] * 3)
        v14 = VA((-7))
      v15 = (3 == i9)
      v3 = cut_l((v2 + v2)[::-1])
    out(138, (str(7) + (('q"uo\\te' + 'q"uo\\te') + ('Zz9' + 'xyz'))))
    out(138, ([7] * 4)[0])
    return (f4((n5 - 1), (p6 - v1), (2.5 - p6)) ^ max((-2), n5))
  def f16(l17, p18):
    tick()
    return (reduce(lambda a22, x21: p18, v3, p18) if not l17 else (lambda h19, t20: f16(t20, (h19 % h19)))(l17[0], l17[1:]))
  def f23(p24, p25):
    return 'xyz'
  try:
    v2 = cut_l([x26 for x26 in (v2 + v2) if (x26 != (-1))][::-1])
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  v27 = f16([1, (-3), 1073741825, 0], (-(-2)))
  try:
    try:
      i28 = -1
      while i28 < 0:
        i28 += 1
        tick()
        v3 = v2
        out(138, ([v27] * 1)[0])
        v1 = vmatch(VA((v27 | (-1073741826))), lambda m29: (v1 + v1), lambda m30, m31: v1, lambda m32, m33: v1)
        if (((-1) <= 10) if (v27 <= 1073741825) else (100 != v27)):
          out(138, VB((-7), 'a'))
      v3 = cut_l((v2[::-1] + v3))
      v2 = v3[::-1]
    finally:
      i34 = -1
      while i34 < 2:
        i34 += 1
        tick()
        v3 = v2[::-1]
        if (v27 <= v27):
          raise E1(i34)
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  try:
    out(138, f16([(-1152921504606846978), (-1152921504606846974)], ([v27] * 2)[0]))
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  try:
    class C:
      def __init__(self, s): self.s = s
      def __enter__(self): out(138, 'enter'); return self.s
      def __exit__(self, t, v, tb):
        out(138, ('exit', t and t.__name__))
        return self.s
    for a35 in range(3):
      with C(a35 % 2 == 0) as c, C(False) as d:
        out(138, [len(v2) for x36 in ([3] + [(-4611686018427387905), 7])])
        if a35 == 1: raise E1(1)
        out(138, c)
    out(138, a35)
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  try:
    out(138, v27)
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  try:
    out(138, v1)
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  try:
    out(138, v2)
  except BaseException as x:
    out(138, 'caught ' + caught(x))
  try:
    out(138, v3)
  except BaseException as x:
    out(138, 'caught ' + caught(x))
program(138, p138)

v1_165 = 10
def f2_165(n4, p5, p6):
  if (n4 <= 0):
    return p5
  if (((9007199254740990 > n4) or False) and ((-2) <= p6)):
    return f2_165((n4 - 1), p5, ftoi(((-1.5) / 0.0)))
  return g3_165((n4 - 1), ((n4 - p5) & (p6 % 100)), cut_i(((n4 - p5) * 3)))
def g3_165(n7, p8, p9):
  if (n7 <= 0):
    return p8
  if (0.0 == abs(9007199254740993.0)):
    return f2_165((n7 - 1), ((v1_165 ^ (-3)) % (-1)), (lambda x10: (p9 | p8))(reduce(lambda a12, x11: p9, [18446744073709551616, 0], n7)))
  return f2_165((n7 - 1), ((-p8) ^ (-18446744073709551614)), (-p9))
def p165():
  global v1_165
  try:
    out(165, sum(y14 * 2 for x13 in (([v1_165] + []) if (4611686018427387904.0 != 1e308) else []) for y14 in ((([x13] * 4)[0] | 255), x13) if True))
    out(165, {x13: ftoi((inf * 0.1)) for x13 in [0 for x15 in [(-257)]][::-1]})
    out(165, any((not (not ((-3) <= x13))) for x13 in list(map(lambda x16: f2_165(0, v1_165, 254), [7, 3, 10][::-1]))))
    out(165, [(w := x13 + 1, w * 2) for x13 in range(3)])
  except BaseException as x:
    out(165, 'caught ' + caught(x))
  try:
    out(165, f2_165(7, vmatch(VB(v1_165, 'xyz'), lambda m17: m17, lambda m18, m19: v1_165, lambda m20, m21: v1_165), (0 - v1_165)))
  except BaseException as x:
    out(165, 'caught ' + caught(x))
  try:
    def f(n):
      try:
        if n == 0: int('x')
        return f(n - 1)
      except (E1, KeyError) as e:
        raise ValueError(n) from e
      except ZeroDivisionError:
        raise
      finally:
        out(165, n)
    try:
      f(3)
    except Exception as a22:
      out(165, (type(a22).__name__, str(a22), type(a22.__cause__).__name__, type(a22.__context__).__name__))
      v1_165 = ([v1_165] * 2)[0]
  except BaseException as x:
    out(165, 'caught ' + caught(x))
  try:
    def f(a23):
      v26 = [x25 for x25 in [100, 255, 255, 9223372036854775806] if (x25 != v1_165)]
      for i24 in range(3):
        try:
          try:
            if (fold(lambda a28, x27: x27, i24, []) == (i24 % 7)): return a23
            for i29 in range(5):
              tick()
              v1_165 = (i29 + (-7))
              out(165, len(([i24] * 2)))
              v30 = v1_165
          finally:
            out(165, 'inner')
            if a23 > 3: return -1
        except E1 as e:
          continue
        finally:
          a23 += 1
          pass
      else:
        return a23 * 2
      return 10
    out(165, f(fold(lambda a32, x31: ((-3) // x31), (v1_165 - v1_165), [v1_165, 1, v1_165, v1_165])))
    out(165, f(3))
  except BaseException as x:
    out(165, 'caught ' + caught(x))
  try:
    out(165, v1_165)
  except BaseException as x:
    out(165, 'caught ' + caught(x))
program(165, p165)

v1_171 = []
v2_171 = v1_171
v3_171 = 3.0
def f4_171(n5, p6):
  global v2_171, v3_171
  tick()
  if (n5 <= 0):
    return str(n5)
  v7 = f4_171((n5 - 1), p6)
  out(171, n5)
  try:
    try:
      v8 = n5
      out(171, 5e-324)
      if (True and True):
        return v7
      out(171, [])
    except E2 as xe9:
      e9 = xe9.v
      v10 = v2_171
    v11 = (n5 + 1073741823)
    v2_171 = v2_171
    v3_171 = vmatch(VA(255), lambda m12: v3_171, lambda m13, m14: (v3_171 * v3_171), lambda m15, m16: v3_171)
  finally:
    for i17 in range(1):
      tick()
      v18 = 3
      def k19(x20):
        out(171, v18)
        return ([i17] * 3)[0]
      v21 = v7
    return '0'
  return cut_s((f4_171((n5 - 2), p6) + (v7 + v7)))
def f22_171(l23, p24):
  tick()
  return ((p24 + p24) if not l23 else (lambda h25, t26: (f22_171(t26, (-(-1))) - (h25 % 7)))(l23[0], l23[1:]))
def f27_171(l28, p29):
  tick()
  return (max(p29, p29) if not l28 else (lambda h30, t31: (f27_171(t31, (p29 - p29)) - p29))(l28[0], l28[1:]))
def p171():
  try:
    out(171, f27_171(cut_l([(-9223372036854775809), *v2_171]), f27_171(v2_171, (-1073741824))))
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    out(171, f27_171(v1_171, 0))
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    fs = []
    for i33 in range(3):
      a32 = i33
      fs.append(lambda: a32 + i33)
      fs.append(lambda a32=a32: a32 - i33)
    out(171, [f() for f in fs])
    def cnt():
      n = 0
      def inc(k=1):
        nonlocal n
        n += k
        return n
      return inc, lambda: n
    inc, get = cnt()
    inc(); inc((9223372036854775810 ^ ftoi(v3_171)))
    out(171, get())
    def bad():
      out(171, zz)
      zz = 1
    try: bad()
    except UnboundLocalError as e: out(171, str(e))
    del a32
    try: out(171, a32)
    except NameError as e: out(171, type(e).__name__)
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    out(171, f4_171(3, (lambda x34: (x34 if (x34 < x34) else x34))))
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    def f(o):
      match o:
        case 0 | -1: return 'zero'
        case int(a35) if ((lambda x37: a35)(a35) <= (a35 << 1)): return a35 + 1
        case [a35, b36]: return (lambda x38: (x38 if (x38 > x38) else x38))((b36 - a35))
        case [a35, *r]: return (a35, r)
        case {'k': a35, **r}: return (a35, r)
        case VB(x=a35, s='a'): return a35
        case str() as s: return s + '!'
        case _: return None
    out(171, [f(o) for o in ((9007199254740993 % 3), ([10] + [x39 for x39 in v2_171 if False]), [1, 2], [], {'k': 3, 'z': 4}, VN(VB(1, 'Zz9'), VB(3, '0')), 'tab\tnl\n', 1.5)])
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    out(171, v1_171)
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    out(171, v2_171)
  except BaseException as x:
    out(171, 'caught ' + caught(x))
  try:
    out(171, v3_171)
  except BaseException as x:
    out(171, 'caught ' + caught(x))
program(171, p171)

def p223():
  v1 = 10
  def f2(p3, p4):
    for i5 in range(2):
      tick()
      if ((i5 != 1) and (v1 > p3)):
        raise E1(cut_i((p3 * i5)))
      v6 = ([v1] * 5)
    v9 = fold(lambda a8, x7: v1, (2147483650 + v1), [v1, v1, p3])
    try:
      out(223, ((p3 // 0) - ftoi(1e21)))
      out(223, ((1 * 10) ^ ((-2) + p3)))
    finally:
      out(223, ((0.5 * inf) < (1e-7 * (-inf))))
    return (p3 <= (v1 ^ 7))
  def f10(p11):
    nonlocal v1
    v1 = ([v1] * 5)[0]
    out(223, (p11 != 7))
    return min((p11 if (p11 == v1) else p11), (p11 + p11))
  def f12(p13, p14):
    nonlocal v1
    if ((7 - p13) > ((-7) + v1)):
      v1 = f10(v1)
    else:
      try:
        out(223, p13)
      finally:
        out(223, [(-2), v1, 0, (-9007199254740994)])
    return (((-1.5) / (-1.5)) < abs(1e21))
  def f15(p16, p17):
    return (lambda x18: ((-p16) if (x18 == v1) else ((-2) // v1)))(ftoi((0.1 - nan)))
  try:
    a19 = [v1, v1, v1] + [1, 2, 3, 4]
    i20, j21 = ((v1 - v1) + v1) % 7 - 3, len(('Zz9' + 'tab\tnl\n')) % 9 - 3
    out(223, (a19[i20:j21], a19[::1], a19[i20::1], 'abcdef'[i20:j21:1], a19[-1:i20:-1]))
    a19[i20:j21] = [255, 7]
    out(223, a19)
    del a19[0::2]
    a19.insert(i20, 5)
    out(223, (a19, a19.index(5), 5 in a19, a19 * 2 > a19, a19.pop(i20)))
    h, *t = a19
    out(223, (h, t))
  except BaseException as x:
    out(223, 'caught ' + caught(x))
  try:
    def gen(x22):
      try:
        out(223, ((v1 != v1) and True))
        v25 = (lambda x24: x22)
      finally:
        v27 = (lambda x26: v1)
      try:
        for y23 in range(4):
          got = yield ftoi((123456789012345680.0 - (-1.5)))
          if got: out(223, ('got', got))
          out(223, x22)
      except E1 as e:
        yield e.v
      finally:
        out(223, 'closing')
      return x22 + 1
    def deleg():
      r = yield from gen(((v1 + 9223372036854775809) + (v1 ^ 1073741825)))
      out(223, r)
      yield r
    it = gen(5)
    out(223, next(it))
    out(223, it.send(4))
    out(223, it.close())
    out(223, [z for z in it])
  except BaseException as x:
    out(223, 'caught ' + caught(x))
  try:
    a28, b29 = (str(v1) + 'a'), (-0.0)
    out(223, (a28.upper(), a28.split('a'), 'z'.join([a28, 'q']), a28 * 2, a28 < 'b', a28.find('a'), '%s-%r-%d' % (a28, a28, 7), a28[::-1], a28 in 'xyz'))
    out(223, (repr(b29), b29 == b29, b29 != b29, [b29] == [b29], b29 // 2.0, b29 % 3.0, str(b29 * 0.0), b29 < 1, max(b29, 0), abs(b29)))
    out(223, (round(b29), int(b29)))
  except BaseException as x:
    out(223, 'caught ' + caught(x))
  try:
    v1 = (((v1 // 2) // reduce(lambda a31, x30: v1, [], v1)) % ((lambda x32: 1152921504606846976)(v1) - v1))
  except BaseException as x:
    out(223, 'caught ' + caught(x))
  try:
    for i33 in range(1):
      tick()
      for i34 in range(1):
        tick()
        v35 = (v1 // 10)
        v36 = ((-0.0) - (-1.5))
        try:
          out(223, ('q"uo\\te' + '0'))
          def k37(x38):
            x38 = i33
            out(223, VA(255))
            return i34
        except Exception:
          def k40(x41):
            v42 = 'Zz9'
            return f15(x41, 'xyz')
          out(223, VN(VA(1), VA(255)))
        i43 = -1
        while i43 < 0:
          i43 += 1
          tick()
          v45 = (lambda x44: (-7))
          v36 += v36
          v36 *= v36
          v36 = (5e-324 * v36)
      try:
        try:
          if ((255 <= i33) if (5 == v1) else (i33 <= i33)):
            break
        except Exception:
          out(223, (10 != v1))
          v1 -= v1
      finally:
        out(223, fold(lambda a48, x47: x47, i33, list(map(lambda x49: (-7), [10, 18446744073709551617, (-4611686018427387903), 10]))))
        if ((v1 // i33) < (i33 | i33)):
          v50 = 0.0
          v51 = [3]
          if (7 == 5):
            raise E2('')
          v52 = VA(9007199254740991)
      if (v1 != v1):
        raise E2('a')
  except BaseException as x:
    out(223, 'caught ' + caught(x))
  try:
    out(223, ((fsqrt(0.0) * (-0.0)) * ((-123456789012345680.0) / (-nan))))
  except BaseException as x:
    out(223, 'caught ' + caught(x))
  try:
    out(223, v1)
  except BaseException as x:
    out(223, 'caught ' + caught(x))
program(223, p223)

def p306():
  v1 = ''
  def f2(p3, p4, p5):
    p4[(-1)] = (-((-18446744073709551617) ^ p3))
    return max(ftoi(4611686018427387904.0), (4611686018427387906 + p3))
  def f6(n8, p9, p10):
    if (n8 <= 0):
      return p9
    if (not (p10 < p10)):
      return g7((n8 - 1), (vmatch(VB(p10, v1), lambda m11: n8, lambda m12, m13: 3, lambda m14, m15: 3) + reduce(lambda a17, x16: p10, [255], p10)), cut_i((lambda x18: cut_i(((-1152921504606846976) * (-1))))(len([]))))
    return g7((n8 - 1), (lambda x19: ftoi((-1.5)))(([p9] * 3)[0]), (([p10] * 4)[0] - ftoi((-1.5))))
  def g7(n20, p21, p22):
    if (n20 <= 0):
      return p22
    return f6((n20 - 1), (lambda x23: (n20 ^ x23))((n20 >> 2)), (([n20] * 4)[0] % 2))
  try:
    class B:
      n = 0
      def __init__(self, x): self._x = x; B.n += 1
      @property
      def x(self): return self._x
      @x.setter
      def x(self, a24): self._x = (a24 << 13)
      def __add__(self, o): return type(self)(self.x + (o.x if isinstance(o, B) else o))
      def __radd__(self, o): return self + (o * 2)
      def __eq__(self, o): return self.x == o.x
      def __getattr__(self, k): return k + '?'
      def __call__(self, a24, b25=1): return ((b25 * b25) | f6(150, 0, a24))
    class D(B):
      def __init__(self, x): super().__init__(x + 1); self.y = x
      def __len__(self): return 3
      def __getitem__(self, i):
        if i > 2: raise IndexError
        return self.x + i
    a24 = B((vmatch(VN(VA((-3)), VA((-3))), lambda m26: 0, lambda m27, m28: m27, lambda m29, m30: 1152921504606846974) % (2 + (-2))))
    b25 = D(f6(150, 4611686018427387905, 1))
    a24.x = 5
    a24 += 1
    b25.x += 2
    out(306, (a24.x, b25.x, b25.y, (a24 + b25).x, (3 + b25).x, a24 == b25, a24 != b25, a24.zz, a24(1), b25(2, b25=3), list(b25), bool(b25), B.n))
  except BaseException as x:
    out(306, 'caught ' + caught(x))
  try:
    out(306, (-9007199254740990))
  except BaseException as x:
    out(306, 'caught ' + caught(x))
  try:
    out(306, f2((9007199254740992 | 2), ([7] * 2), (lambda x31: 100)(0)))
  except BaseException as x:
    out(306, 'caught ' + caught(x))
  try:
    out(306, v1)
  except BaseException as x:
    out(306, 'caught ' + caught(x))
program(306, p306)

v1_421 = 9223372036854775807
v2_421 = 5e-324
v3_421 = [256, 5]
def f4_421(n6, p7, p8):
  if (n6 <= 0):
    return p7
  if ((n6 != n6) or (v2_421 <= p8)):
    return f4_421((n6 - 1), (-4611686018427387904), ((p8 + v2_421) / (p8 * p8)))
  return g5_421((n6 - 1), ((p7 + n6) + (n6 // 4611686018427387905)), (-(p8 / v2_421)))
def g5_421(n9, p10, p11):
  if (n9 <= 0):
    return p10
  return f4_421((n9 - 1), 2, ((1e-7 - (-0.0)) * (v2_421 / p11)))
def f12_421(n13):
  global v1_421, v3_421
  tick()
  if (n13 <= 0):
    return (v1_421 % v1_421)
  try:
    try:
      v15 = n13
      v3_421 = cut_l([n13, *[]])
      v16 = v1_421
    except Exception:
      out(421, ('' + 'a'))
      out(421, v1_421)
    try:
      out(421, (f4_421(1, 1, nan) - v1_421))
    finally:
      v18 = 'Zz9'
    if (((-1) // 10) > (n13 // 2)):
      v19 = n13
      v1_421 += v1_421
    if ((n13 << 13) <= (v1_421 % 2147483649)):
      v20 = VA((-7))
      v20 = v20
  finally:
    for i21 in range(5):
      tick()
      v22 = v1_421
      def k23(x24):
        v25 = ([([3] * 1)[0]] * 4)
        v26 = (-18446744073709551618)
        return len(([(-7)] * 4))
  i27 = -1
  while i27 < 3:
    i27 += 1
    tick()
    try:
      v29 = (lambda x28: n13)
      out(421, ((i27 - (-2147483649)) - (-v1_421)))
      v30 = i27
      v29 = (lambda x31: ((x31 ^ i27) + (3 - (-1073741824))))
    except Exception:
      out(421, [0, i27, n13, n13])
      if (not (10 != i27)):
        raise E1(cut_i((i27 * (-3))))
  if (v2_421 == 3.0):
    return n13
  return f12_421((n13 - 1))
def p421():
  try:
    a33, b34 = ((lambda x35: (-3))(v1_421) * v1_421), (ftoi(v2_421) & (v1_421 - v1_421))
    out(421, (a33 ** (b34 % 7), (a33 << (b34 & 127)) >> 3, a33.bit_length(), hex(a33), -a33 // 3, -a33 % 3, a33 % -7, ~b34))
    out(421, divmod(a33, b34) if b34 else 0)
    out(421, (float(a33), a33 == float(a33), a33 < float(b34), hash(a33) == hash(float(a33)), round(a33, -2), int(str(b34), 10)))
    out(421, pow(a33, 13, 1000007))
    out(421, a33 / b34)
    out(421, f'{a33:>12d}|{b34:x}|{a33:+,}|{b34 / 3:.3f}|{a33 * 1.0:g}')
  except BaseException as x:
    out(421, 'caught ' + caught(x))
  try:
    out(421, f12_421(2))
  except BaseException as x:
    out(421, 'caught ' + caught(x))
  try:
    def f(a36, b37=v1_421, *args, c38=[], **kw):
      c38.append(a36)
      return (a36 - b37, args, list(c38), kw)
    out(421, f(1))
    out(421, f(((v1_421 - v1_421) % (v1_421 % 2)), c38=[0], z=v1_421))
    out(421, f(*[v1_421, v1_421, v1_421], **{'y': 1, 'x': ((v1_421 if (v1_421 == v1_421) else (-2)) if (v1_421 > (-9223372036854775807)) else (v1_421 * v1_421))}))
    out(421, f(b37=4, a36=(reduce(lambda a40, x39: x39, [(-254), 3], v1_421) // 7)))
    lf = lambda a36, /, *, b37=2: a36 * b37
    out(421, lf(3, b37=5) + lf(2))
    lf(a36=1)
  except BaseException as x:
    out(421, 'caught ' + caught(x))
  try:
    out(421, v1_421)
  except BaseException as x:
    out(421, 'caught ' + caught(x))
  try:
    out(421, v2_421)
  except BaseException as x:
    out(421, 'caught ' + caught(x))
  try:
    out(421, v3_421)
  except BaseException as x:
    out(421, 'caught ' + caught(x))
program(421, p421)

# reduced from seed 282: the cleanup of `e` is left with no way to it, and the evaluator refused the function for the depth it was given
def p9001():
  def f(a):
    for i in range(3):
      try:
        try:
          if a > i: raise E1(i)
        finally:
          out(9001, "inner")
      except E1 as e:
        continue
      finally:
        a += 1
    return a
  out(9001, [f(0), f(5)])
program(9001, p9001)
