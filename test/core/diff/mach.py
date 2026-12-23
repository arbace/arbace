#!/usr/bin/env python3
"""Random C programs for the machine-code road (doc/core/SPEC.md §46.7): gen.py's programs, whose judge here is the processor that runs the very
same executable, over a runtime of their own: an entry, a print by the write system call, memcpy and its like, no libc.

Usage: python3 -I mach.py gen.py's arguments; its families and these of machine code: MACH below, "allmach" every one of them in turn.
       python3 -I mach.py --where EXECUTABLE ADDRESS   the function's symbol at ADDRESS (a number in hexadecimal), or "-"
"""
import os
import random
import struct
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen  # noqa: E402

RUNTIME = r"""#include <stdarg.h>
#include <stddef.h>
#include <stdatomic.h>
#define AT(T, p) (((struct __attribute__((packed, may_alias)) { T v; } *)(p))->v)
#define NOLOOP __attribute__((noinline, optimize("no-tree-loop-distribute-patterns")))
#ifdef __clang__
#undef NOLOOP
#define NOLOOP __attribute__((noinline, no_builtin))
#endif
#if defined __x86_64__
#define START "xorl %ebp, %ebp\n\tandq $-16, %rsp\n\tcallq main\n\tmovl %eax, %edi\n\tmovl $231, %eax\n\tsyscall\n\thlt"
#elif defined __aarch64__
#define START "mov x29, #0\n\tmov x30, #0\n\tbl main\n\tmov x8, #94\n\tsvc #0\n\tbrk #1"
#else
#define START ".option push\n\t.option norelax\n\tla gp, __global_pointer$\n\t.option pop\n\tcall main\n\tli a7, 94\n\tecall\n\tebreak"
#endif
__asm__(".text\n.globl _start\n.type _start,%function\n_start:\n\t" START "\n.size _start,.-_start\n");
#ifndef MUSL
NOLOOP void *memcpy(void *restrict d, const void *restrict s, size_t n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }
NOLOOP void *memmove(void *d, const void *s, size_t n) {
  char *a = d; const char *b = s;
  if (a < b) while (n--) *a++ = *b++; else while (n--) a[n] = b[n];
  return d;
}
NOLOOP void *memset(void *d, int c, size_t n) { char *a = d; while (n--) *a++ = c; return d; }
NOLOOP int memcmp(const void *x, const void *y, size_t n) {
  const unsigned char *a = x, *b = y;
  for (; n--; a++, b++) if (*a != *b) return *a - *b;
  return 0;
}
NOLOOP size_t strlen(const char *s) { const char *p = s; while (*p) p++; return p - s; }
#else
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <wchar.h>
char *__crypt_md5(const char *, const char *, char *), *__crypt_des(const char *, const char *, char *);
#endif
static __attribute__((noinline)) void put(const char *s, long n) {
  /* the number in the instruction before it: a call whose number is known takes no writing of memory away (flat.ae's :takes) */
#if defined __x86_64__
  __asm__ volatile("movl $1, %%eax\n\tsyscall" :: "D"(1L), "S"(s), "d"(n) : "rax", "rcx", "r11", "memory");
#elif defined __aarch64__
  register long x0 __asm__("x0") = 1;
  register const char *x1 __asm__("x1") = s;
  register long x2 __asm__("x2") = n;
  __asm__ volatile("mov x8, #64\n\tsvc #0" : "+r"(x0) : "r"(x1), "r"(x2) : "x8", "memory");
#else
  register long a0 __asm__("a0") = 1;
  register const char *a1 __asm__("a1") = s;
  register long a2 __asm__("a2") = n;
  __asm__ volatile("li a7, 64\n\tecall" : "+r"(a0) : "r"(a1), "r"(a2) : "a7", "memory");
#endif
}
#ifdef MUSL
#elif defined __x86_64__
double sqrt(double x) { __asm__("sqrtsd %1, %0" : "=x"(x) : "x"(x)); return x; }
float sqrtf(float x) { __asm__("sqrtss %1, %0" : "=x"(x) : "x"(x)); return x; }
long lrint(double x) { long r; __asm__("cvtsd2si %1, %0" : "=r"(r) : "x"(x)); return r; }
long lrintf(float x) { long r; __asm__("cvtss2si %1, %0" : "=r"(r) : "x"(x)); return r; }
#else
#if defined __aarch64__
double sqrt(double x) { __asm__("fsqrt %d0, %d1" : "=w"(x) : "w"(x)); return x; }
float sqrtf(float x) { __asm__("fsqrt %s0, %s1" : "=w"(x) : "w"(x)); return x; }
long lrint(double x) { long r; __asm__("frintx %d1, %d1\n\tfcvtzs %0, %d1" : "=r"(r), "+w"(x)); return r; }
long lrintf(float x) { long r; __asm__("frintx %s1, %s1\n\tfcvtzs %0, %s1" : "=r"(r), "+w"(x)); return r; }
#else
double sqrt(double x) { __asm__("fsqrt.d %0, %1" : "=f"(x) : "f"(x)); return x; }
float sqrtf(float x) { __asm__("fsqrt.s %0, %1" : "=f"(x) : "f"(x)); return x; }
long lrint(double x) { long r; __asm__("fcvt.l.d %0, %1, rne" : "=r"(r) : "f"(x)); return r; }
long lrintf(float x) { long r; __asm__("fcvt.l.s %0, %1, rne" : "=r"(r) : "f"(x)); return r; }
#endif
/* what a compiler calls for 128 bits, where no library of its own is at hand: the quotient a bit at a time, the conversions through two halves */
typedef __int128 ti;
typedef unsigned __int128 uti;
static __attribute__((noinline)) uti divide(uti a, uti b, uti *rest) {
  uti r = 0;
  for (int i = 0; i < 128; i++) {
    r = r << 1 | (unsigned long)(a >> 127);
    a <<= 1;
    if (r >= b) r -= b, a |= 1;
  }
  *rest = r;
  return a;
}
uti __udivti3(uti a, uti b) { uti r; return divide(a, b, &r); }
uti __umodti3(uti a, uti b) { uti r; divide(a, b, &r); return r; }
ti __divti3(ti a, ti b) { uti r, q = divide(a < 0 ? -(uti)a : (uti)a, b < 0 ? -(uti)b : (uti)b, &r); return (a < 0) != (b < 0) ? -q : q; }
ti __modti3(ti a, ti b) { uti r; divide(a < 0 ? -(uti)a : (uti)a, b < 0 ? -(uti)b : (uti)b, &r); return a < 0 ? -r : r; }
double __floatuntidf(uti a) { return (double)(unsigned long)(a >> 64) * 0x1p64 + (double)(unsigned long)a; }
double __floattidf(ti a) { return a < 0 ? -__floatuntidf(-(uti)a) : __floatuntidf(a); }
float __floatuntisf(uti a) { return (float)__floatuntidf(a); }
float __floattisf(ti a) { return (float)__floattidf(a); }
uti __fixunsdfti(double a) { unsigned long h = a >= 0x1p64 ? (unsigned long)(a * 0x1p-64) : 0; return (uti)h << 64 | (unsigned long)(a - (double)h * 0x1p64); }
ti __fixdfti(double a) { return a < 0 ? -__fixunsdfti(-a) : __fixunsdfti(a); }
uti __fixunssfti(float a) { return __fixunsdfti(a); }
ti __fixsfti(float a) { return __fixdfti(a); }
#endif
static unsigned long long h;
static int tr;
static __attribute__((noinline)) void line(int a, int c, int b, unsigned long long v) {
  char t[64], *p = t + sizeof t;
  *--p = '\n';
  for (int i = 0; i < 16; i++, v >>= 4) *--p = "0123456789abcdef"[v & 15];
  *--p = ' ';
  unsigned x = b;
  do *--p = '0' + x % 10; while (x /= 10);
  *--p = c;
  x = a;
  do *--p = '0' + x % 10; while (x /= 10);
  put(p, t + sizeof t - p);
}
static void ck(unsigned long long v) {
  h = (h ^ v) * 0x100000001b3ull;
  h ^= h >> 31;
#ifdef TRACE
  line(0, ':', tr++, v);
#endif
}
static void ckw(unsigned __int128 v) { ck((unsigned long long)v); ck((unsigned long long)(v >> 64)); }
static void ckd(double d) {
  unsigned long long u;
  memcpy(&u, &d, sizeof u);
  ck(u);
}
static void pt(int seed, int n) { line(seed, '.', n, h); }
"""

