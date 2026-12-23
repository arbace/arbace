/* cstruct-sample's row 51 (the 12-22 leftovers): every C identifier the C forms reserve as a head (arbace.repr.c.convert's
   reserved-heads; nil and _, which the reader takes for no symbol) used as a function called by its name, a field, a parameter, a
   local and a label. Each function is called directly (core.call), as any other; `at` once through a pointer (core.call-indirect).
   cstruct raised such a call, read (c/call at x), as a call through a pointer, and cfacts took the function's address. */
/* an array of a struct counted by its initializer: its type's datum holds a record by number, which the judge's rule must not decode
   (musl's ioctl.c, lookup_name.c and regcomp.c each have one) */
struct pt { int a, b; };
static const struct pt pts[] = {{1, 2}, {3, 4}};
static int by_pt(struct pt v, const struct pt *p) { return v.a + p->b; }
static int let(int *p) { return *p + 0; }
static int when(int *p) { return *p + 1; }
static int cond(int *p) { return *p + 2; }
static int label(int *p) { return *p + 3; }
static int and(int *p) { return *p + 4; }
static int or(int *p) { return *p + 5; }
static int not(int *p) { return *p + 6; }
static int addr(int *p) { return *p + 7; }
static int aget(int *p) { return *p + 8; }
static int aset(int *p) { return *p + 9; }
static int conv(int *p) { return *p + 10; }
static int generic(int *p) { return *p + 11; }
static int comma(int *p) { return *p + 12; }
static int init(int *p) { return *p + 13; }
static int at(int *p) { return *p + 14; }
static int real(int *p) { return *p + 15; }
static int imag(int *p) { return *p + 16; }
static int offsetof(int *p) { return *p + 17; }
static int convertvector(int *p) { return *p + 18; }
static int deref(int *p) { return *p + 19; }
static int lit(int *p) { return *p + 20; }
static int imaginary(int *p) { return *p + 21; }
static int quote(int *p) { return *p + 22; }
static int var(int *p) { return *p + 23; }
static int fn(int *p) { return *p + 24; }
static int def(int *p) { return *p + 25; }
static int loop(int *p) { return *p + 26; }
static int recur(int *p) { return *p + 27; }
static int throw(int *p) { return *p + 28; }
static int try(int *p) { return *p + 29; }
static int catch(int *p) { return *p + 30; }
static int finally(int *p) { return *p + 31; }
static int new(int *p) { return *p + 32; }
static int letfn(int *p) { return *p + 33; }
static int _(int *p) { return *p + 34; }
static int nil(int *p) { return *p + 35; }
struct S { int let; int when; int cond; int label; int and; int or; int not; int addr; int aget; int aset; int conv; int generic; int comma; int init; int at; int real; int imag; int offsetof; int convertvector; int deref; int lit; int imaginary; int quote; int var; int fn; int def; int loop; int recur; int throw; int try; int catch; int finally; int new; int letfn; int _; int nil; };
static int p_0(int let) { int r = let; goto let; let: return r + 1; }
static int l_0(void) { int (*fp)(int *) = 0; int x = 1; fp = p_0 == 0 ? 0 : (int (*)(int *)) 0; { int let = 2; let++; x += let; } return x; }
static int p_1(int when) { int r = when; goto when; when: return r + 1; }
static int l_1(void) { int (*fp)(int *) = 0; int x = 1; fp = p_1 == 0 ? 0 : (int (*)(int *)) 0; { int when = 2; when++; x += when; } return x; }
static int p_2(int cond) { int r = cond; goto cond; cond: return r + 1; }
static int l_2(void) { int (*fp)(int *) = 0; int x = 1; fp = p_2 == 0 ? 0 : (int (*)(int *)) 0; { int cond = 2; cond++; x += cond; } return x; }
static int p_3(int label) { int r = label; goto label; label: return r + 1; }
static int l_3(void) { int (*fp)(int *) = 0; int x = 1; fp = p_3 == 0 ? 0 : (int (*)(int *)) 0; { int label = 2; label++; x += label; } return x; }
static int p_4(int and) { int r = and; goto and; and: return r + 1; }
static int l_4(void) { int (*fp)(int *) = 0; int x = 1; fp = p_4 == 0 ? 0 : (int (*)(int *)) 0; { int and = 2; and++; x += and; } return x; }
static int p_5(int or) { int r = or; goto or; or: return r + 1; }
static int l_5(void) { int (*fp)(int *) = 0; int x = 1; fp = p_5 == 0 ? 0 : (int (*)(int *)) 0; { int or = 2; or++; x += or; } return x; }
static int p_6(int not) { int r = not; goto not; not: return r + 1; }
static int l_6(void) { int (*fp)(int *) = 0; int x = 1; fp = p_6 == 0 ? 0 : (int (*)(int *)) 0; { int not = 2; not++; x += not; } return x; }
static int p_7(int addr) { int r = addr; goto addr; addr: return r + 1; }
static int l_7(void) { int (*fp)(int *) = 0; int x = 1; fp = p_7 == 0 ? 0 : (int (*)(int *)) 0; { int addr = 2; addr++; x += addr; } return x; }
static int p_8(int aget) { int r = aget; goto aget; aget: return r + 1; }
static int l_8(void) { int (*fp)(int *) = 0; int x = 1; fp = p_8 == 0 ? 0 : (int (*)(int *)) 0; { int aget = 2; aget++; x += aget; } return x; }
static int p_9(int aset) { int r = aset; goto aset; aset: return r + 1; }
static int l_9(void) { int (*fp)(int *) = 0; int x = 1; fp = p_9 == 0 ? 0 : (int (*)(int *)) 0; { int aset = 2; aset++; x += aset; } return x; }
static int p_10(int conv) { int r = conv; goto conv; conv: return r + 1; }
static int l_10(void) { int (*fp)(int *) = 0; int x = 1; fp = p_10 == 0 ? 0 : (int (*)(int *)) 0; { int conv = 2; conv++; x += conv; } return x; }
static int p_11(int generic) { int r = generic; goto generic; generic: return r + 1; }
static int l_11(void) { int (*fp)(int *) = 0; int x = 1; fp = p_11 == 0 ? 0 : (int (*)(int *)) 0; { int generic = 2; generic++; x += generic; } return x; }
static int p_12(int comma) { int r = comma; goto comma; comma: return r + 1; }
static int l_12(void) { int (*fp)(int *) = 0; int x = 1; fp = p_12 == 0 ? 0 : (int (*)(int *)) 0; { int comma = 2; comma++; x += comma; } return x; }
static int p_13(int init) { int r = init; goto init; init: return r + 1; }
static int l_13(void) { int (*fp)(int *) = 0; int x = 1; fp = p_13 == 0 ? 0 : (int (*)(int *)) 0; { int init = 2; init++; x += init; } return x; }
static int p_14(int at) { int r = at; goto at; at: return r + 1; }
static int l_14(void) { int (*fp)(int *) = 0; int x = 1; fp = p_14 == 0 ? 0 : (int (*)(int *)) 0; { int at = 2; at++; x += at; } return x; }
static int p_15(int real) { int r = real; goto real; real: return r + 1; }
static int l_15(void) { int (*fp)(int *) = 0; int x = 1; fp = p_15 == 0 ? 0 : (int (*)(int *)) 0; { int real = 2; real++; x += real; } return x; }
static int p_16(int imag) { int r = imag; goto imag; imag: return r + 1; }
static int l_16(void) { int (*fp)(int *) = 0; int x = 1; fp = p_16 == 0 ? 0 : (int (*)(int *)) 0; { int imag = 2; imag++; x += imag; } return x; }
static int p_17(int offsetof) { int r = offsetof; goto offsetof; offsetof: return r + 1; }
static int l_17(void) { int (*fp)(int *) = 0; int x = 1; fp = p_17 == 0 ? 0 : (int (*)(int *)) 0; { int offsetof = 2; offsetof++; x += offsetof; } return x; }
static int p_18(int convertvector) { int r = convertvector; goto convertvector; convertvector: return r + 1; }
static int l_18(void) { int (*fp)(int *) = 0; int x = 1; fp = p_18 == 0 ? 0 : (int (*)(int *)) 0; { int convertvector = 2; convertvector++; x += convertvector; } return x; }
static int p_19(int deref) { int r = deref; goto deref; deref: return r + 1; }
static int l_19(void) { int (*fp)(int *) = 0; int x = 1; fp = p_19 == 0 ? 0 : (int (*)(int *)) 0; { int deref = 2; deref++; x += deref; } return x; }
static int p_20(int lit) { int r = lit; goto lit; lit: return r + 1; }
static int l_20(void) { int (*fp)(int *) = 0; int x = 1; fp = p_20 == 0 ? 0 : (int (*)(int *)) 0; { int lit = 2; lit++; x += lit; } return x; }
static int p_21(int imaginary) { int r = imaginary; goto imaginary; imaginary: return r + 1; }
static int l_21(void) { int (*fp)(int *) = 0; int x = 1; fp = p_21 == 0 ? 0 : (int (*)(int *)) 0; { int imaginary = 2; imaginary++; x += imaginary; } return x; }
static int p_22(int quote) { int r = quote; goto quote; quote: return r + 1; }
static int l_22(void) { int (*fp)(int *) = 0; int x = 1; fp = p_22 == 0 ? 0 : (int (*)(int *)) 0; { int quote = 2; quote++; x += quote; } return x; }
static int p_23(int var) { int r = var; goto var; var: return r + 1; }
static int l_23(void) { int (*fp)(int *) = 0; int x = 1; fp = p_23 == 0 ? 0 : (int (*)(int *)) 0; { int var = 2; var++; x += var; } return x; }
static int p_24(int fn) { int r = fn; goto fn; fn: return r + 1; }
static int l_24(void) { int (*fp)(int *) = 0; int x = 1; fp = p_24 == 0 ? 0 : (int (*)(int *)) 0; { int fn = 2; fn++; x += fn; } return x; }
static int p_25(int def) { int r = def; goto def; def: return r + 1; }
static int l_25(void) { int (*fp)(int *) = 0; int x = 1; fp = p_25 == 0 ? 0 : (int (*)(int *)) 0; { int def = 2; def++; x += def; } return x; }
static int p_26(int loop) { int r = loop; goto loop; loop: return r + 1; }
static int l_26(void) { int (*fp)(int *) = 0; int x = 1; fp = p_26 == 0 ? 0 : (int (*)(int *)) 0; { int loop = 2; loop++; x += loop; } return x; }
static int p_27(int recur) { int r = recur; goto recur; recur: return r + 1; }
static int l_27(void) { int (*fp)(int *) = 0; int x = 1; fp = p_27 == 0 ? 0 : (int (*)(int *)) 0; { int recur = 2; recur++; x += recur; } return x; }
static int p_28(int throw) { int r = throw; goto throw; throw: return r + 1; }
static int l_28(void) { int (*fp)(int *) = 0; int x = 1; fp = p_28 == 0 ? 0 : (int (*)(int *)) 0; { int throw = 2; throw++; x += throw; } return x; }
static int p_29(int try) { int r = try; goto try; try: return r + 1; }
static int l_29(void) { int (*fp)(int *) = 0; int x = 1; fp = p_29 == 0 ? 0 : (int (*)(int *)) 0; { int try = 2; try++; x += try; } return x; }
static int p_30(int catch) { int r = catch; goto catch; catch: return r + 1; }
static int l_30(void) { int (*fp)(int *) = 0; int x = 1; fp = p_30 == 0 ? 0 : (int (*)(int *)) 0; { int catch = 2; catch++; x += catch; } return x; }
static int p_31(int finally) { int r = finally; goto finally; finally: return r + 1; }
static int l_31(void) { int (*fp)(int *) = 0; int x = 1; fp = p_31 == 0 ? 0 : (int (*)(int *)) 0; { int finally = 2; finally++; x += finally; } return x; }
static int p_32(int new) { int r = new; goto new; new: return r + 1; }
static int l_32(void) { int (*fp)(int *) = 0; int x = 1; fp = p_32 == 0 ? 0 : (int (*)(int *)) 0; { int new = 2; new++; x += new; } return x; }
static int p_33(int letfn) { int r = letfn; goto letfn; letfn: return r + 1; }
static int l_33(void) { int (*fp)(int *) = 0; int x = 1; fp = p_33 == 0 ? 0 : (int (*)(int *)) 0; { int letfn = 2; letfn++; x += letfn; } return x; }
static int p_34(int _) { int r = _; goto _; _: return r + 1; }
static int l_34(void) { int (*fp)(int *) = 0; int x = 1; fp = p_34 == 0 ? 0 : (int (*)(int *)) 0; { int _ = 2; _++; x += _; } return x; }
static int p_35(int nil) { int r = nil; goto nil; nil: return r + 1; }
static int l_35(void) { int (*fp)(int *) = 0; int x = 1; fp = p_35 == 0 ? 0 : (int (*)(int *)) 0; { int nil = 2; nil++; x += nil; } return x; }
int main(void) {
  int x = 3, bad = 0; struct S s = {0};
  if (let(&x) != 3) bad = 1; s.let = 0; if (s.let != 0) bad = 2; if (p_0(0) != 1) bad = 3; if (l_0() != 4) bad = 4;
  if (when(&x) != 4) bad = 1; s.when = 1; if (s.when != 1) bad = 2; if (p_1(1) != 2) bad = 3; if (l_1() != 4) bad = 4;
  if (cond(&x) != 5) bad = 1; s.cond = 2; if (s.cond != 2) bad = 2; if (p_2(2) != 3) bad = 3; if (l_2() != 4) bad = 4;
  if (label(&x) != 6) bad = 1; s.label = 3; if (s.label != 3) bad = 2; if (p_3(3) != 4) bad = 3; if (l_3() != 4) bad = 4;
  if (and(&x) != 7) bad = 1; s.and = 4; if (s.and != 4) bad = 2; if (p_4(4) != 5) bad = 3; if (l_4() != 4) bad = 4;
  if (or(&x) != 8) bad = 1; s.or = 5; if (s.or != 5) bad = 2; if (p_5(5) != 6) bad = 3; if (l_5() != 4) bad = 4;
  if (not(&x) != 9) bad = 1; s.not = 6; if (s.not != 6) bad = 2; if (p_6(6) != 7) bad = 3; if (l_6() != 4) bad = 4;
  if (addr(&x) != 10) bad = 1; s.addr = 7; if (s.addr != 7) bad = 2; if (p_7(7) != 8) bad = 3; if (l_7() != 4) bad = 4;
  if (aget(&x) != 11) bad = 1; s.aget = 8; if (s.aget != 8) bad = 2; if (p_8(8) != 9) bad = 3; if (l_8() != 4) bad = 4;
  if (aset(&x) != 12) bad = 1; s.aset = 9; if (s.aset != 9) bad = 2; if (p_9(9) != 10) bad = 3; if (l_9() != 4) bad = 4;
  if (conv(&x) != 13) bad = 1; s.conv = 10; if (s.conv != 10) bad = 2; if (p_10(10) != 11) bad = 3; if (l_10() != 4) bad = 4;
  if (generic(&x) != 14) bad = 1; s.generic = 11; if (s.generic != 11) bad = 2; if (p_11(11) != 12) bad = 3; if (l_11() != 4) bad = 4;
  if (comma(&x) != 15) bad = 1; s.comma = 12; if (s.comma != 12) bad = 2; if (p_12(12) != 13) bad = 3; if (l_12() != 4) bad = 4;
  if (init(&x) != 16) bad = 1; s.init = 13; if (s.init != 13) bad = 2; if (p_13(13) != 14) bad = 3; if (l_13() != 4) bad = 4;
  if (at(&x) != 17) bad = 1; s.at = 14; if (s.at != 14) bad = 2; if (p_14(14) != 15) bad = 3; if (l_14() != 4) bad = 4;
  if (real(&x) != 18) bad = 1; s.real = 15; if (s.real != 15) bad = 2; if (p_15(15) != 16) bad = 3; if (l_15() != 4) bad = 4;
  if (imag(&x) != 19) bad = 1; s.imag = 16; if (s.imag != 16) bad = 2; if (p_16(16) != 17) bad = 3; if (l_16() != 4) bad = 4;
  if (offsetof(&x) != 20) bad = 1; s.offsetof = 17; if (s.offsetof != 17) bad = 2; if (p_17(17) != 18) bad = 3; if (l_17() != 4) bad = 4;
  if (convertvector(&x) != 21) bad = 1; s.convertvector = 18; if (s.convertvector != 18) bad = 2; if (p_18(18) != 19) bad = 3; if (l_18() != 4) bad = 4;
  if (deref(&x) != 22) bad = 1; s.deref = 19; if (s.deref != 19) bad = 2; if (p_19(19) != 20) bad = 3; if (l_19() != 4) bad = 4;
  if (lit(&x) != 23) bad = 1; s.lit = 20; if (s.lit != 20) bad = 2; if (p_20(20) != 21) bad = 3; if (l_20() != 4) bad = 4;
  if (imaginary(&x) != 24) bad = 1; s.imaginary = 21; if (s.imaginary != 21) bad = 2; if (p_21(21) != 22) bad = 3; if (l_21() != 4) bad = 4;
  if (quote(&x) != 25) bad = 1; s.quote = 22; if (s.quote != 22) bad = 2; if (p_22(22) != 23) bad = 3; if (l_22() != 4) bad = 4;
  if (var(&x) != 26) bad = 1; s.var = 23; if (s.var != 23) bad = 2; if (p_23(23) != 24) bad = 3; if (l_23() != 4) bad = 4;
  if (fn(&x) != 27) bad = 1; s.fn = 24; if (s.fn != 24) bad = 2; if (p_24(24) != 25) bad = 3; if (l_24() != 4) bad = 4;
  if (def(&x) != 28) bad = 1; s.def = 25; if (s.def != 25) bad = 2; if (p_25(25) != 26) bad = 3; if (l_25() != 4) bad = 4;
  if (loop(&x) != 29) bad = 1; s.loop = 26; if (s.loop != 26) bad = 2; if (p_26(26) != 27) bad = 3; if (l_26() != 4) bad = 4;
  if (recur(&x) != 30) bad = 1; s.recur = 27; if (s.recur != 27) bad = 2; if (p_27(27) != 28) bad = 3; if (l_27() != 4) bad = 4;
  if (throw(&x) != 31) bad = 1; s.throw = 28; if (s.throw != 28) bad = 2; if (p_28(28) != 29) bad = 3; if (l_28() != 4) bad = 4;
  if (try(&x) != 32) bad = 1; s.try = 29; if (s.try != 29) bad = 2; if (p_29(29) != 30) bad = 3; if (l_29() != 4) bad = 4;
  if (catch(&x) != 33) bad = 1; s.catch = 30; if (s.catch != 30) bad = 2; if (p_30(30) != 31) bad = 3; if (l_30() != 4) bad = 4;
  if (finally(&x) != 34) bad = 1; s.finally = 31; if (s.finally != 31) bad = 2; if (p_31(31) != 32) bad = 3; if (l_31() != 4) bad = 4;
  if (new(&x) != 35) bad = 1; s.new = 32; if (s.new != 32) bad = 2; if (p_32(32) != 33) bad = 3; if (l_32() != 4) bad = 4;
  if (letfn(&x) != 36) bad = 1; s.letfn = 33; if (s.letfn != 33) bad = 2; if (p_33(33) != 34) bad = 3; if (l_33() != 4) bad = 4;
  if (_(&x) != 37) bad = 1; s._ = 34; if (s._ != 34) bad = 2; if (p_34(34) != 35) bad = 3; if (l_34() != 4) bad = 4;
  if (nil(&x) != 38) bad = 1; s.nil = 35; if (s.nil != 35) bad = 2; if (p_35(35) != 36) bad = 3; if (l_35() != 4) bad = 4;
  if (by_pt(pts[0], &pts[1]) != 5) bad = 6;
  { int (*q)(int *) = at; if (q(&x) != 3 + 14) bad = 5; }
  return bad;
}
