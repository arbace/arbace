/* A function whose statement holds an address it is given (doc/core/SPEC.md §15.34, item 8) has no place of its own in the Rust: it is copied for each address a printed
   function gives it. Where the only functions that call it are left in C (C2R_LEAVE=1, §15.38), here for a type as long as the day asks, no address reaches it: it stays in C with them, and its reason names
   them, for nothing of its own is in the way. One that a printed function calls too is printed for that one's address. A canal's locks. For aarch64; Arbace's own, EPL-1.0. */
/* c2r-left: pass_convoy a type of variable size defined in a block */
/* c2r-left: gate_shut a function no printed call gives an address (called by pass_convoy, not printed) */
/* c2r-text: fn c2r_key_gate_leaks__lower( */
/* c2r-no-text: c2r_key_gate_shut */
/* c2r-no-text: c2r_key_gate_leaks__upper */
/* c2r-mutant: left-callers */
/* c2r-mutant: asm-key */
typedef _Bool bool;
#define inline_ static inline __attribute__((__always_inline__))
struct gate { int bars; int drops; };
struct gate upper = { 1, 0 }, lower = { 0, 7 };
/* the keeper's book lists each gate that is ever looked at */
inline_ bool gate_shut(const struct gate *const gate) {
  asm goto(".pushsection keeper, \"aw\"\n\t.balign 8\n\t.quad %c[gate]\n\t.popsection\n\tcbz %w[bars], %l[open]" : : [gate] "i" (gate), [bars] "r" (gate->bars) : : open);
  return 1;
open:
  return 0; }
inline_ bool gate_leaks(const struct gate *const gate) {
  asm goto(".pushsection keeper, \"aw\"\n\t.balign 8\n\t.quad %c[gate]\n\t.popsection\n\tcbnz %w[drops], %l[wet]" : : [gate] "i" (gate), [drops] "r" (gate->drops) : : wet);
  return 0;
wet:
  return 1; }
/* the boats of a day, the heaviest last; the water each takes with it */
int pass_convoy(int boats, int weight) {
  typedef int day[boats + 1];
  day hold;
  int water = gate_leaks(&upper);
  for (int b = 0; b <= boats; b++) hold[b] = weight + b * b;
  if (gate_shut(&upper)) for (int b = boats; b >= 0; b--) water += hold[b] % 5;
  return water; }
int night_watch(int rounds) { return gate_leaks(&lower) ? rounds * lower.drops : 0; }