INTS = [("signed char", 8), ("unsigned char", 8), ("short", 16), ("unsigned short", 16), ("int", 32), ("unsigned", 32), ("long", 64), ("unsigned long", 64)]
UINTS = [t for t in INTS if t[0].startswith("unsigned")]
CORNERS = ["0", "1", "-1", "2", "7", "0x7f", "0x80", "0xff", "0x7fff", "0x8000", "0xffff", "0x7fffffff", "0x80000000u", "0xffffffffu", "0x100000000L",
           "0x7fffffffffffffffL", "0x8000000000000000uL", "0x0123456789abcdefL", "0xdeadbeefcafebabeuL"]
FLOATS = ["0.0", "-0.0", "1.0", "-1.0", "0.5", "1.5", "2.5", "-2.5", "3.0e9", "-3.0e9", "1.0e19", "-9.3e18", "2147483647.0", "-2147483648.0", "4294967295.0",
          "1e-310", "1e-45", "1e300", "__builtin_inf()", "-__builtin_inf()", "__builtin_nan(\"\")", "16777217.0", "0.1", "-123.456"]
NI = "__attribute__((noinline)) "


class Mach:
    """a program of a machine family, defined C as gcc and clang have it: every part of an expression is an unsigned long, a shift's count is masked by
    the width of what it shifts, a divisor is not 0 nor -1, and a float made an integer is in its range"""

    def __init__(self, seed, family):
        self.r = random.Random("mach-1:%s:%d" % (family, seed))
        self.seed, self.family, self.pre, self.n = seed, family, "p%d_" % seed, 0

    def name(self, k):
        self.n += 1
        return "%s%s%d" % (self.pre, k, self.n)

    def c(self, xs):
        return self.r.choice(xs)

    def u(self, vs, d=3):
        """an expression of unsigned long over the names VS"""
        k = self.r.random()
        if d == 0 or k < .15:
            return self.c(vs) if self.r.random() < .75 else "(unsigned long)%s" % self.c(CORNERS)
        a, b = self.u(vs, d - 1), self.u(vs, d - 1)
        t = self.c(INTS)[0]
        ut = self.c(UINTS)
        return self.c([
            lambda: "(%s %s %s)" % (a, self.c(["+", "-", "*", "&", "|", "^"]), b),
            lambda: "(%s %s %s)" % (a, self.c(["+", "-", "&", "|", "^"]), b),
            lambda: "(unsigned long)(((%s)%s + 0u) %s %d)" % (ut[0], a, self.c([">>", "<<"]), self.r.randrange(min(ut[1], 32))),
            lambda: "(unsigned long)((%s)%s >> (%s & 7))" % (t, a, b),
            lambda: "(%s %s (%s & 63))" % (a, self.c([">>", "<<"]), b),
            lambda: "(unsigned long)(%s)%s" % (t, a),
            lambda: "((%s)%s %s (%s)%s ? %s : %s)" % (t, a, self.c(["<", ">", "<=", ">=", "==", "!="]), t, b, self.u(vs, d - 1), self.u(vs, d - 1)),
            lambda: "(unsigned long)((%s)%s %s (%s)%s)" % (t, a, self.c(["<", ">", "<=", ">=", "==", "!="]), t, b),
            lambda: "(unsigned long)((%s)%s %s ((%s)%s | 1))" % (ut[0], a, self.c(["/", "%"]), ut[0], b),
            lambda: "(unsigned long)((%s)%s %s %d)" % (t, a, self.c(["/", "%"]), self.c([3, 5, 7, 10, 16, 100, 127, 8])),
            lambda: "(~%s)" % a, lambda: "(- %s)" % a,
        ])()

    def args(self, k):
        return ", ".join("(unsigned long)%s" % self.c(CORNERS) for _ in range(k))

    def calls(self, f, k, times=6):
        return ["  ck(%s(%s));" % (f, self.args(k)) for _ in range(times)]

    # -- the families: each the program's text and its main's statements

    def flags(self):
        """flags and their consumers: overflow, carries through several words, double shifts, rotates, bit tests, counts"""
        out, main = [], []
        for _ in range(self.r.randint(2, 4)):
            f, vs, b = self.name("f"), ["a", "b", "c"], []
            for i in range(self.r.randint(2, 6)):
                t = self.c(INTS)[0]
                x, y = self.u(vs, 1), self.u(vs, 1)
                v = "v%d" % i
                b.append(self.c([
                    lambda: "  %s t%d; unsigned long %s = __builtin_%s_overflow((%s)%s, (%s)%s, &t%d); %s = %s * 3 + t%d;" % (t, i, v, self.c(["add", "sub", "mul"]), t, x, t, y, i, v, v, i),
                    lambda: "  unsigned long %s = %s; if ((%s)(%s %s %s) %s 0) %s ^= %s;" % (v, x, t, x, self.c(["+", "-", "&"]), y, self.c(["<", ">", "<=", "==", "!=", ">="]), v, y),
                    lambda: "  unsigned __int128 w%d = ((unsigned __int128)%s << 64 | %s) %s ((unsigned __int128)%s << 64 | %s); unsigned long %s = (unsigned long)(w%d >> 64) ^ (unsigned long)w%d;" % (
                        i, x, y, self.c(["+", "-"]), self.u(vs, 1), self.u(vs, 0), v, i, i),
                    lambda: "  unsigned long %s = %s; %s = %s << (%s & 63) | %s >> (-%s & 63);" % (v, x, v, v, "b", v, "b"),
                    lambda: "  unsigned %s_ = %s; unsigned long %s = %s_ >> %d | %s_ << %d;" % (v, x, v, v, i + 1, v, 31 - i),
                    lambda: "  unsigned long %s = (%s >> (%s & 63)) & 1 ? %s : %s;" % (v, x, y, self.u(vs, 1), self.u(vs, 1)),
                    lambda: "  unsigned long %s = %s; %s = __builtin_%s(%s);" % (v, x, v, self.c(["popcountl", "clzl", "ctzl", "ffsl", "parityl", "bswap64", "bswap32", "bswap16", "clz", "ctz", "clrsbl"]), v + " | 0x80000001" ),
                    lambda: "  unsigned long %s = %s; %s |= 1UL << (%s & 63); %s &= ~(1UL << (%s & 63)); %s ^= 1UL << %d;" % (v, x, v, y, v, "c", v, self.r.randrange(64)),
                    lambda: "  unsigned long %s = ((long)%s >> 63) + (%s != 0) - (%s < %s);" % (v, x, y, x, y),
                    lambda: "  unsigned long %s = 0; for (unsigned long k = %s & 15; k--; ) { %s += (%s ^ k) < %s; %s = %s >> 1 | %s << 63; }" % (v, x, v, y, "a", v, v, v),
                ])())
                vs.append(v)
            out += ["%sstatic unsigned long %s(unsigned long a, unsigned long b, unsigned long c) {" % (NI, f)] + b + ["  return %s ^ %s;" % (self.u(vs, 2), " ^ ".join(vs[3:])), "}"]
            main += self.calls(f, 3, 8)
        return out, main

    def swit(self):
        """switches: dense, sparse, over a range below 0, of a byte, in a loop with labels passed through, and gotos to a label's address"""
        out, main = [], []
        for _ in range(self.r.randint(1, 3)):
            f, k = self.name("sw"), self.r.random()
            t = self.c(["int", "unsigned", "long", "unsigned char", "signed char"])
            n = self.r.randint(4, 24)
            lo = 0 if t.startswith("unsigned") else self.c([0, 0, -5, 100, -120])
            if k < .55:
                keys = [lo + i for i in range(n) if self.r.random() < .85]
            elif k < .8:
                keys = sorted(set(self.r.randrange(0, 120) for _ in range(n)))
            else:
                keys = sorted(set([0, 1, 2, 3, 4, 5, 6, 90, 91, 92, 93, 94, 95, 96, 97]))
            goto = self.r.random() < .25
            loop = self.r.random() < .5
            b = ["  unsigned long r = b;", "  %s x = (%s)a;" % (t, t)]
            if goto:
                m = len(keys)
                b.append("  static const void *const lab[] = {%s};" % ", ".join("&&L%d" % i for i in range(m)))
                b += ["  int fuel = 20;", "  goto *lab[a %% %d];" % m]
                for i in range(m):
                    b.append("L%d: r = %s; if (fuel-- == 0) return r; goto *lab[(r >> 3) %% %d];" % (i, self.u(["r", "a", "b"], 1), m))
            else:
                if loop:
                    b.append("  for (int i = 0; i < 9; i++, x = (%s)(x + %d)) {" % (t, self.r.randint(1, 5)))
                b.append("  switch (x) {")
                for i, key in enumerate(keys):
                    same = self.r.random() < .15
                    b.append("  case %d: %s" % (key, "" if same and i + 1 < len(keys) else "r = %s;%s" % (self.u(["r", "a", "b"], 1), " break;" if self.r.random() < .8 else "")))
                b += ["  default: r += %d;" % self.r.randint(1, 99), "  }"]
                if loop:
                    b.append("  }")
            out += ["%sstatic unsigned long %s(unsigned long a, unsigned long b) {" % (NI, f)] + b + ["  return r;", "}"]
            a = self.name("i")
            main.append("  for (long %s = %d; %s < %d; %s++) ck(%s(%s, %s * 77));" % (a, lo - 2, a, lo + 30, a, f, a, a))
            main.append("  ck(%s(-1, 3)); ck(%s(1L << 40, 3)); ck(%s(1000, 3));" % (f, f, f))
        return out, main

    def record(self):
        """a struct's name and members, of the classes a call passes in registers, in vector registers, in both and in memory"""
        s = self.name("s")
        k = self.c([1, 2, 2, 3, 4, 6, 9])
        ms = [(self.c([x[0] for x in INTS] + ["float", "double", "float", "double"]), "m%d" % i, self.c([0, 0, 0, 0, 2, 3])) for i in range(k)]
        return s, ms, "struct %s { %s };" % (s, " ".join("%s %s%s;" % (t, m, "[%d]" % a if a else "") for t, m, a in ms))

    def structs2(self):
        """structs and many scalars by value: in registers, on the stack, returned in registers and in memory; calls that hand their own stack arguments on"""
        out, main = [], []
        rs = [self.record() for _ in range(self.r.randint(1, 3))]
        out += [x[2] for x in rs]
        fold = {}
        for s, ms, _ in rs:
            g = self.name("mk")
            out.append("%sstatic struct %s %s(unsigned long a) { struct %s z = {}; %s return z; }" % (NI, s, g, s, " ".join(
                "z.%s%s = (%s)(a * %d + %d);" % (m, "[%d]" % (a - 1) if a else "", "int" if t in ("float", "double") else t, 2 * i + 1, i) for i, (t, m, a) in enumerate(ms))))
            fold[s] = (g, lambda x, ms=ms: " + ".join("(unsigned long)(long)%s.%s%s * %d" % (x, m, "[%d]" % (a - 1) if a else "", i + 3) for i, (t, m, a) in enumerate(ms)))
        fs = []
        for _ in range(self.r.randint(2, 4)):
            f = self.name("f")
            ps = []
            for i in range(self.r.randint(2, 11)):
                ps.append(("struct " + self.c(rs)[0] if self.r.random() < .35 else self.c([x[0] for x in INTS] + ["double", "float"]), "a%d" % i))
            e = " ^ ".join("(%s)" % (fold[t[7:]][1](p) if t.startswith("struct") else "(unsigned long)(long)%s + %d" % (p, i)) for i, (t, p) in enumerate(ps))
            ret = self.c(["unsigned long", "unsigned long", "struct " + self.c(rs)[0], "double"])
            r = {"u": "return r;", "d": "return (double)(int)r;"}.get(ret[0]) or "return %s(r);" % fold[ret[7:]][0]
            tail = [g for g in fs if g[1] == ps and g[2] == ret]
            self.name("x")
            out.append("%sstatic %s %s(%s) { unsigned long r = %s; %s }" % (NI, ret, f, ", ".join("%s %s" % p for p in ps), e, r))
            fs.append((f, ps, ret))
            if self.r.random() < .7:
                # the same arguments handed on, some of them changed: a jump when the compiler takes it for one
                h = self.name("h")
                xs = [p if t.startswith("struct") or self.r.random() < .6 else "(%s)(%s + 1)" % (t, p) for t, p in ps]
                same = [i for i, (t, p) in enumerate(ps) if [q[0] for q in ps].count(t) > 1]
                if len(same) > 1 and self.r.random() < .6:
                    i = self.c(same)
                    j = self.c([j for j in same if ps[j][0] == ps[i][0]])
                    xs[i], xs[j] = xs[j], xs[i]
                out.append("%sstatic %s %s(%s) { if (h & 1) ck(7); return %s(%s); }" % (NI, ret, h, ", ".join("%s %s" % p for p in ps), f, ", ".join(xs)))
                fs.append((h, ps, ret))
        for f, ps, ret in fs:
            for _ in range(3):
                call = "%s(%s)" % (f, ", ".join("%s(%d)" % (fold[t[7:]][0], self.r.randrange(1, 9999)) if t.startswith("struct") else
                                                "(%s)%s" % (t, self.r.randrange(-100, 30000)) for t, _ in ps))
                if ret.startswith("struct"):
                    v = self.name("v")
                    main.append("  { %s %s = %s; ck(%s); }" % (ret, v, call, fold[ret[7:]][1](v)))
                else:
                    main.append("  %s(%s);" % ("ckd" if ret == "double" else "ck", call))
        return out, main

    def vect(self):
        """loops over arrays that gcc makes vector code of"""
        out, main = [], []
        n = self.c([16, 32, 37, 64])
        fl = [("float", 32), ("double", 64)]
        for _ in range(self.r.randint(2, 4)):
            f = self.name("v")
            t, w = self.c(INTS + fl)
            t2 = self.c(INTS + fl)[0]
            a, b, d = self.name("A"), self.name("B"), self.name("D")
            isf = t in ("float", "double")
            if isf and t2 not in ("int", "long", "float", "double"):
                t2 = "int"
            out += ["static %s %s[%d], %s[%d]; static %s %s[%d];" % (t, a, n, b, n, t2, d, n)]
            ops = ["d[i] = a[i] + b[i]", "d[i] = a[i] * b[i]", "d[i] = a[i] - b[i] * 3", "d[i] = a[i] > b[i] ? a[i] : b[i]", "d[i] = a[i] < b[i] ? 5 : d[i]", "d[i] = a[i]", "d[i] = a[n - 1 - i]",
                   "r += a[i]", "r += a[i] * b[i]", "r += a[i] < b[i]", "d[i] = 9", "a[i] = b[i]", "d[i] = d[i] + a[i]", "a[i] = a[i] < 0 ? -a[i] : a[i]", "a[i] = i", "d[i] = a[i] == b[i]", "a[i] = a[i & ~1] - b[i | 1]",
                   "if (i & 1) d[i] = a[i]; else d[i] = b[i]", "if (a[i] > m) m = a[i]", "a[i] += k", "if (2 * i + 1 < n) d[i] = a[2 * i] + a[2 * i + 1]", "if (4 * i + 3 < n) d[i] = a[4 * i + 2]"]
            if not isf:
                ops += ["d[i] = a[i] ^ b[i] | 3", "a[i] = a[i] >> %d" % self.r.randrange(w), "a[i] = a[i] << %d" % self.r.randrange(w), "a[i] = a[i] >> (b[i] & 7)", "d[i] = (a[i] + b[i] + 1) >> 1",
                        "r ^= a[i]", "a[i] = ~a[i] & b[i]", "a[i] = a[i] / %d" % self.c([3, 7, 10, 16]), "r += a[i] > b[i] ? a[i] - b[i] : b[i] - a[i]", "m |= a[i]", "a[i] = __builtin_bswap%d(a[i])" % max(16, w),
                        "a[i] = a[i] + b[i] < a[i] ? -1 : a[i] + b[i]", "d[i] = (int)a[i] * b[i] >> %d" % self.r.randrange(17)]
            else:
                ops += ["a[i] = a[i] / 3", "a[i] = __builtin_sqrt%s(a[i] < 0 ? -a[i] : a[i])" % ("f" if w == 32 else ""), "a[i] = __builtin_fabs(a[i])", "a[i] = __builtin_copysign%s(a[i], b[i])" % ("f" if w == 32 else "")]
            body = []
            for _ in range(self.r.randint(1, 4)):
                body.append("  for (int i = 0; i < n; i++) { %s; }" % "; ".join(self.r.sample(ops, self.c([1, 1, 1, 2]))))
            out += ["%sstatic unsigned long %s(%s *%s a, %s *%s b, %s *%s d, int n, %s k) {" % (NI, f, t, self.c(["", "restrict"]), t, self.c(["", "restrict"]), t2, self.c(["", "restrict"]), t), "  %s r = 0; %s m = 0;" % ("double" if isf else "unsigned long", t)] + body + ["  return (unsigned long)(long)r + (unsigned long)(long)m;", "}"]
            lim = "%% 100 - 50" if t2 in ("float", "double") or isf else ""
            lim = lim.replace("%%", "%")
            main.append("  for (int i = 0; i < %d; i++) { %s[i] = (%s)((int)(i * 2654435761u >> 7) %s); %s[i] = (%s)((int)(i * 40503u >> 3) %s); }" % (n, a, t, "% 50", b, t, "% 60 - 30"))
            main.append("  for (int i = 0; i < %d; i += %d) { ck(%s(%s, %s, %s, %s, 3)); }" % (3, 1, f, a, b, d, self.c([str(n), str(n), "%d - i" % n, "%d + i" % (n // 2)])))
            main.append("  for (int i = 0; i < %d; i++) { %s(%s[i]); %s(%s[i]); }" % (n, "ckd" if isf else "ck", a, "ckd" if t2 in ("float", "double") else "ck", d))
        return out, main

    def wide(self):
        """integers of 128 bits: products, quotients by libgcc, shifts, comparisons, conversions to and from floats"""
        out, main = [], []
        for _ in range(self.r.randint(2, 4)):
            f = self.name("w")
            s = self.c(["", "unsigned "])
            b = ["  %s__int128 x = (%s__int128)((unsigned __int128)a << 64 | b), y = (%s__int128)((unsigned __int128)c << 64 | d);" % (s, s, s), "  unsigned __int128 r = 0;"]
            for _ in range(self.r.randint(2, 6)):
                sh = self.c(["(d & 127)", str(self.r.randrange(128)), "64", "(b & 63)"])
                b.append("  " + self.c([
                    "r += x * y;", "r ^= (unsigned __int128)x + y;", "r -= x;", "r += (unsigned __int128)a * d;", "r ^= (__int128)(long)a * (long)c;", "r = r << %s ^ x;" % sh, "r += x >> %s;" % sh, "r ^= (unsigned __int128)x << %s;" % sh.replace("127", "125"),
                    "if (x < y) r++;", "if (x >= y) r ^= y;", "if (x == y) r += 5;", "r += x > 0;", "r = -r;", "r = ~r;", "r += (x / (y | 1)) ;" if s else "r += x / ((long)d >> 1 & ~2L | 1);",
                    "r ^= x %% (y | %d);" % self.r.randrange(1, 99) if s else "r ^= x % ((long)c >> 1 & ~2L | 1);", "ckd((double)x);", "ckd((float)(long)y);", "r += (unsigned __int128)(double)(b >> 3);", "x += 3;", "y = y >> 1;"]))
            out += ["%sstatic unsigned __int128 %s(unsigned long a, unsigned long b, unsigned long c, unsigned long d) {" % (NI, f)] + [x.replace("- x", "- (unsigned __int128)x").replace("x * y", "(unsigned __int128)x * (unsigned __int128)y").replace("x += 3", "x = (__int128)((unsigned __int128)x + 3)") for x in b] + ["  return r;", "}"]
            main += ["  ckw(%s(%s));" % (f, self.args(4)) for _ in range(8)]
        return out, main

    def atom(self):
        """atomic operations of one thread, of 1 to 8 bytes"""
        out, main = [], []
        for _ in range(self.r.randint(1, 3)):
            f = self.name("at")
            t = self.c(INTS)[0]
            g = self.name("G")
            out.append("static %s %s = %d;" % (t, g, self.r.randrange(100)))
            b = []
            for _ in range(self.r.randint(3, 8)):
                o = self.c(["__ATOMIC_RELAXED", "__ATOMIC_ACQUIRE", "__ATOMIC_SEQ_CST"])
                op = self.c(["add", "sub", "and", "or", "xor", "nand"])
                x = self.u(["a", "b", "r"], 1)
                b.append("  " + self.c([
                    "r += __atomic_fetch_%s(&%s, (%s)%s, %s);" % (op, g, t, x, o), "r ^= __atomic_%s_fetch(&%s, (%s)%s, %s);" % (op, g, t, x, o), "__atomic_fetch_%s(&%s, (%s)%s, %s);" % (op, g, t, x, o),
                    "r += __atomic_exchange_n(&%s, (%s)%s, %s);" % (g, t, x, o), "__atomic_store_n(&%s, (%s)%s, %s);" % (g, t, x, self.c(["__ATOMIC_RELAXED", "__ATOMIC_RELEASE", "__ATOMIC_SEQ_CST"])),
                    "r ^= __atomic_load_n(&%s, %s);" % (g, o), "{ %s e = (%s)%s; r += __atomic_compare_exchange_n(&%s, &e, (%s)r, 0, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED); r ^= e; }" % (t, t, self.c(["r", "a", g]), g, t),
                    "if (__atomic_sub_fetch(&%s, 1, __ATOMIC_SEQ_CST) == 0) r += 9;" % g, "if (__atomic_add_fetch(&%s, (%s)b, __ATOMIC_SEQ_CST) %s 0) r ^= 77;" % (g, t, self.c(["<", ">", "==", "<="])),
                    "if (__atomic_fetch_or(&%s, (%s)(1 << %d), __ATOMIC_SEQ_CST) & 1 << %d) r++;" % (g, t, self.r.randrange(7), self.r.randrange(7)), "__atomic_thread_fence(__ATOMIC_SEQ_CST);",
                    "{ static unsigned char q; r += __atomic_test_and_set(&q, __ATOMIC_ACQUIRE); if (b & 1) __atomic_clear(&q, __ATOMIC_RELEASE); }", "{ static unsigned long q; r ^= __atomic_fetch_and(&q, ~(1UL << (a & 63)), __ATOMIC_SEQ_CST) >> 3; q ^= b; }"]))
            out += ["%sstatic unsigned long %s(unsigned long a, unsigned long b) {" % (NI, f), "  unsigned long r = a;"] + b + ["  return r;", "}"]
            main += self.calls(f, 2, 6) + ["  ck(%s);" % g]
        return out, main

    def tails(self):
        """calls in tail position, through pointers and back and forth; leaves that keep arrays below the stack pointer; arrays of a size known when it runs"""
        out, main = [], []
        k = self.r.randint(2, 4)
        fs = [self.name("t") for _ in range(k)]
        ar = self.r.randint(2, 8)
        sig = ", ".join("unsigned long a%d" % i for i in range(ar))
        vs = ["a%d" % i for i in range(1, ar)]
        out += ["static unsigned long %s(%s);" % (f, sig) for f in fs]
        tab = self.name("tab")
        out.append("static unsigned long (*%s[%d])(%s) = {%s};" % (tab, k, sig, ", ".join(fs)))
        for f in fs:
            leaf = self.name("lf")
            z = self.r.randint(4, 15)
            out.append("%sstatic unsigned long %s(unsigned long a, unsigned long b) { %sunsigned long q[%d]; for (int i = 0; i < %d; i++) q[i] = a * i ^ b; q[a %% %d] += b; return q[b %% %d] + q[%d]; }" % (NI, leaf, self.c(["", "volatile "]), z, z, z, z, z - 1))
            call = "%s(%s)" % (self.c(fs + ["%s[(a%d >> 2) %% %d]" % (tab, ar - 1, k)] * 2), ", ".join(["a0 - 1"] + [self.u(vs, 1) for _ in vs]))
            mid = self.c(["", "ck(%s(%s, %s));" % (leaf, vs[0], vs[-1]), "%s += %s(%s, 3);" % (vs[0], leaf, vs[-1]),
                          "{ unsigned long y[(%s & 7) + 1]; for (int i = 0; i <= (%s & 7); i++) y[i] = i * %s; ck(y[%s & 7]); }" % ((vs[0],) * 2 + (vs[-1], vs[0]))])
            if "y[" in mid:
                mid = "{ int m = %s & 7; %s" % (vs[0], mid[2:].replace("(%s & 7)" % vs[0], "m").replace("%s & 7" % vs[0], "m"))
            out.append("%sstatic unsigned long %s(%s) { if (a0 == 0) return %s; %s if (%s & 1) return %s; return %s; }" % (
                NI, f, sig, self.u(vs, 1), mid, self.c(vs), call, "%s(%s)" % (self.c(fs), ", ".join(["a0 - 1"] + self.r.sample(vs, len(vs)))) if self.r.random() < .7 else call + " ^ 5"))
        main += ["  ck(%s(%d, %s));" % (self.c(fs), self.r.randint(0, 30), self.args(ar - 1)) for _ in range(6)]
        return out, main

    def nums(self):
        """floats of both formats at every corner: comparisons with a NaN, conversions out of range, signs, least and greatest, denormals"""
        out, main = [], []
        for _ in range(self.r.randint(2, 4)):
            f = self.name("n")
            t = self.c(["float", "double"])
            sf = "f" if t == "float" else ""
            b = []
            for _ in range(self.r.randint(3, 8)):
                x, y = self.c(["a", "b", "z"]), self.c(["a", "b", "z", "(%s)1.5" % t])
                it = self.c(INTS)[0]
                b.append("  " + self.c([
                    "z = %s %s %s;" % (x, self.c("+-*/"), y), "z += %s * %s;" % (x, y), "r = r * 3 + (%s %s %s);" % (x, self.c(["<", ">", "<=", ">=", "==", "!="]), y), "z = %s %s %s ? %s : %s;" % (x, self.c(["<", ">", "<=", ">="]), y, x, y),
                    "if (__builtin_isunordered(%s, %s)) r ^= 3;" % (x, y), "if (!(%s %s %s)) r += 11;" % (x, self.c(["<", ">", "<=", ">="]), y), "z = __builtin_fabs%s(%s);" % (sf, x), "z = __builtin_copysign%s(%s, %s);" % (sf, x, y),
                    "z = -%s;" % x, "if (%s > %s && %s < 100) r += (%s)%s;" % (x, "-1" if it.startswith("unsigned") else "-100", x, it, x), "r ^= (unsigned long)(%s > -1e18 && %s < 1e18 ? (long)%s : 4);" % (x, x, x), "r += %s >= 0 && %s < 1.8e19 ? (unsigned long)%s : 1;" % (x, x, x),
                    "z = (%s)(%s)(r >> 3);" % (t, it), "z = (%s)(unsigned long)r;" % t, "z = (%s)(float)%s;" % (t, x), "z = (%s)(double)%s * (double)%s;" % (t, x, y), "z = __builtin_sqrt%s(__builtin_fabs%s(%s));" % (sf, sf, x),
                    "r += __builtin_signbit(%s) != 0;" % x, "r += __builtin_isnan(%s) + 2 * __builtin_isinf_sign(%s);" % (x, x), "if (__builtin_isgreater(%s, %s)) z = %s;" % (x, y, y), "r += __builtin_lrint%s(%s < 1e9%s && %s > -1e9%s ? %s : 1);" % (sf, x, sf, x, sf, x),
                    "{ union { %s f; %s i; } q = { %s }; q.i ^= 1; z = q.f; }" % (t, "int" if sf else "long", x)]))
            out += ["%sstatic %s %s(%s a, %s b, unsigned long r) {" % (NI, t, f, t, t), "  %s z = a;" % t] + b + ["  ck(r);", "  return z;", "}"]
            main += ["  ckd(%s((%s)%s, (%s)%s, %s));" % (f, t, self.c(FLOATS), t, self.c(FLOATS), self.args(1)) for _ in range(12)]
        return out, main

    def cold(self):
        """paths a compiler takes for seldom gone, kept in a part of their own, copies and fills of every size, and loops with several ends"""
        out, main = [], []
        g = self.name("G")
        n = self.c([24, 64, 200, 300])
        out.append("static unsigned char %s[2][%d];" % (g, n + 40))
        rare = self.name("rare")
        out.append("static __attribute__((noinline, cold)) unsigned long %s(unsigned long a, unsigned long b) { ck(a); return a * 3 ^ b; }" % rare)
        for _ in range(self.r.randint(2, 4)):
            f, b = self.name("c"), []
            vs = ["a", "b", "r"]
            for _ in range(self.r.randint(3, 7)):
                x, y = self.u(vs, 1), self.u(vs, 1)
                k = self.c([1, 2, 3, 4, 5, 7, 8, 9, 12, 15, 16, 17, 24, 31, 32, 33, 47, 63, 64, 65, 100, 127, 128, 199, 200, 256])
                k = min(k, n)
                t, t2 = self.c(INTS)[0], self.c(UINTS)[0]
                b.append("  " + self.c([
                    lambda: "if (__builtin_expect((%s)%s %s (%s)%s, 0)) r ^= %s(%s, r);" % (t, x, self.c(["<", ">", "==", "<="]), t, y, rare, y),
                    lambda: "if ((%s)%s %s %d) { r += %s(r, %s); if (%s & 1) return r; }" % (t, x, self.c(["<", ">", "=="]), self.r.randrange(-9, 99), rare, y, self.c(vs)),
                    lambda: "__builtin_memcpy(%s[0] + (%s & 31), %s[1] + (%s & 31), %d);" % (g, x, g, y, k),
                    lambda: "__builtin_memset(%s[%d] + (%s & 31), %s, %d);" % (g, self.r.randrange(2), x, self.c(["0", "(int)" + y, "0x5a"]), k),
                    lambda: "__builtin_memmove(%s[0] + (%s & 31), %s[0] + (%s & 31), %d);" % (g, x, g, y, k),
                    lambda: "r += __builtin_memcmp(%s[0] + (%s & 31), %s[1] + (%s & 31), %d) %s 0;" % (g, x, g, y, k, self.c(["<", "==", ">", "!="])),
                    lambda: "__builtin_memcpy(%s[1] + (%s & 31), %s[0], (%s) %% %d);" % (g, x, g, y, k + 1),
                    lambda: "{ struct { unsigned char x[%d]; } q, z = { { 1 } }; __builtin_memcpy(&q, %s[0], sizeof q); q.x[%s %% %d] ^= r; z = q; r ^= z.x[%s %% %d]; }" % (k, g, x, k, y, k),
                    lambda: "for (%s i = 0; i < (%s & 63); i++) { if (%s[0][i] == (unsigned char)%s) { r += i; break; } if (%s[1][i] > 250) goto out; r = r * 5 + %s[0][i]; }" % (t2, x, g, self.c(vs), g, g),
                    lambda: "for (int i = 0; i < %d; i++) %s[%d][i] = (unsigned char)(%s >> (i & 7));" % (n, g, self.r.randrange(2), self.c(vs)),
                    lambda: "AT(%s, %s[0] + (%s & 31)) %s= %s;" % (t2, g, x, self.c(["", "+", "^", "|", "&", "-"]), y),
                    lambda: "do { r = r >> 1 ^ (-(r & 1) & 0x%xu); } while (r & %d);" % (0xedb88320, self.c([1, 3, 12])),
                    lambda: "if (%s & 1) __builtin_memset(%s[0], 0, %d); else if (%s & 2) { if (r == 77) __builtin_trap(); }" % (x, g, n, y),
                ])())
            out += ["%sstatic unsigned long %s(unsigned long a, unsigned long b) {" % (NI, f), "  unsigned long r = a ^ b;"] + b + ["out:", "  return r;", "}"]
            main += self.calls(f, 2, 8)
        main.append("  for (int i = 0; i < %d; i++) { ck(%s[0][i]); ck(%s[1][i]); }" % (n + 40, g, g))
        return out, main

    def places(self):
        """addresses of code kept in data: a switch some of whose cases are seldom gone, labels kept as differences, functions in packed tables, on the stack and in unions"""
        out, main = [], []
        rare = self.name("rare")
        out.append("static __attribute__((noinline, cold)) unsigned long %s(unsigned long a, unsigned long b) { ck(a); return a * 3 ^ b; }" % rare)
        fs = [self.name("g") for _ in range(self.r.randint(3, 6))]
        for f in fs:
            out.append("%sstatic unsigned long %s(unsigned long a, unsigned long b) { return %s; }" % (NI, f, self.u(["a", "b"], 2)))
        for _ in range(self.r.randint(2, 4)):
            f, j, t = self.name("f"), self.r.randrange(6), self.name("t")
            b = ["  unsigned long r = b;"]
            if j <= 1:
                n = self.r.randint(5, 14)
                b.append("  switch (a) {" if j else "  switch ((unsigned char)a) {")
                for i in range(n):
                    b.append("  case %d: r = %s; %s" % (i, "%s(%s, r)" % (rare, self.u(["a", "r"], 1)) if self.r.random() < .4 else self.u(["a", "b", "r"], 1), "break;" if self.r.random() < .8 else ""))
                b.append("  default: r++; }")
            elif j == 2:
                n = self.r.randint(3, 8)
                b.append("  static const int tab[] = {%s};" % ", ".join("&&L%d - &&L0" % i for i in range(n)))
                b += ["  int fuel = 12;", "  goto *(&&L0 + tab[a %% %d]);" % n]
                for i in range(n):
                    b.append("L%d: r = %s; if (fuel-- == 0) return r; goto *(&&L0 + tab[(r >> 3) %% %d]);" % (i, self.u(["r", "a", "b"], 1), n))
            elif j == 3:
                k = self.c(["char", "short", "int"])
                out.append("static %sstruct __attribute__((packed)) { %s c; unsigned long (*f)(unsigned long, unsigned long); } %s[] = {%s};" % (self.c(["", "const "]), k, t, ", ".join("{%d, %s}" % (i, x) for i, x in enumerate(fs))))
                b.append("  r = %s[a %% %d].f(a, b) + %s[a %% %d].c;" % (t, len(fs), t, len(fs)))
            elif j == 4:
                b.append("  unsigned long (*tab[])(unsigned long, unsigned long) = {%s};" % ", ".join(self.c(fs) for _ in range(self.c([2, 4, 5]))))
                b.append("  %sfor (int i = 0; i < 3; i++) r = tab[(r ^ a) %% (sizeof tab / sizeof *tab)](r, i);" % self.c(["", "tab[b % 2] = " + fs[0] + "; "]))
            else:
                b.append("  unsigned long (*q)(unsigned long, unsigned long) = a & 1 ? %s : b & 1 ? %s : %s;" % (fs[0], fs[1], fs[2]))
                b.append("  union { unsigned long (*f)(unsigned long, unsigned long); unsigned v[2]; } z = { q };")
                b.append("  z.v[1] ^= (unsigned)a; %s z.v[1] ^= (unsigned)a; r = z.f(b, a); r += z.f == %s;" % (self.c(["ck(3);", ""]), fs[1]))
            out += ["%sstatic unsigned long %s(unsigned long a, unsigned long b) {" % (NI, f)] + b + ["  return r;", "}"]
            i = self.name("i")
            main.append("  for (long %s = 0; %s < 20; %s++) ck(%s(%s, %s * 77 + %d));" % (i, i, i, f, i, i, self.r.randrange(9)))
        return out, main

    def musl(self):
        """functions of musl's libc.a as Alpine compiled them, of random arguments: mathematics, strings, sorting, numbers"""
        d1 = "sin cos tan asin acos atan sinh cosh tanh asinh acosh atanh exp exp2 exp10 expm1 log log2 log10 log1p sqrt cbrt ceil floor trunc round rint fabs erf erfc tgamma lgamma j0 j1 y0 y1 logb".split()
        d2 = "pow atan2 fmod hypot remainder copysign nextafter fdim fmax fmin".split()
        dv = lambda: self.c([self.c(FLOATS), self.c(FLOATS), "%.17g" % self.r.uniform(-10, 10), "%.17g" % (self.r.uniform(-1, 1) * 10.0 ** self.r.randint(-20, 20)), "%.17g" % self.r.uniform(-800, 800), str(float(self.r.randint(-40, 40)))])
        word = lambda: '"%s"' % "".join(self.c("aAbBzZ 0129-+,.") for _ in range(self.c([0, 1, 3, 7, 8, 9, 15, 16, 17, 30, 40])))
        k, sg = lambda: str(self.r.randrange(45)), lambda x: "%s < 0 ? -1ull : %s > 0" % (x, x)
        at = lambda e: "{ char *q = %s; ck(q ? strlen(q) : 99); }" % e
        out, main = ["static int %scmp(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return x < y ? -1 : x > y; }" % self.pre,
                     "static int %swords[80];" % self.pre, "static char %sbuf[400];" % self.pre], []
        B, W = self.pre + "buf", self.pre + "words"
        for _ in range(self.r.randint(18, 30)):
            j = self.r.random()
            if j < .5:
                sf = self.c(["", "", "f"])
                ty = "float" if sf else "double"
                f, g = self.c(d1) + sf, self.c(d2) + sf
                x, y = "(volatile %s){%s}" % (ty, dv()), "(volatile %s){%s}" % (ty, dv())
                main.append("  " + self.c(["ckd(%s(%s));" % (f, x)] * 5 + ["ckd(%s(%s, %s));" % (g, x, y)] * 4 + [
                    "ckd(%s%s(%s, %d));" % (self.c(["ldexp", "scalbn"]), sf, x, self.r.randint(-1100, 1100)), "{ int e = 0; ckd(frexp%s(%s, &e)); ck(e); }" % (sf, x), "{ %s i; ckd(modf%s(%s, &i)); ckd(i); }" % (ty, sf, x),
                    "{ int q = 0; ckd(remquo%s(%s, %s, &q)); ck(q & 7); }" % (sf, x, y), "ckd(%s%s(%d, %s));" % (self.c(["jn", "yn"]), sf, self.r.randint(-4, 9), x), "ck(ilogb%s(%s));" % (sf, x), "{ %s a, b; sincos%s(%s, &a, &b); ckd(a); ckd(b); }" % (ty, sf, x)]))
            else:
                a, b = word(), word()
                main.append("  " + self.c([
                    lambda: "{ int r = %s; ck(%s); }" % (self.c(["strcmp(%s, %s)", "strcasecmp(%s, %s)", "strverscmp(%s, %s)"]) % (a, b), sg("r")), lambda: "{ int r = %s(%s, %s, %s); ck(%s); }" % (self.c(["strncmp", "strncasecmp"]), a, b, k(), sg("r")),
                    lambda: at("%s(%s, '%s')" % (self.c(["strchr", "strrchr", "strchrnul"]), a, self.c("aZ0"))), lambda: at("strstr(%s, %s)" % (a, self.c(['"a"', '"bB"', '"0a"', '""', b]))), lambda: at("strpbrk(%s, %s)" % (a, b)),
                    lambda: "ck(strspn(%s, %s) + 100 * strcspn(%s, %s));" % (a, b, b, a), lambda: "strcpy(%s, %s); strcat(%s, %s); ck(strlen(%s));" % (B, a, B, b, B), lambda: "strncpy(%s, %s, %s); strncat(%s, %s, %s);" % (B, a, k(), B, b, k()),
                    lambda: "memmove(%s + %s, %s + %s, %d);" % (B, k(), B, k(), self.r.randrange(300)), lambda: "memset(%s + %s, %s, %d);" % (B, k(), k(), self.r.randrange(300)), lambda: "memcpy(%s + %s, %s + 200, %d);" % (B, k(), B, self.r.randrange(150)),
                    lambda: "ck(memcmp(%s + %s, %s + %s, %s) > 0);" % (B, k(), B, k(), k()), lambda: "{ char *q = memchr(%s, %s, 300); ck(q ? q - %s : 999); q = memrchr(%s, 'a', 300); ck(q ? q - %s : 999); }" % (B, k(), B, B, B),
                    lambda: "ck(strlcpy(%s, %s, %s)); ck(strlcat(%s, %s, %s));" % (B, a, str(1 + int(k())), B, b, str(50 + int(k()))), lambda: "ck(atoi(%s)); ck(atol(%s)); ck(abs(%s - 20));" % ('"%d"' % self.r.randint(-10**9, 10**9), '" %+d"' % self.r.randint(-10**17, 10**17), k()),
                    lambda: "for (int i = 0; i < 80; i++) %s[i] = i * %du %% 1009 - 500; qsort(%s, %d, 4, %scmp); { int key = %s[%s]; int *q = bsearch(&key, %s, 20, 4, %scmp); ck(q ? q - %s : 999); }" % (W, self.r.randrange(1, 1 << 30) | 1, W, self.r.randrange(2, 80), self.pre, W, self.r.randrange(20), W, self.pre, W),
                    lambda: "{ ldiv_t q = ldiv(%d, %d); ck(q.quot); ck(q.rem); }" % (self.r.randint(-10**12, 10**12), self.r.randint(1, 10**6)), lambda: "for (int i = 0; i < 128; i++) { ck(isalpha(i) + 2 * !!isdigit(i) + 4 * !!isspace(i) + 8 * !!ispunct(i) + toupper(i) * 16); }",
                    lambda: "{ char t[64]; strcpy(t, %s); char *s = 0, *q = strtok_r(t, %s, &s); while (q) { ck(strlen(q)); q = strtok_r(0, \"-,\", &s); } }" % (a, self.c(['" "', '"aA"', '"0"'])),
                    lambda: "ck(ffsl(%s)); ck(a64l(\"zA%s\"));" % (k(), k()), lambda: "{ unsigned s = %s; ck(rand_r(&s)); unsigned short x[3] = {1, 2, %s}; ck(nrand48(x)); ck(jrand48(x)); ckd(erand48(x)); }" % (k(), k()),
                    lambda: "{ char t[128]; char *q = __crypt_%s; ck(q ? strlen(q) : 0); if (q) for (int i = 0; q[i]; i++) ck(q[i]); }" % self.c(['md5(%s, "$1$ab%s$", t)' % (a, k()), 'des(%s, "ab", t)' % a]),
                    lambda: "ck(wcslen(L%s)); ck(wcscmp(L%s, L%s) > 0); { wchar_t *q = wcschr(L%s, L'a'); ck(q ? wcslen(q) : 99); }" % (a, a, b, b),
                ])())
        main.append("  for (int i = 0; i < 400; i++) ck(%s[i]);" % B)
        main.append("  for (int i = 0; i < 80; i++) ck(%s[i]);" % W)
        return out, main

    def program(self):
        out, main = getattr(self, self.family)()
        pts, x = [], 0
        for i, l in enumerate(main):
            pts.append(l)
            if i % 4 == 3:
                x += 1
                pts.append("  pt(%d, %d);" % (self.seed, x))
        return ["/* seed %d, family %s */" % (self.seed, self.family)] + out + ["static void %smain(void) {" % self.pre] + pts + ["  pt(%d, 99);" % self.seed, "}"]


MACH = ["flags", "swit", "structs2", "vect", "wide", "atom", "tails", "nums"]  # allmach's, whose seeds the arm64 set has
MORE = ["cold", "musl", "places"]
Plain = gen.Gen


def program_of(seed, family, trace=False):
    if family == "allmach":
        family = MACH[seed % len(MACH)]
    p = Mach(seed, family) if family in MACH + MORE else Plain(seed, family, trace)
    lines = "\n".join(p.program()).split("\n")
    # a program's main keeps its name in the executable, so that an address names its program
    p.program = lambda: ["__attribute__((noinline)) " + l if l.startswith("static void p%d_main(void)" % seed) else l for l in lines]
    return p


def where(path, at):
    """the name of the function symbol of the ELF executable PATH that holds the address AT"""
    with open(path, "rb") as f:
        b = f.read()
    off, n = struct.unpack_from("<Q", b, 40)[0], struct.unpack_from("<H", b, 60)[0]
    hs = [struct.unpack_from("<IIQQQQIIQQ", b, off + 64 * i) for i in range(n)]
    for h in hs:
        if h[1] == 2:
            strs = hs[h[6]][4]
            for k in range(h[4], h[4] + h[5], 24):
                nm, info, _, _, v, size = struct.unpack_from("<IBBHQQ", b, k)
                if info & 15 == 2 and v <= at < v + max(size, 1):
                    return b[strs + nm:b.index(b"\0", strs + nm)].decode()
    return "-"


if __name__ == "__main__":
    if sys.argv[1:2] == ["--where"]:
        print(where(sys.argv[2], int(sys.argv[3], 16)))
        sys.exit(0)
    gen.HEAD = ("#define _GNU_SOURCE\n#define MUSL\n" if "musl" in sys.argv else "") + RUNTIME
    gen.Gen = program_of
    gen.FAMILIES = gen.FAMILIES + MACH + MORE + ["allmach"]
    sys.exit(gen.main())
