/* cr12-regs-1222 (doc/core/BACKEND-PILOT.md §30.4): the register allocator's judge. Each letter of the first argument is one
   function, each with loops whose variables are worth registers and one thing that goes wrong when a rule is broken; the status
   is a number computed from its result. No argument runs them all. */

typedef unsigned long long U;
typedef double D;
static int fold(U x) { x ^= x >> 32; x ^= x >> 16; return (int)((x & 0xffff) % 241) + 1; }
static int foldd(D x) { union { D d; U u; } v; v.d = x; return fold(v.u * 0x9e3779b97f4a7c15ull); }

/* s: a slow path (a NaN's) in a loop: every register stored before the step and loaded after it, integers and floats */
static int slow(int n) {
  D zero = 0, nan, s = 1, t = 0;
  int i, a = 1, b = 7;
  volatile D q = 0;
  nan = q / zero;
  for (i = 0; i < n; i++) {
    D m = i % 3 ? s * 1.25 : nan * s;
    if (m == m) t += m;
    s = s * 0.5 + i;
    a = a * 3 + b; b ^= a >> 2;
  }
  return (foldd(t + s) + fold(a) + fold(b)) % 250;
}

/* c: a call in a loop: the callee's registers are the caller's */
static int callee(int x) { int i, r = x, k = 3, m = 5; for (i = 0; i < 3; i++) { r = r * k + m; k += r & 1; m ^= r; } return r; }
static D fcallee(D x) { D a = 1, b = x; int i; for (i = 0; i < 2; i++) { a = a * 0.5 + b; b = b * 0.75 - a; } return a; }
static int calls(int n) {
  int i, a = 1, b = 2, c = 3; D x = 1, y = 2;
  for (i = 0; i < n; i++) {
    a = a * 5 + b; a ^= c; a += i; a = a * 3 - b; a ^= a >> 3; a += c;
    x = x * 0.5 + y; x = x + a % 7; x = x * 0.25 - y; x = x + 1; x = x * 1.5;
    b += callee(a);
    y = fcallee(x);
    a += b; a ^= i; a = a * 7 + c; a += b;
    x = x + y; x = x * 0.5; x = x - y; x = x + 2;
    c ^= a;
  }
  return (fold(a) + fold(b) + fold(c) + foldd(x + y)) % 250;
}

/* y: a loop past the poll's countdown: the yield's resume loads what the loop's top expects */
static int yields(int n) {
  int i; U a = 1, b = 3; D x = 0.5;
  for (i = 0; i < n; i++) { a = a * 6364136223846793005ull + b; b ^= a >> 7; x = x * 0.999 + (int)(a & 15); }
  return (fold(a) + fold(b) + foldd(x)) % 250;
}

/* g: gotos: out of two loops, back to a label in a loop, a label the outside jumps into, continue and break in a switch */
static int gotos(int n) {
  int i, j, a = 1, b = 0, c = 5, turns = 0;
again:
  for (i = 0; i < n; i++) {
    for (j = 0; j < 9; j++) {
      a = a * 3 + j; b += a & 7; c ^= b;
      if ((a & 63) == 21) goto out;
      switch (a & 3) { case 0: b++; continue; case 1: c += 2; break; case 2: b ^= c; default: c--; }
      b += c & 1;
    }
    c += i;
  }
out:
  a = a * 7 + c; b ^= i + j;
  if (++turns < 6) goto again;
  j = 0;
  for (i = 0; i < 40; i++) {
    int k = 0;
back:
    k++; a += k * i; b = b * 5 + a;
    if (k < (i & 7)) goto back;
    j += k;
  }
  i = a & 7;
  switch (i & 3) { /* Duff's device: the loop entered in its middle */
    case 0: do { a = a * 3 + 1; b += a;
    case 3: a ^= b; c++;
    case 2: b = b * 3 + c;
    case 1: c ^= a; } while (++i < 30);
  }
  return (fold(a) + fold(b) + fold(c) + j) % 250;
}

