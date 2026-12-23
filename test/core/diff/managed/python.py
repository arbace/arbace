# made by test/core/diff/managed/gen.py: seeds 1 to 236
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
v1_1 = 2.5
def f2_1(n3, p4):
  tick()
  if (n3 <= 0):
    return (p4 >> 2)
  v6 = [(-2)]
  return (f2_1((n3 - 1), fold(lambda a8, x7: a8, n3, [1073741825, (-4611686018427387903), 9007199254740992])) ^ (-n3))
def f9_1(n10, p11):
  global v1_1
  tick()
  if (n10 <= 0):
    return (n10 <= n10)
  out(1, (vmatch(VB((lambda x18: x18)(n10), ('0' + 'a')), lambda m13: (m13 % 7), lambda m14, m15: f2_1(5, n10), lambda m16, m17: n10) - n10))
  if True:
    return (p11 <= 0.0)
  try:
    if ((n10 * n10) != n10):
      if ((-1) <= n10):
        return ((-3) <= n10)
      v19 = n10
      v20 = v19
      v21 = [1, 1152921504606846976]
    i22 = -1
    while i22 < 3:
      i22 += 1
      tick()
      v1_1 = 1e-7
      v23 = ([i22] * 4)
    out(1, (f2_1(4, n10) + reduce(lambda a25, x24: n10, [], 5)))
  except Exception:
    v27 = (0.1 * v1_1)
  for i28 in range(2):
    tick()
    v29 = (p11 + v1_1)
    if (ftoi(v29) > (n10 % 10)):
      out(1, (f2_1(5, i28) - (-n10)))
      v30 = i28
    if (i28 != 1073741825):
      return (i28 != n10)
  return ((n10 == n10) or f9_1((n10 - 2), p11))
