/* Our own writing (knative-1226): GNU C's extended asm statements for AArch64, their registers the back end's to give out.
 * nobj-mutant: asm-mem
 * nobj-no-widths: an exclusive load, whose pair no step may part
 * nobj-mutant: asm-clobber
 * nobj-mutant: asm-drop
 * nobj-mutant: asm-goto-swap
 * nobj-mutant: asm-goto-out
 * nobj-section: levers WA
 */
typedef unsigned long ul; typedef unsigned int u32; typedef unsigned char u8;
#define inl static inline __attribute__((__always_inline__))
struct track { int metres, lamps; };
struct track tracks[3] = { { 300, 4 }, { 120, 9 }, { 75, 2 } };
struct post { ul lamps; long on; ul lever; };
long oil = 500;
extern ul helper(ul);

/* a basin's water goes halfway to the level of the lock's gate, whoever else lets water in: a loop of its own in the text, two outputs written before the
   inputs are read, a place read and written, a number that is a register's or, for an empty lock, zero's; a basin that stays as it is isn't written */
inl ul levelled(volatile ul *basins, const int which, ul gate) {
  ul was, half; u32 again;
  asm volatile("clrex\n0:\tldxr %[was], %[basin]\n\tadd %[half], %[was], %x[gate]\n\tlsr %[half], %[half], #1\n\tsubs xzr, %[half], %[was]\n\tb.eq 3f\n\tstxr %w[again], %x[half], %[basin]\n\tcbnz %w[again], 0b\n3:"
    : [basin] "+Q"(basins[which]), [half] "=&r"(half), [was] "=&r"(was), [again] "=&r"(again) : [gate] "rZ"(gate) : "memory", "cc");
  return half * 10 + (half == was); }
