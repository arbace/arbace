/* a64-retaddr.c's harness (doc/core/SPEC.md §15.69): `via` calls F with eight registers, N words of the stack and x8 as they are given, and leaves in `came`
   the address after its call, in `stood` its own x29. a64-retaddr.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned long word;
word came, stood;
word via(void *f, const word *regs, const word *stack, long n, void *x8);
__asm__(".text\n.balign 4\n.globl via\nvia:\n stp x29, x30, [sp, -16]!\n mov x29, sp\n adrp x9, stood\n str x29, [x9, :lo12:stood]\n mov x10, x0\n mov x11, x1\n mov x8, x4\n"
        " add x14, x3, 1\n and x14, x14, -2\n sub sp, sp, x14, lsl 3\n1: cbz x3, 2f\n sub x3, x3, 1\n ldr x15, [x2, x3, lsl 3]\n str x15, [sp, x3, lsl 3]\n b 1b\n"
        "2: adr x9, 3f\n adrp x15, came\n str x9, [x15, :lo12:came]\n ldp x0, x1, [x11]\n ldp x2, x3, [x11, 16]\n ldp x4, x5, [x11, 32]\n ldp x6, x7, [x11, 48]\n blr x10\n"
        "3: mov sp, x29\n ldp x29, x30, [sp], 16\n ret\n"
        ".globl stir\nstir:\n mov x0, 90\n mov x1, 91\n mov x2, 92\n mov x3, 93\n mov x4, 94\n mov x5, 95\n mov x6, 96\n mov x7, 97\n mov x8, 98\n mov x9, 99\n mov x16, 100\n mov x17, 101\n ret\n");
struct mark { word back, frame, above, stored; };
struct quad { long v[4]; };
int not_mine(void);
void *by_address(void);
#define EACH(X) X(at_x0) X(at_x1) X(at_x7) X(past_duo) X(past_trio) X(past_gap) X(past_blank) X(past_quad) X(through_x8) X(on_stack) X(on_stack1) X(on_stack2) X(pair_whole) \
  X(wide_even) X(by_two) X(calls_once) X(marked) X(sign_for) X(sign_far) X(taken_off)
#define DECLARE(n) extern char n[];
EACH(DECLARE)
static void say(const char *n, void *f, const word *r, const word *s, long k) { word w = via(f, r, s, k, 0); printf("%s: %s\n", n, w == came ? "the way back" : w ? "another" : "none"); }
/* what reads a record takes a signature off, where the unit's options have one put on (a64-retaddr-options.c) */
static word plain(word w) { register word lr __asm__("x30") = w; __asm__("hint 7" : "+r"(lr)); return lr; }
static void mark(const char *n, struct mark *m) {
  printf("%s: back %d, above %d, stored %d, below the caller %d\n", n, m->back == came, m->above == stood, plain(m->stored) == came, m->frame < stood && stood - m->frame < 400 && m->frame % 16 == 0);
}
#define SAY(f, k, s, ...) say(#f, f, (const word[8]){ __VA_ARGS__ }, (const word[]) s, k)
#define S(...) { __VA_ARGS__ }
int main(void) {
  struct quad q = { { 11, 12, 13, 14 } }, r; struct mark m; int j = 0;
  SAY(at_x0, 0, S(0), 0); SAY(at_x1, 0, S(0), 1); SAY(at_x7, 0, S(0), 1, 2, 3, 0, 5, 6, 10);
  SAY(past_duo, 0, S(0), 1, 2, 3); SAY(past_trio, 0, S(0), 1, 2, 3); SAY(past_gap, 0, S(0), 1, 77, 3, 4); SAY(past_blank, 0, S(0), 1); SAY(past_quad, 0, S(0), (word)&q, 2);
  via(through_x8, (const word[8]){ 1 }, 0, 0, &r); printf("through_x8: %ld %ld %ld, the way back %d\n", r.v[0], r.v[1], r.v[2], (word)r.v[3] == came);
  SAY(on_stack, 0, S(0), 1, 2, 3, 4, 5, 6, 7, 8); SAY(on_stack1, 1, S(9), 1, 2, 3, 4, 5, 6, 7, 8); SAY(on_stack2, 2, S(9, (word)&j), 1, 2, 3, 4, 5, 6, 7, 8); printf("stored %d\n", j);
  SAY(pair_whole, 3, S(8, 9, 10), 1, 2, 3, 4, 5, 6, 7, 78); SAY(wide_even, 4, S(9, 79, 11, 12), 1, 2, 3, 4, 5, 6, 7, 8);
  SAY(by_two, 0, S(0), 3); SAY(calls_once, 0, S(0), 0); printf("not mine %d\n", not_mine());
  say("by address", by_address(), (const word[8]){ 0 }, 0, 0); SAY(taken_off, 0, S(0), 0);
  via(marked, (const word[8]){ 1 }, 0, 0, &m); mark("marked", &m);
  via(sign_for, (const word[8]){ (word)&m }, 0, 0, 0); mark("sign_for", &m);
  via(sign_far, (const word[8]){ 1, 2, 3, 4, 5, 6, 7, (word)&m }, (const word[]){ 9 }, 1, 0); mark("sign_far", &m);
  return 0;
}