/* a: a copy of a variable read before the variable is written, used after */
static int copies(int n) {
  int i, x = 3, y = 4, z = 0; D p = 1, q = 2, r = 0;
  for (i = 0; i < n; i++) {
    z += x - (x = y + i);
    z ^= y + (y = x ^ z);
    { int t = x; x = y; y = t; }
    r += p - (p = q + 0.25);
    { D t = p; p = q * 0.5; q = t * 0.75; }
    z += i++ * i;
  }
  return (fold(x) + fold(y) + fold(z) + foldd(p + q + r)) % 250;
}

/* v: more variables than registers, in nested loops, and expressions deeper than the temporaries */
static int vars(int n) {
  int i, j, k, a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7; U s = 0;
  D p = 1, q = 2, r = 3, t = 4, u = 5, v = 6, w = 7, x = 8, y = 9;
  for (i = 1; i < n; i++) {
    a += b * i; b ^= c; c = c * 3 + d;
    for (j = 1; j < 6; j++) {
      d = d + e * j; e ^= f; f = f * 5 + a;
      for (k = 1; k < 5; k++) {
        g = g * 3 + k; s += g ^ (U)(a + (b ^ (c + (d ^ (e + (f ^ (g + (a * (b + (c * (d + e / (k + (i / j)))))))))))));
        s ^= (U)((a / k) % (i + j) + (b / (k + i)) * ((c % (j + k)) + d / (i * j + k)));
        p = p * 0.5 + q; q = q * 0.25 + r; r = (r + p) * 0.5; x = x * 0.5 + (p * q - r * (t + u * (v - w * (p + q * (r - 1)))) * 0.0001);
      }
      t = t * 0.5 + x; u = u * 0.5 + t; v = v * 0.25 + p;
    }
    w = w * 0.5 + v; y = y * 0.5 + w;
  }
  return (fold(s) + fold(a ^ b ^ c) + fold(d + e + f + g) + foldd(p + q + r + t) + foldd(u + v + w + x + y)) % 250;
}

/* p: a variable written through a pointer in a loop that also reads it by its name */
static int ptr(int n) {
  int i, x = 1, s = 0, *p = &x; D z = 1, w = 0, *q = &z;
  for (i = 0; i < n; i++) { *p = *p * 3 + i; s += x; x ^= s; s ^= *p; *q = *q * 0.5 + i; w += z; z = z + 1; w = w * 0.5 + *q; }
  return (fold(x) + fold(s) + foldd(w + z)) % 250;
}

/* l: values through control: conditions, && and ||, ?: of both classes, a statement's value */
static int logic(int n) {
  int i, a = 5, b = 9, c = 0; D x = 0.5, y = 1.5;
  for (i = 0; i < n; i++) {
    c += (a > b && (b & 1)) || (i & a) == 3;
    a = (a & 1 ? a * 3 + 1 : a >> 1) + (b ?: 7);
    x = (x > 3 ? x * 0.25 : x + y) + (i & 1 ? 0.5 : 0.25);
    b ^= ({ int t = a + i; while (t > 60) t = t / 3 - 5; t; });
    y = i % 5 ? y * 0.5 + x : y;
    if (a > 9000 || !(b & 31)) { a -= 8000; b++; }
    c ^= x < y ? 1 : 1 && a;
  }
  return (fold(a) + fold(b) + fold(c) + foldd(x + y)) % 250;
}

/* r: a return from inside a loop, of a variable, and recursion from one */
static int ret(int n) {
  int i, a = n, b = 1;
  for (i = 0;; i++) {
    a = a * 5 + i; b += a & 15; b ^= i;
    if ((a & 1023) == 77 || i > 300) return b + (n > 0 ? ret(n - 1) : 0);
    if (i % 100 == 99 && n > 2) b += ret(n - 3) & 7;
  }
}
static D retd(int n) { D a = n, b = 1; int i; for (i = 0;; i++) { a = a * 0.5 + b; b = b + 0.125; if (i > n) return a; } }