ul lock(ul *basins, int which, ul gate) { ul first = levelled(basins, which, gate); first = first * 1000 + levelled(basins, 2, 0); return first * 1000 + levelled(basins, 0, gate / 3); }
/* tied, narrow ones, a pair of results, widths by modifier */
u8 swap8(u8 *p, u8 v) { u32 t, r = v; asm volatile("ldrb %w0, %1\n strb %w2, %1" : "=&r"(t), "+Q"(*p) : "r"(r)); return t; }
ul wide_mul(ul a, ul b, ul *hi) { ul lo; asm("umulh %1, %2, %3\n mul %0, %2, %3" : "=&r"(lo), "=&r"(*hi) : "r"(a), "r"(b)); return lo; }
short rot(short v, u8 n) { asm("lsl %w0, %w0, %w1" : "=r"(v) : "r"((int)n), "0"(v)); return v; }
u8 low(ul v) { u8 r; asm("add %w0, %w1, #1" : "=r"(r) : "r"(v)); return r; }
/* the registers a function gives back, said to change; a register by its name; a call of its own */
ul kept(ul x) { asm("mov x20, %0\n mov x27, x20\n add %0, x27, x27" : "+r"(x) : : "x20", "x27"); return x; }
ul named(ul a, ul b) { register ul x0 asm("x0") = a; register ul x5 asm("x5") = b; asm("sub x0, x5, x0" : "+r"(x0) : "r"(x5)); return x0; }
ul calls(ul a) { register ul x0 asm("x0") = a; asm volatile("bl helper" : "+r"(x0) : : "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "cc", "memory"); return x0 + a; }
/* many operands, more than a call may change; one no text names */
ul many(ul a, ul b, ul c, ul d, ul e, ul f) {
  ul x, y; asm("add %0, %2, %3\n add %1, %4, %5, lsl #1\n add %0, %0, %6\n sub %1, %1, %7" : "=&r"(x), "=&r"(y) : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e), "r"(f)); return x * 1000 + y; }
int unnamed(int *p) { int v = *p; asm volatile("" : : "r"(&v), "r"((*p)++) : "memory"); return v; }
/* numbers: a letter's range or a register, zero's register, an inline function's parameter two deep; symbols, an object's part, a string */
ul consts(ul v) { ul r; asm("add %0, %1, %2\n eor %0, %0, %3\n add %0, %0, %x4" : "=&r"(r) : "r"(v), "Ir"(4095), "Lr"(0xff00ul), "rZ"(0ul)); return r; }
ul past(ul v) { ul r; asm("add %0, %1, %2" : "=r"(r) : "r"(v), "rI"(0x12345ul)); return r; }
int by_symbol(void) { const int *p; asm("adrp %0, %1\n add %0, %0, :lo12:%1" : "=r"(p) : "S"(&tracks[1].lamps)); return *p; }
char by_string(int i) { const char *s; asm("adrp %0, %1\n add %0, %0, :lo12:%1" : "=r"(s) : "i"("letters")); return s[i]; }
inl ul shifted(ul v, int by) { asm("lsl %0, %0, %1" : "+r"(v) : "i"(by)); return v; }
inl ul twice_shifted(ul v, int by) { return shifted(shifted(v, by), by + 1); }
ul shifts(ul v) { return twice_shifted(v, 2) + shifted(v, 9) * 1000; }
/* a lamplighter's round: every post has a lever, a bit of a word whose number the text holds, and is lit when its lever is down; with no lever down nobody looks.
   Each post leaves a row: twice its lamps, how far the place where it is lit lies from the jump that goes there, its lever */
inl int lit(const struct track *const along, const int lamps, u32 down, const int lever) {
  asm goto(".pushsection levers, \"aw\"\n\t.balign 8\n\t.xword %c[lamps] * 2, %l[light] - 4f, %c[lever]\n\t.popsection\n\tcbz %w[down], %l[dark]\n4:\ttbnz %w[down], %[lever], %l[light]"
    : : [lever] "i"(lever), [lamps] "i"(lamps), [down] "r"(down) : : light, dark);
  oil--;
dark:
  return along->metres / 5;
light:
  oil -= lamps * 7; return lamps - along->metres; }
int evening(u32 down) { int n = lit(&tracks[1], 6, down, 3); return n * 1000 - lit(tracks, 11, down, 0); }
extern const struct post posts[] asm("__start_levers"), posts_end[] asm("__stop_levers");
int inspect(void) {
  int n = 0, i = 0;
  do n += (posts[i].lamps + 1) * (posts[i].lever + 2) * (posts[i].on != 0 && posts[i].on % 4 == 0); while (&posts[++i] < posts_end);
  return n; }
/* a way by its number, 0 only if two words that stand in the code hold what an instruction says of the same places: one of C's labels, one of the text's own */
int sent(ul way) {
  asm goto("adr x9, %l[north]\n\tldr x10, 6f\n\tsub x9, x9, x10\n\tadr x10, 7f\n\tadd x9, x9, x10\n\tldr x10, 6f + 8\n\tsub x9, x9, x10\n\tadd x9, x9, %0\n\tcbz x9, %l[north]\n\tb 7f\n\t.balign 8\n6:\t.xword %l[north], 7f\n7:\ttbnz %w0, #1, %l[south]"
    : : "r"(way) : "x9", "x10" : south, north);
  return 20; south: return 31; north: return 12; }
/* the place of a part of an object an inline function is given, a word in a section of the text's */
inl int lamps_of(const struct track *const at) { const int *p; asm(".pushsection places, \"a\"\n\t.balign 8\n8:\t.xword %c[at] + 4\n\t.popsection\n\tadrp %0, 8b\n\tldr %0, [%0, :lo12:8b]" : "=r"(p) : [at] "S"(at)); return *p; }
int lamps(void) { return lamps_of(tracks) * 10 + lamps_of(&tracks[2]); }
/* a jump that gives results on each way */
int half(int v, int *out) { int q; asm goto("asr %w0, %w1, #1\n tbnz %w1, #0, %l2" : "=&r"(q) : "r"(v) : : odd); *out = q; return 0; odd: *out = q; return 1; }
int three(int v) { asm goto("cmp %w0, #0\n b.lt %l1\n cbz %w0, %l2" : : "r"(v) : "cc" : neg, zero); return 1; neg: return -1; zero: return 0; }
/* a loop around one, a value live over it; the stack's pointer by a name of the whole file's and by an instruction, a local's place over it */
ul sum(const u32 *p, int n) { ul s = 0; for (int i = 0; i < n; i++) { ul k = s; asm("add %0, %0, %1" : "+r"(s) : "r"((ul) p[i])); s += k & 1; } return s; }
register ul keel asm("sp");
int aligned(void) { int cargo[3] = { 5, 6, 7 }; ul deck; asm volatile("mov %0, sp" : "=r"(deck) : "r"(cargo) : "memory"); return (deck - keel) * 100 + ((ul) cargo < keel) * 10 + deck % 16; }
/* two numbers change places, one of them in the link register, which a call changes too */
ul bare(ul near, ul far) { register ul far_off asm("x30") = near; register ul close_by asm("x9") = far;
  asm("eor %0, %0, %1\n eor %1, %1, %0\n eor %0, %0, %1" : "+r"(far_off), "+r"(close_by)); return far_off - close_by; }
/* what an old core never runs: SVE's predicates */
int scalable(int has, void *p) { if (!has) return 7; asm volatile(".arch_extension sve\n pfalse p0.b\n str p0, [%0]\n rdffr p1.b\n wrffr p0.b" : : "r"(p) : "memory"); return 8; }
