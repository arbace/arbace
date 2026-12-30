/* A block's static table of the functions that a call may go to, in .discard.addressable, which only keeps their symbols referenced (doc/core/SPEC.md
   §15.62), in a function's body, in a statement expression and in one that a condition may pass by: no walked section, so a function of it left to the C (C2R_LEAVE=1) costs no more than itself while the Rust holds others of
   its entries. Judged against gcc's object of this file (object-section-discard.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-printed: quiet loud both_ways */
/* c2r-mutant: discard-walked */
/* c2r-mutant-refused: its place in the section .discard.addressable after */
typedef int way(int);
extern way trap, other;
#define NAMED static void *ways[2] __attribute__((__section__(".discard.addressable"), __used__))
#define HERE ((unsigned long)__builtin_frame_address(1) != 0x1d1)
/* the lowest bit of A says which of the two */
int quiet(int a) { return 1 + ({ NAMED = { (void *)other, (void *)trap }; (a & 1 ? trap : other)(a / 2); }); }
int warned(int a) { NAMED = { (void *)trap, (void *)other }; way *go = a % 4 ? trap : other; return go(a) - HERE; }
int loud(int a) { return a > 5 ? ({ NAMED = { (void *)trap, (void *)trap }; int half = a / 2; trap(half) - half; }) : a; }
int both_ways(int a) { return warned(a) * 10 + quiet(a); }