/* i: a computed goto's function: no loop of it has registers */
static int computed(int n) {
  static void *t[] = {&&one, &&two, &&end}; int i, a = 1, b = 0;
  for (i = 0; i < n; i++) { a = a * 3 + b; goto *t[a % 7 == 0 ? 2 : a & 1]; one: b += a; continue; two: b ^= i; continue; end: b += 3; }
  return (fold(a) + fold(b)) % 250;
}

/* b: loops of jumps alone, as LLVM's crops raise them: the body one region; a call, a slow path and yields in it, a loop inside
   left by a jump, a return from its middle */
static int blocks(int n) {
  int i = 0, j, k, a = 1, b = 3; D x = 0.5, y = 0, zero = 0; volatile D q = 0;
top:
  j = 0;
mid:
  a = a * 5 + j; b ^= a >> 3; x = x * 0.75 + (a & 15); y = y + x * 0.5;
  if (++j < 40) goto mid;
  if (i % 97 == 5 && i < 900) { /* a step starts the poll's countdown again: later turns yield */ D m = q / zero; if (m == m) y += 1; b += a; }
  if (i % 61 == 7) b += callee(a);
  for (k = 0; k < 6; k++) { a ^= b + k; b = b * 3 + a; x += k; if ((a & 7) == 3) goto next; y -= 0.25; }
  a += k;
next:
  b += k;
  if (++i < n) goto top;
  if (n < 5) return fold(a);
  return (fold(a) + fold(b) + foldd(x + y)) % 250;
}

/* h: calls through pointers in a loop: to one of several functions, and to one whose prototype is not the call's (its step, off the
   candidates' end); quotients and remainders by constants, whose traps need no test; addresses in every window, by a pointer made
   here, given, and loaded; a condition's compare with stores between it and its branch */
static int ha(int x) { return x * 3 + 1; }
static int hb(int x) { return x ^ 0x55; }
static int hc(int x, int y) { return x - y * 2; }
static int hd(int x) { return x / 7 - 1; }
static int (*volatile hs[3])(int) = { ha, hb, hd };
static int (*volatile ht[2])(int, int) = { hc, (int (*)(int, int))ha }; /* ha with an argument more, as musl calls main */
static long hq(long x) { return x / 2 + x % 2 * 3 + x / 8 + x % 8 + x / 1 + x % 1 + x / -8 + x % -8 + x / 10 + x % 10 + x / -1 + x % -1; }
static unsigned long hu(unsigned long x) { return x / 2 + x % 2 + x / 64 + x % 64 + x / 10 + x % 10 + x / 1 + x % 1 + x / -1ul + x % -1ul; }
static int hw(int x) { return x / 2 + x % 2 * 5 + x / 16 + x % 16 + x / 3 + x % 3 + x / 1073741824 + x % 1073741824; }
static unsigned hv(unsigned x) { return x / 2 + x % 2 * 5 + x / 16 + x % 16 + x / 3 + x % 3 + x / 0x80000000u + x % 0x80000000u + x / 0xffffffffu; }
static int hdata[16];
static const int hro[4] = { 3, 1, 4, 1 };
static int hsum(const int *p, int n) { int i, s = 0; for (i = 0; i < n; i++) s += p[i]; return s; }
static int pointers(int n) {
  int i, a = 1, b = 0, c = 0, here[16], *where, *held[3];
  long q = 0; unsigned long u = 0;
  held[0] = here; held[1] = hdata; held[2] = (int *)hro;
  for (i = 0; i < 16; i++) here[i] = hdata[i] = i;
  for (i = 0; i < n; i++) {
    long big = (long)(i - n / 2) * 0x1234567890123L;
    a = a * 5 + hs[i % 3](i + a) - ht[i & 1](i, a);
    q += hq(big) ^ hq(i - 7); u += hu((unsigned long)big) + hu(i);
    c += hw(i - 9) ^ hw((int)big) ^ (int)hv((unsigned)big);
    where = i & 1 ? here : hdata;
    where[i & 15] += a & 63; here[(i + 3) & 15] ^= b; hdata[(i + 5) & 15] -= c & 7;
    b += hsum(where, 16) + hsum(held[i % 3], 4) + held[(i + 1) % 3][i & 3];
    if ((i & 7) < 3 && a > b || c != (int)q) b ^= a; else a += b;
  }
  return (fold(a) + fold(b) + fold(c) + fold((int)(q ^ q >> 32)) + fold((int)(u ^ u >> 32))) % 250;
}

