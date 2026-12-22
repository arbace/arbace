/* rust-tools-1222 (doc/core/SPEC.md §15.6.7): the spellings c2r's last pass tidies, each where its meaning could be lost: a
   tail's returns their values (through if, else, switch, a block, and the exits that free an alloca's or an array's block), a
   void function's tail return after an effect, jumps that end a block, a static mut's member and element read, written and
   both, a cast to the operand's own type (a bit-field of its unit's type, alloca, a 128-bit overflow), an
   unsafe block round nothing unsafe, a union's member stored. Its status: 42.
   Its text, a rule a line: c2r-tidy: COUNT TEXT, the lines of its Rust that hold TEXT (c2r_tidy_pin); the control leaves the
   rules out (C2R_FAULT=tidy), and each line must be refused. */
/* c2r-tidy: 1 return; */
/* c2r-tidy: 1 break 'l1; */
/* c2r-tidy: 0 *&raw mut */
/* c2r-tidy: 0 as *mut u8 as *mut i8 */
/* c2r-tidy: 0 & 1099511627775u64) as u64 */
/* c2r-tidy: 1 let v: *mut i32 = c2r_rt::vla( */
/* c2r-tidy: 1 u.f = f; */
/* c2r-tidy: 1 let c2r_r2 = c2r_e1; */
struct B { unsigned long lo : 3, mid : 40; long hi : 21; };
struct P { int x, y; int v[4]; };
static struct P sp = { 1, 2, { 3, 4, 5, 6 } };
static int trace, table[4] = { 1, 2, 3, 4 };
__attribute__((noinline)) static int step(int n) { trace = trace * 10 + n; return n; }
__attribute__((noinline)) static int pick(int a, int b) { if (a > b) { return step(a); } else if (a == b) { return 0; } else { step(1); return step(b); } }
__attribute__((noinline)) static int arms(int k) {
  switch (k) { case 0: return 5; case 1: step(2); return 6; case 2: k++; break; default: return 7; }
  return k;
}
__attribute__((noinline)) static void quiet(int n) { if (n > 2) { step(3); return; } else { if (n == 1) return; step(4); } }
__attribute__((noinline)) static void last(int n) { table[n & 3] += step(n); return; }
__attribute__((noinline)) static int loops(int n) {
  int s = 0;
  for (int i = 0; ; i++) { if (i == n) break; if (i & 1) { s += 10; continue; } for (;;) { s++; if (s % 3) break; else continue; } }
  return s;
}
__attribute__((noinline)) static int frame(int n) {
  char *p = __builtin_alloca(16); int v[n];
  p[0] = (char) n; v[n - 1] = 3;
  if (n > 3) return p[0] + v[n - 1]; else return p[0] * v[n - 1];
}
__attribute__((noinline)) static int parts(int i) { sp.x += sp.y; sp.v[i & 3] = sp.v[(i + 1) & 3] + sp.x; int *q = &sp.v[1]; *q += 1; return sp.v[1] + sp.v[i & 3]; }
__attribute__((noinline)) static int bits(struct B b) { unsigned long m = b.mid; m += 5; b.mid = m; m = b.mid; int h = b.hi, l = b.lo; b.hi = -h; h = b.hi; return (int) m + h + l; }
__attribute__((noinline)) static int wide(long a) { __int128 r; int o = __builtin_mul_overflow(a, 1, &r); return o + (int) r; }
union U { unsigned u; float f; };
__attribute__((noinline)) static unsigned stored(float f) { union U u = { 0 }; u.f = f; return u.u >> 23; }
int main(void) {
  int t = 0;
  t += pick(3, 2) == 3 && pick(2, 2) == 0 && pick(4, 5) == 5 && trace == 315;
  t += arms(0) == 5 && arms(1) == 6 && arms(2) == 3 && arms(9) == 7;
  quiet(1); quiet(2); quiet(3); t += trace == 315243;
  last(6); t += table[2] == 9 && table[1] == 2;
  t += loops(4) == 23; t += frame(5) == 8 && frame(2) == 6;
  t += parts(1) == 18 && sp.x == 3;
  struct B b = { 2, 10, -4 }; t += bits(b) == 21; t += wide(7) == 7; t += stored(1.0f) == 127;
  return t == 10 ? 42 : t;
}
