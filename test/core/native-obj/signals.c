/* What a constant chooses. An asm statement that asks a constant stands behind the question whether the call gives it, of two parameters, both of them indices of one address: a
   copy for a call that gives both has the statement, one that gives one of them or none hasn't. And a function chosen by a constant, called as a value, is called directly. Our own
   writing: a railway's signals, each lamp by its track and its number.
   nobj-no-line: call.*\*
   nobj-no-line-arm64: blr
   nobj-mutant: asm-index
   nobj-mutant: callee-other */
extern int lamps[4][3];
extern int walk(int track, int lamp), ride(int track, int lamp);
/* the address of a lamp stands in a list that the main program reads */
static inline __attribute__((always_inline)) int lamp_lit(int *lamp) {
  asm volatile(".pushsection wired,\"aw\"\n .balign 8\n .quad %c0\n .popsection" : : "i"(lamp));
  return *lamp; }
/* what a lamp adds to a sum: read where it hangs if both its numbers are known, else asked for along the line */
static inline int glow(unsigned char track, unsigned lamp, int sum) {
  if (__builtin_constant_p(track) && __builtin_constant_p(lamp)) sum += lamp_lit(&lamps[track][lamp]) * 4;
  else sum += walk(track, lamp);
  return sum; }
int from_the_box(int sum) { return glow(3, 1, glow(1, 2, sum)); }
int on_foot(int sum, unsigned lamp) { return glow(2, lamp, sum) * 100 + glow(lamp & 3, 0, sum) * 10 + glow(sum & 3, lamp % 3, 0); }
/* the crew's way, by what a lamp weighs */
#define GO(kg) ({ steps++; sizeof(kg) > 4 ? &ride : &*walk; })
int steps;
int crew(int far) { return GO(far)(far, 1) + GO((long)far)(far, 2) * 10 + __builtin_choose_expr(sizeof(char) == 1, walk, ride)(far, 3) * 100 + steps; }
