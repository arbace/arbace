/* The limb-count rule of wide arguments (queue 819, doc/core/BACKEND-PILOT.md §20): review 819's probe p5.c, committed.
   Unprototyped calls, the argument's wide type not the parameter's: a C program built without musl with C17 (CI_NO_MUSL=1
   bin/ci nodes -std=c17) into native-wlimbs.nodes, raised into native-wlimbs.core (arbace.kernel.cstruct/flat-text, unit
   name native-wlimbs); its output through write(2) (native-wlimbs.out, the evaluator's). k65 and ku take their slow path
   (their argument's count of limbs not their type's), kq's arguments of 2 limbs each native. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static unsigned long kq();   /* long double */
static unsigned long k65();  /* _BitInt(65) */
static unsigned long ku();   /* unsigned __int128 */
static unsigned long k129(_BitInt(129) v) { return (unsigned long)v ^ (unsigned long)(v >> 64) ^ (unsigned long)(v >> 128); }
/* a stride of 4 or more: a 3-limb value held natively, its count 3 against k65's 2 */
static unsigned long wide3(int i) {
  _BitInt(129) a = ((_BitInt(129))(i + 1) << 100) - i;
  _BitInt(129) b = a * 3 + 1;
  return k65(b) ^ k129(b) * 7;
}
/* a stride of 3: a 3-limb call result Go's (count 0) passed to ku */
static _BitInt(129) mk129(int i) { return ((_BitInt(129))(i + 2) << 120) + i; }
static unsigned long held(int i) { return ku(mk129(i)) + i; }
int main(void) {
  unsigned long h = 0;
  for (int i = -6; i < 6; i++) {
    unsigned __int128 u = ((unsigned __int128)(i + 9) << 77) + i * 1000003;
    signed _BitInt(100) s = ((signed _BitInt(100))i << 90) - 5;
    h = h * 31 + kq(u);
    h = h * 31 + kq(s);
    h = h * 31 + kq((__float128)i / 3);
    h = h * 31 + kq((long double)i / 3);
    h = h * 31 + k65(u);
    h = h * 31 + k65((long double)i * 1e20L);
    h = h * 31 + ku(s);
    h = h * 31 + wide3(i + 6);
    h = h * 31 + held(i + 6);
  }
  say("limbs", h);
  return (int)(h & 0x3f);
}
static unsigned long kq(long double v) { union { long double l; unsigned long m[2]; } u; u.m[1] = 0; u.l = v; return u.m[0] * 3 ^ u.m[1]; }
static unsigned long k65(_BitInt(65) v) { return (unsigned long)v * 5 ^ (unsigned long)(v >> 64); }
static unsigned long ku(unsigned __int128 v) { return (unsigned long)v * 7 ^ (unsigned long)(v >> 64); }
