/* Our own writing (knative-1226): GNU C's extended asm statements, their registers the back end's to give out.
 * nobj-mutant: asm-mem
 * nobj-mutant: asm-cc
 * nobj-mutant: asm-clobber
 * nobj-mutant: asm-drop
 * nobj-mutant: asm-goto-swap
 * nobj-mutant: asm-goto-out
 * nobj-mutant: asm-compare
 * nobj-section: hotel WA
 */
typedef unsigned long ul; typedef unsigned int u32; typedef unsigned char u8;
#define inl static inline __attribute__((__always_inline__))
struct room { int beds, guests; };
struct room rooms[4] = { { 1, 1 }, { 3, 2 }, { 2, 3 }, { 5, 4 } };
struct notice { ul price, room, stay, leave; };
long asked;

/* a sum in memory, which of two its number says, and whether it ran over; what is added in a register or a constant */
inl int paid(ul *tills, const long coins) {
  _Bool over; asm volatile("addq %[coins], %[till]" : "=@ccc"(over), [till] "+m"(tills[coins < 0]) : [coins] "er"(coins)); return over ? 7 : 1; }
int payments(ul *tills, long coins) { int first = paid(tills, coins); return first + 10 * paid(tills, -3) + 100 * paid(tills, 6); }
/* tied, exchanged, a pair of results, narrow ones */
u8 swap8(u8 *p, u8 v) { asm volatile("xchgb %b0, %1" : "+q"(v), "+m"(*p)); return v; }
ul wide_mul(ul a, ul b, ul *hi) { ul lo; asm("mulq %3" : "=a"(lo), "=d"(*hi) : "0"(a), "rm"(b) : "cc"); return lo; }
short rot(short v, u8 n) { asm("rolw %%cl, %w0" : "=r"(v) : "0"(v), "c"(n)); return v; }
/* the registers a function gives back, one named and one said to change */
u32 leaf(u32 n) { u32 a = n, b, c = 0, d; asm volatile("cpuid" : "+a"(a), "=b"(b), "+c"(c), "=d"(d)); return (b != 0) + (a != 0) * 2; }
ul kept(ul x) { asm("movq %0, %%rbx; movq %%rbx, %%r12; addq %%r12, %0" : "+r"(x) : : "rbx", "r12", "cc"); return x; }
/* an output written before the inputs are read; many operands; an operand no text names */
ul early(ul a, ul b) { ul t; asm("movq $7, %0; addq %1, %0; addq %2, %0" : "=&r"(t) : "r"(a), "r"(b)); return t; }
ul many(ul a, ul b, ul c, ul d, ul e, ul f) {
  ul x, y; asm("leaq (%2,%3), %0; leaq (%4,%5,2), %1; addq %6, %0; subq %7, %1" : "=&r"(x), "=&r"(y) : "r"(a), "r"(b), "r"(c), "r"(d), "r"(e), "r"(f)); return x * 1000 + y; }
int unnamed(int *p) { int v = *p; asm volatile("" : : "r"(&v), "r"((*p)++) : "memory"); return v; }
/* symbols and numbers in the text: an object's part, a string, a number of an inline function's parameter, two functions deep */
int by_symbol(void) { int v; asm("movl %c1, %0" : "=r"(v) : "i"(&rooms[2].guests)); return v; }
char by_string(int i) { const char *s; asm("movq %1, %0" : "=r"(s) : "i"("letters")); return s[i]; }
inl ul shifted(ul v, int by) { asm("shlq %1, %0" : "+r"(v) : "i"(by)); return v; }
inl ul twice_shifted(ul v, int by) { return shifted(shifted(v, by), by + 1); }
ul shifts(ul v) { return twice_shifted(v, 2) + shifted(v, 9) * 1000; }
/* (krev-1226) a constant's comparison and choice are made in the operands' common type */
inl int none_left(const int n) { int r; asm("movl %1, %0" : "=r"(r) : "i"(n == 0xffffffffu)); return r; }
inl long chosen(const int n) { long r; asm("movq %1, %0" : "=r"(r) : "i"((long)(n ? 1u : n - 1))); return r; }
long compared(void) { return none_left(-1) * 10 + none_left(3) + chosen(0); }
/* a notice at every door, of the price, the room and the two ways on from there; the guest leaves by the second label where the price is too much */
inl int door(const struct room *const r, const int price, int purse) {
  asked++;
  asm goto("cmpl %[price], %[purse]\n\tjl %l[leave]\n\t.pushsection hotel, \"aw\", @progbits\n\t.quad %c[price] + 1, %c[room] + 4, %l[stay], %l[leave]\n\t.popsection"
    : : [purse] "r"(purse), [room] "i"(r), [price] "i"(price) : "cc" : stay, leave);
stay:
  return r->beds;
leave:
  return -price; }
int guest(int purse) { return door(&rooms[1], 30, purse) * 1000 + door(rooms + 3, 55, purse); }
extern const struct notice notices[] asm("__start_hotel"), behind_them[] asm("__stop_hotel");
long read_all(void) {
  long n = 0;
  for (const struct notice *at = behind_them; at-- > notices; ) n = n * 1000 + *(int *) at->room * 100 + at->price + (at->stay == at->leave) * 500 + (at->leave ? 0 : 700);
  return n; }
/* a jump that gives results on each way */
int half(int v, int *out) { int q; asm goto("movl %1, %0; shrl $1, %0; jc %l2" : "=&r"(q) : "r"(v) : "cc" : odd); *out = q; return 0; odd: *out = q; return 1; }
int three(int v) { asm goto("testl %0, %0; js %l1; jz %l2" : : "r"(v) : "cc" : neg, zero); return 1; neg: return -1; zero: return 0; }
/* a loop around one, a value live over it */
ul sum(const u32 *p, int n) { ul s = 0; for (int i = 0; i < n; i++) { ul k = s; asm("addq %1, %0" : "+r"(s) : "g"((ul) p[i])); s += k & 1; } return s; }