def p1():
  try:
    out(1, sum(y32 * 2 for x31 in [5, 2, 1] for y32 in ((x31 - x31), x31) if ((v1_1 == v1_1) or (x31 < 0))))
    out(1, {x31: ((9223372036854775810 + x31) // (-1)) for x31 in [2147483650, 2]})
    out(1, any((18446744073709551614 > ftoi(v1_1)) for x31 in [1, 257, (-2147483650)]))
    out(1, [(w := x31 + 1, w * 2) for x31 in range(3)])
  except BaseException as x:
    out(1, 'caught ' + caught(x))
  try:
    a33 = vmatch(VA(5), lambda m36: ([(-18446744073709551615)] + [(-2147483649), 2, (-7), 9223372036854775807]), lambda m37, m38: [0, (-7)], lambda m39, m40: [0, 10]) + [1, 2, 3, 4]
    i34, j35 = min((254 if True else 1073741824), (7 // 7)) % 7 - 3, 5 % 9 - 3
    out(1, (a33[i34:j35], a33[::3], a33[i34::3], 'abcdef'[i34:j35:3], a33[-1:i34:-1]))
    a33[i34:j35] = ([(-2), (-7), 18446744073709551617] + [5, (-2)])
    out(1, a33)
    del a33[1::2]
    a33.insert(i34, 5)
    out(1, (a33, a33.index(5), 5 in a33, a33 * 2 > a33, a33.pop(i34)))
    h, *t = a33
    out(1, (h, t))
  except BaseException as x:
    out(1, 'caught ' + caught(x))
  try:
    def f(a41, b42=(min(10, (-2)) if f9_1(2, v1_1) else (lambda x44: x44)(7)), *args, c43=[], **kw):
      c43.append(a41)
      return (a41 - b42, args, list(c43), kw)
    out(1, f(1))
    out(1, f((reduce(lambda a46, x45: 0, [(-9223372036854775807)], 10) >> 13), c43=[0], z=f2_1(3, 255)))
    out(1, f(*[5, *[(-1073741824), 1]][::-1], **{'y': 1, 'x': (([100] * 3)[0] * reduce(lambda a48, x47: x47, [3, 10, (-1073741825), 2], 100))}))
    out(1, f(b42=4, a41=(((-3) // 10) & f2_1(1, 255))))
    lf = lambda a41, /, *, b42=2: a41 * b42
    out(1, lf(3, b42=5) + lf(2))
    lf(a41=1)
  except BaseException as x:
    out(1, 'caught ' + caught(x))
  try:
    a49, b50 = (reduce(lambda a52, x51: x51, [], 10) << 1), ((-1) + (10 - 1))
    out(1, (a49 ** (b50 % 7), (a49 << (b50 & 127)) >> 3, a49.bit_length(), hex(a49), -a49 // 3, -a49 % 3, a49 % -7, ~b50))
    out(1, divmod(a49, b50) if b50 else 0)
    out(1, (float(a49), a49 == float(a49), a49 < float(b50), hash(a49) == hash(float(a49)), round(a49, -2), int(str(b50), 10)))
    out(1, pow(a49, 13, 1000007))
    out(1, a49 / b50)
    out(1, f'{a49:>12d}|{b50:x}|{a49:+,}|{b50 / 3:.3f}|{a49 * 1.0:g}')
  except BaseException as x:
    out(1, 'caught ' + caught(x))
  try:
    out(1, f9_1(1, (5e-324 / v1_1)))
  except BaseException as x:
    out(1, 'caught ' + caught(x))
  try:
    out(1, v1_1)
  except BaseException as x:
    out(1, 'caught ' + caught(x))
program(1, p1)

v1_2 = (-7)
v2_2 = 1
v3_2 = []
def f4_2(p5, p6):
  return cut_i((lambda x7: cut_i(reduce(lambda a9, x8: (x8 * (-1)), [p5 for x10 in p6], ftoi(0.0))))((lambda x11: (v2_2 + v2_2))((v1_2 - 7))))
def f12_2(p13, p14, p15):
  global v3_2
  out(2, [v2_2, *(v3_2 + p15)][::-1])
  try:
    v16 = ([([p13] * 1)[0]] * 5)
    for i17 in range(3):
      tick()
      out(2, ('xyz' + 'Zz9'))
    if (100 < p13):
      return (1152921504606846974 - 2)
    v18 = ([(p13 - p13)] * 1)
  finally:
    v20 = (lambda x19: (7 - p13))
    if (v2_2 == (-257)):
      raise E1(len(([(-9223372036854775809)] * 1)))
  i21 = -1
  while i21 < 4:
    i21 += 1
    tick()
    for i22 in range(1):
      tick()
      p13 = (v2_2 + i21)
      v23 = '0'
    for i24 in range(2):
      tick()
      v3_2 = cut_l([i21, *v3_2])
  v3_2 = cut_l(([p13, v1_2, v2_2, p13] + [x25 for x25 in [v2_2, *[]] if (x25 > (-3))]))
  return cut_i(vmatch(VN((VA((-18446744073709551618)) if (3 == 5) else VA((-3))), VB(v1_2, 'xyz')), lambda m26: (m26 | v2_2), lambda m27, m28: v2_2, lambda m29, m30: v1_2))
def p2():
  try:
    a31, b32 = ((-1) >> 2), max(f4_2(v1_2, [7, 100, 0, (-2)]), f4_2(v2_2, [(-2147483647)]))
    out(2, (a31 ** (b32 % 7), (a31 << (b32 & 127)) >> 3, a31.bit_length(), hex(a31), -a31 // 3, -a31 % 3, a31 % -7, ~b32))
    out(2, divmod(a31, b32) if b32 else 0)
    out(2, (float(a31), a31 == float(a31), a31 < float(b32), hash(a31) == hash(float(a31)), round(a31, -2), int(str(b32), 10)))
    out(2, pow(a31, 13, 1000007))
    out(2, a31 / b32)
    out(2, f'{a31:>12d}|{b32:x}|{a31:+,}|{b32 / 3:.3f}|{a31 * 1.0:g}')
  except BaseException as x:
    out(2, 'caught ' + caught(x))
  try:
    def gen(x33):
      global v2_2
      try:
        out(2, vmatch(VN(VB(v2_2, ''), VB(v1_2, '0')), lambda m35: vmatch(VB(m35, '0'), lambda m40: m40, lambda m41, m42: x33, lambda m43, m44: x33), lambda m36, m37: (x33 // (-1)), lambda m38, m39: 255))
        v2_2 = (-x33)
        if ((5 != x33) or (v1_2 == x33)):
          raise E1(x33)
      except E1 as xe45:
        e45 = xe45.v
        v46 = v1_2
        if (True or (e45 < 0)):
          raise E2(vmatch(VB(5, 'q"uo\\te'), lambda m47: '', lambda m48, m49: '', lambda m50, m51: 'Zz9'))
      try:
        for y34 in range(4):
          got = yield (((-2147483646) << 40) + (v2_2 & y34))
          if got: out(2, ('got', got))
          v52 = cut_l((v3_2 + []))
      except E1 as e:
        yield e.v
      finally:
        out(2, 'closing')
      return x33 + 1
    def deleg():
      r = yield from gen(vmatch(VN(VB(v2_2, 'tab\tnl\n'), VA(v2_2)), lambda m53: (-v1_2), lambda m54, m55: f12_2(v2_2, 2.5, v3_2), lambda m56, m57: v2_2))
      out(2, r)
      yield r
    it = deleg()
    out(2, next(it))
    out(2, it.send(5))
    out(2, it.send(None))
    out(2, [z for z in it])
  except BaseException as x:
    out(2, 'caught ' + caught(x))
  try:
    if ((v2_2 ^ (-4611686018427387902)) == (v1_2 * 255)):
      out(2, max(f12_2(v1_2, 0.1, v3_2), (v2_2 - v1_2)))
    else:
      out(2, VA((-3)))
  except BaseException as x:
    out(2, 'caught ' + caught(x))
  try:
    out(2, v1_2)
  except BaseException as x:
    out(2, 'caught ' + caught(x))
  try:
    out(2, v2_2)
  except BaseException as x:
    out(2, 'caught ' + caught(x))
  try:
    out(2, v3_2)
  except BaseException as x:
    out(2, 'caught ' + caught(x))
program(2, p2)

def p3():
  v1 = [18446744073709551618, (-1), 7, (-18446744073709551616)]
  v2 = (-0.0)
  def f3(n5, p6):
    if (n5 <= 0):
      return p6
    if (([n5] * 2)[9] < (-n5)):
      return g4((n5 - 1), float((lambda x7: n5)(n5)))
    return g4((n5 - 1), ((p6 / p6) / (p6 / v2)))
  def g4(n8, p9):
    if (n8 <= 0):
      return p9
    if True:
      return f3((n8 - 1), ((0.5 / p9) + abs(p9)))
    return f3((n8 - 1), (fsqrt(0.5) + (v2 - 0.0)))
  try:
    def f(n):
      try:
        if n == 0: None + 1
        return f(n - 1)
      except (E1, KeyError) as e:
        raise ValueError(n) from e
      except ZeroDivisionError:
        raise
      finally:
        out(3, n)
    try:
      f(3)
    except Exception as a10:
      out(3, (type(a10).__name__, str(a10), type(a10.__cause__).__name__, type(a10.__context__).__name__))
      i11 = -1
      while i11 < 4:
        i11 += 1
        tick()
        v12 = v1
  except BaseException as x:
    out(3, 'caught ' + caught(x))
  try:
    a13 = [x16 for x16 in [x17 for x17 in [2, 5, (-2), 100] if (x17 > x17)] if (x16 == x16)] + [1, 2, 3, 4]
    i14, j15 = len(vmatch(VN(VA(0), VA(5)), lambda m18: 'tab\tnl\n', lambda m19, m20: 'tab\tnl\n', lambda m21, m22: 'tab\tnl\n')) % 7 - 3, (-1073741824) % 9 - 3
    out(3, (a13[i14:j15], a13[::2], a13[i14::2], 'abcdef'[i14:j15:2], a13[-1:i14:-1]))
    a13[i14:j15] = [(-7)]
    out(3, a13)
    del a13[3::2]
    a13.insert(i14, 5)
    out(3, (a13, a13.index(5), 5 in a13, a13 * 2 > a13, a13.pop(i14)))
    h, *t = a13
    out(3, (h, t))
  except BaseException as x:
    out(3, 'caught ' + caught(x))
  try:
    out(3, f3(60, (v2 / v2)))
  except BaseException as x:
    out(3, 'caught ' + caught(x))
  try:
    class C:
      def __init__(self, s): self.s = s
      def __enter__(self): out(3, 'enter'); return self.s
      def __exit__(self, t, v, tb):
        out(3, ('exit', t and t.__name__))
        return self.s
    for a23 in range(3):
      with C(a23 % 2 == 0) as c, C(False) as d:
        v25 = (lambda x24: (x24 - (-1152921504606846976)))
        if a23 == 1: raise E1(1)
        out(3, c)
    out(3, a23)
  except BaseException as x:
    out(3, 'caught ' + caught(x))
  try:
    out(3, v1)
  except BaseException as x:
    out(3, 'caught ' + caught(x))
  try:
    out(3, v2)
  except BaseException as x:
    out(3, 'caught ' + caught(x))
program(3, p3)

v1_4 = [3, 255, 1152921504606846974, 255]
v2_4 = 0
def f3_4(p4):
  v5 = cut_v(VN(VB(v2_4, 'q"uo\\te'), (VA(4611686018427387906) if (p4 <= v2_4) else VA((-2)))))
  out(4, ((('Zz9' + 'xyz') + ('' + 'a')) + (str(p4) + vmatch(VA(p4), lambda m6: 'a', lambda m7, m8: m8, lambda m9, m10: 'tab\tnl\n'))))
  v11 = ((p4 + v2_4) + (5 // (-1)))
  v12 = 1
  return ((lambda x13: 0)(v2_4) - (lambda x14: p4)((-3)))
def f15_4(n16, p17):
  tick()
  if (n16 <= 0):
    return (n16 % v2_4)
  v18 = f15_4((n16 - 2), cut_s((p17 + p17)))
  i19 = -1
  while i19 < 4:
    i19 += 1
    tick()
    for i20 in range(3):
      tick()
      v21 = v2_4
      v22 = 0.1
      out(4, (v18 <= v21))
  return (f15_4((n16 - 1), str(v2_4)) + f3_4(v18))
def p4():
  try:
    a23, b24 = (vmatch(VA(1), lambda m25: '', lambda m26, m27: m27, lambda m28, m29: 'a') + str(v2_4)), ((4611686018427387904.0 + 2.5) * (1e308 + (-0.0)))
    out(4, (a23.upper(), a23.split('a'), 'z'.join([a23, 'q']), a23 * 2, a23 < 'b', a23.find('a'), '%s-%r-%d' % (a23, a23, 7), a23[::-1], a23 in 'xyz'))
    out(4, (repr(b24), b24 == b24, b24 != b24, [b24] == [b24], b24 // 2.0, b24 % 3.0, str(b24 * 0.0), b24 < 1, max(b24, 0), abs(b24)))
    out(4, (round(b24), int(b24)))
  except BaseException as x:
    out(4, 'caught ' + caught(x))
  try:
    a30, b31 = str(min(v2_4, v2_4)), nan
    out(4, (a30.upper(), a30.split('a'), 'z'.join([a30, 'q']), a30 * 2, a30 < 'b', a30.find('a'), '%s-%r-%d' % (a30, a30, 7), a30[::-1], a30 in 'xyz'))
    out(4, (repr(b31), b31 == b31, b31 != b31, [b31] == [b31], b31 // 2.0, b31 % 3.0, str(b31 * 0.0), b31 < 1, max(b31, 0), abs(b31)))
    out(4, (round(b31), int(b31)))
  except BaseException as x:
    out(4, 'caught ' + caught(x))
  try:
    out(4, f3_4(fold(lambda a33, x32: 255, v2_4, v1_4)))
  except BaseException as x:
    out(4, 'caught ' + caught(x))
  try:
    out(4, f3_4(f15_4(1, 'q"uo\\te')))
  except BaseException as x:
    out(4, 'caught ' + caught(x))
  def k34(x35):
    global v2_4
    try:
      try:
        out(4, vmatch(VN(VA((-257)), VA((-9223372036854775810))), lambda m36: 4611686018427387904.0, lambda m37, m38: 1e308, lambda m39, m40: 0.0))
        out(4, ((v2_4 if (v2_4 <= 9223372036854775808) else x35) - (v2_4 - x35)))
        out(4, f15_4(2, 'q"uo\\te'))
        v41 = 'a'
      except E1 as xe42:
        e42 = xe42.v
        def k43(x44):
          def k45(x46):
            v47 = e42
            return ([v2_4] * 2)[0]
          v48 = x44
          return cut_i((lambda x49: cut_i((x44 * e42)))((e42 | v2_4)))
        v50 = 10
    finally:
      try:
        if (not (x35 < x35)):
          raise E1((x35 if (5 > v2_4) else v2_4))
        v2_4 = (v2_4 // 7)
      finally:
        v2_4 = (v2_4 % v2_4)
        v2_4 = (lambda x51: x51)(2147483649)
      try:
        v52 = ([f3_4(x35)] * 3)
        def k53(x54):
          global v2_4
          v55 = v52
          v2_4 = x54
          return v52[(x35 % len(v52))]
        v57 = (lambda x56: x35)
      finally:
        v2_4 = (x35 % 7)
        v58 = v2_4
    v59 = VA(100)
    return ftoi((1e308 * 5e-324))
  try:
    out(4, k34(3))
  except BaseException as x:
    out(4, 'caught ' + caught(x))
  try:
    out(4, v1_4)
  except BaseException as x:
    out(4, 'caught ' + caught(x))
  try:
    out(4, v2_4)
  except BaseException as x:
    out(4, 'caught ' + caught(x))
program(4, p4)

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

def p126():
  v1 = 'Zz9'
  v2 = 10
  def f3(n4):
    nonlocal v2
    tick()
    if (n4 <= 0):
      return ([n4] * 3)[0]
    v5 = f3((n4 - 1))
    out(126, (lambda x6: (-(-1)))(v2))
    v2 = ftoi(((-0.0) + (-nan)))
    def k7(x8):
      out(126, (((-1073741822) * (-2)) - 1))
      return v5
    if (not (v5 == v2)):
      return fold(lambda a10, x9: 1073741823, v5, [3, 5, (-1)])
    return (f3((n4 - 1)) + ([7] * 1)[0])
  def f11(n13, p14):
    if (n13 <= 0):
      return p14
    return g12((n13 - 1), cut_i(reduce(lambda a16, x15: vmatch(VN(VA(1), VA(1)), lambda m19: n13, lambda m20, m21: n13, lambda m22, m23: x15), [v2, n13, n13], reduce(lambda a18, x17: x17, [3, 2, 255], (-1)))))
  def g12(n24, p25):
    if (n24 <= 0):
      return p25
    return f11((n24 - 1), fold(lambda a27, x26: (lambda x33: n24)(2), p25, vmatch(VB(p25, '0'), lambda m28: [], lambda m29, m30: [], lambda m31, m32: [(-1152921504606846977), (-1073741825), 7])))
  def f34(p35):
    v36 = cut_v(VB((p35 - v2), ('' + v1)))
    try:
      if (reduce(lambda a38, x37: v2, [255, 2], (-9007199254740991)) <= (p35 + 100)):
        v39 = VA(4611686018427387904)
        out(126, fold(lambda a41, x40: (a41 + (-1152921504606846974)), p35, [p35, *[2, 9007199254740994, (-2), 1]]))
        if (p35 == 100):
          raise E1(v2)
      else:
        if (False and (p35 < p35)):
          return min(v2, v2)
        p35 = f3(3)
        out(126, fold(lambda a43, x42: (p35 & a43), (258 % v2), [v2, *[(-3)]]))
    except E2 as xe44:
      e44 = xe44.v
      v45 = False
    try:
      p35 = f11(150, v2)
      v46 = [3, 100, 1, (-1)]
      try:
        out(126, ((v2 - 2) - (p35 if (v2 > p35) else p35)))
        p35 = (p35 % 1)
      except E2 as xe47:
        e47 = xe47.v
        out(126, ('xyz' + v1))
    except E2 as xe48:
      e48 = xe48.v
      try:
        out(126, f11(0, v2))
      except (E1, E2, ZeroDivisionError, IndexError, OverflowError, ValueError):
        out(126, (0 & len('0')))
        def k50(x51):
          v52 = [(x51 - (-2)), v2, (7 * p35)]
          v53 = (p35 != p35)
          return f11(7, v2)
      v54 = cut_v(VN(v36, v36))
    return ((lambda x55: v2)(p35) % (-1))
  def f56(l57, p58):
    tick()
    return ([p58, *[(-3), (-1), 10]] if not l57 else (lambda h59, t60: cut_l(([v2] + f56(t60, p58))))(l57[0], l57[1:]))
  try:
    out(126, f3(3))
  except BaseException as x:
    out(126, 'caught ' + caught(x))
  try:
    class B:
      n = 0
      def __init__(self, x): self._x = x; B.n += 1
      @property
      def x(self): return self._x
      @x.setter
      def x(self, a61): self._x = (0 if (v2 < 2147483646) else (a61 * a61))
      def __add__(self, o): return type(self)(self.x + (o.x if isinstance(o, B) else o))
      def __radd__(self, o): return self + (o * 2)
      def __eq__(self, o): return self.x == o.x
      def __getattr__(self, k): return k + '?'
      def __call__(self, a61, b62=1): return (-3)
    class D(B):
      def __init__(self, x): super().__init__(x + 1); self.y = x
      def __len__(self): return 3
      def __getitem__(self, i):
        if i > 2: raise IndexError
        return self.x + i
    a61 = B(((v2 >> 61) + v2))
    b62 = D(((5 if True else v2) + v2))
    a61.x = 5
    a61 += 1
    b62.x += 2
    out(126, (a61.x, b62.x, b62.y, (a61 + b62).x, (3 + b62).x, a61 == b62, a61 != b62, a61.zz, a61(1), b62(2, b62=3), list(b62), bool(b62), B.n))
  except BaseException as x:
    out(126, 'caught ' + caught(x))
  try:
    a63, b64 = ('0' + (v1 + v1)), (nan / ((-0.0) / 0.0))
    out(126, (a63.upper(), a63.split('a'), 'z'.join([a63, 'q']), a63 * 2, a63 < 'b', a63.find('a'), '%s-%r-%d' % (a63, a63, 7), a63[::-1], a63 in 'xyz'))
    out(126, (repr(b64), b64 == b64, b64 != b64, [b64] == [b64], b64 // 2.0, b64 % 3.0, str(b64 * 0.0), b64 < 1, max(b64, 0), abs(b64)))
    out(126, (round(b64), int(b64)))
  except BaseException as x:
    out(126, 'caught ' + caught(x))
  try:
    out(126, v1)
  except BaseException as x:
    out(126, 'caught ' + caught(x))
  try:
    out(126, v2)
  except BaseException as x:
    out(126, 'caught ' + caught(x))
program(126, p126)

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

v1_236 = 'tab\tnl\n'
def f2_236(p3, p4):
  return cut_i(len(((v1_236 + 'xyz') + ('tab\tnl\n' + v1_236))))
def p236():
  try:
    def gen(x5):
      global v1_236
      v1_236 = cut_s((str(x5) + (v1_236 + v1_236)))
      try:
        for y6 in range(4):
          got = yield x5
          if got: out(236, ('got', got))
          if ((0 > x5) if (y6 == y6) else (x5 <= y6)):
            raise E1(y6)
      except E1 as e:
        yield e.v
      finally:
        out(236, 'closing')
      return x5 + 1
    def deleg():
      r = yield from gen(reduce(lambda a8, x7: ([x7] * 1)[0], [255, 0, 255, 7][::-1], 2))
      out(236, r)
      yield r
    it = deleg()
    out(236, next(it))
    out(236, it.send(1))
    out(236, it.throw(E1(9)))
    out(236, [z for z in it])
  except BaseException as x:
    out(236, 'caught ' + caught(x))
  try:
    out(236, f2_236(((-2) // (-3)), cut_l(([(-7)] + [1, (-4611686018427387902)]))))
  except BaseException as x:
    out(236, 'caught ' + caught(x))
  try:
    out(236, f2_236(9223372036854775810, ([4611686018427387902, (-1), (-3), 1] if ((-9223372036854775809) > (-3)) else [1, (-7), (-7)])))
  except BaseException as x:
    out(236, 'caught ' + caught(x))
  try:
    out(236, v1_236)
  except BaseException as x:
    out(236, 'caught ' + caught(x))
program(236, p236)