/* f: a compare tested by the next operation: an if's, both sides of && and ||, a loop's; signed, unsigned, 32 and 64 bits, floats
   with a NaN on either side (each of < <= > >= false, != true), a truth of a number, a negation; one kept for later is not joined */
static int joined(int n) {
  static volatile double fs[5] = { 1.5, -2.25, 0.0, 1.5, 9.0 };
  static volatile float gs[4] = { 0.5f, -0.5f, 3.0f, 0.5f };
  int i, s = 0; double z = fs[2], nan = z / z;
  for (i = 0; i < n; i++) {
    double x = i % 7 == 3 ? nan : fs[i % 5], y = i % 11 == 5 ? nan : fs[(i + 3) % 5];
    float g = gs[i & 3], h = i % 13 == 4 ? (float)nan : gs[(i + 1) & 3];
    long a = (long)(i - n / 2) << 33, b = (long)(i % 9 - 4) << 34; int c = i - 50, d = (i * 7) % 101 - 50, kept;
    if (x < y) s += 1; if (x <= y) s += 2; if (x > y) s += 4; if (x >= y) s += 8; if (x == y) s += 16; if (x != y) s += 32;
    if (!(x < y)) s += 3; if (!(x >= y)) s += 5; if (g < h) s += 7; if (g >= h) s += 9; if (!(g <= h)) s += 11;
    if (a < b) s ^= 1; if (a >= b) s += 13; if ((unsigned long)a < (unsigned long)b) s += 17; if ((unsigned long)a > (unsigned long)b) s += 19;
    if (c < d) s += 23; if (c <= d) s ^= 2; if ((unsigned)c >= (unsigned)d) s += 29; if ((unsigned)c <= (unsigned)d) s += 31;
    if (c) s += 1; if (!d) s += 37; if (x) s += 41; if (!z) s += 43;
    if (c < d && x < y) s += 47; if (a > b || g > h) s += 53; if (!(c < d) && (a == b || x != x)) s += 59;
    kept = c < d; s += c > 3 ? kept : -kept; if (kept) s ^= 4;
    while (c < d && s & 3) { c += 5; s++; }
    do d -= 3; while ((unsigned)d < 40u);
    s += c ^ d;
    s %= 1000003;
  }
  return fold(s);
}

/* m: three mappings and the data read and written in turn, two slabs more than the windows that take them in turn (binary-trees
   has three: the data and two of malloc's groups); u: a load from one after its munmap, when its window was a spare one: the evaluator's fault */
long __syscall3(long, long, long, long);
long __syscall6(long, long, long, long, long, long, long);
static int counts[8];
static int maps(int n, int gone) {
  int *m[3], i, s = 0;
  for (i = 0; i < 3; i++) m[i] = (int *)__syscall6(9, 0, 4096, 3, 0x22, -1, 0);
  for (i = 0; i < n; i++) {
    int j = i * 5 % 3;
    m[j][i & 1023] += i; s ^= m[(j + 1) % 3][i * 3 & 1023] + (counts[i & 7] += j);
    if (i % 100 == 99) s += m[2][i & 1023] = s & 255;
  }
  for (i = 0; i < 3; i++) {
    if (gone) s += m[i][5];
    __syscall3(11, (long)m[i], 4096, 0);
  }
  if (gone) { for (i = 0; i < 3; i++) s += m[i][7]; }
  return fold(s);
}

/* d: a struct and an __int128 passed by value in a loop that keeps its variables in registers: the call needs more temporaries than
   the loop leaves free, and has the loop's own while it runs */
typedef struct { int a, b; double d; } Dv;
static int dg(Dv s, int k) { return s.a * k + s.b + (int)s.d; }
static int dh(unsigned __int128 x, int k) { return (int)(x >> 60) ^ k; }
static int byvalue(int n) {
  int i, a = 1, b = 2, c = 3; Dv s = { 1, 2, 0.5 };
  for (i = 0; i < n; i++) { a = a * 5 + b; b ^= a >> 3; a += b & 7; b += a; c += dg(s, a) + b; a ^= c; b -= a; s.b = c; }
  return fold(a ^ b ^ c);
}
static int bywide(int n) {
  int i, a = 1, b = 2, c = 3; unsigned __int128 w = (unsigned __int128)5 << 70;
  for (i = 0; i < n; i++) { a = a * 5 + b; b ^= a >> 3; a += b & 7; b += a; c += dh(w, a) + b; a ^= c; b -= a; }
  return fold(a ^ b ^ c);
}

/* q: a value read again after it is stored in a variable: made in the variable's register alone, it would be lost */
static int again(int n) { int i, a = 1, b = 2, s = 0; for (i = 0; i < n; i++) { a = b * 5 + i; b = a; s += a ^ i; b ^= s >> 3; } return fold(a ^ b ^ s); }

/* w: wide values in a loop beside narrow ones */
static int wide(int n) {
  int i, a = 1; unsigned __int128 s = 1; long double l = 1; D x = 1;
  for (i = 0; i < n; i++) { a = a * 3 + i; s = s * 1000003 + a; l = l * 0.5L + a % 5; x = x * 0.5 + (D)l; a ^= (int)(s >> 70); }
  return (fold(a) + fold((U)s) + fold((U)(s >> 64)) + foldd(x)) % 250;
}

/* e: values read and nothing uses ((void) casts, a variably modified parameter's bounds): no load for them, else a run of loads
   puts two slots in one register and the loader's twoSlots refuses the function (events.c's counter, vlamat.c's mul and
   editdist.c's lcs of c-ordinary, native-arm64-ordinary-1225) */
static int unused(int a, int b, int c) { (void)a; (void)b; return c * 3 + 1; }
static int bounds(int n, int m, int t[n][m]) { int i, s = 0; for (i = 0; i < n; i++) s += t[i][m - 1]; return s; }
static int deads(int n) {
  int i, s = 0, t[4][3];
  for (i = 0; i < 12; i++) t[i / 3][i % 3] = i * 7;
  for (i = 0; i < n; i++) s = (s + unused(i, s, i ^ s) + bounds(4, 3, t)) & 0xffff;
  return s % 250;
}

int main(int argc, char **argv) {
  char c = argc > 1 ? argv[1][0] : 0; int s = 0;
  if (!c || c == 's') s += slow(50);
  if (!c || c == 'c') s += calls(60);
  if (!c || c == 'y') s += yields(c ? 400000 : 1000);
  if (!c || c == 'g') s += gotos(50);
  if (!c || c == 'a') s += copies(60);
  if (!c || c == 'v') s += vars(12);
  if (!c || c == 'p') s += ptr(40);
  if (!c || c == 'l') s += logic(90);
  if (!c || c == 'r') s += fold(ret(6)) + foldd(retd(20));
  if (!c || c == 'i') s += computed(80);
  if (!c || c == 'b') s += blocks(3) + blocks(c ? 9000 : 300);
  if (!c || c == 'h') s += pointers(c ? 3000 : 60);
  if (!c || c == 'f') s += joined(c ? 4000 : 80);
  if (!c || c == 'm' || c == 'u') s += maps(c ? 6000 : 200, c == 'u');
  if (!c || c == 'd') s += byvalue(1000) + bywide(1000);
  if (!c || c == 'q') s += again(100);
  if (!c || c == 'w') s += wide(50);
  if (!c || c == 'e') s += deads(50);
  return s % 251;
}
