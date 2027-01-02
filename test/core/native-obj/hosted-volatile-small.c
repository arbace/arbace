/* Our own writing: hosted-volatile.c with small static functions in their callers, one with a volatile object of its own.
 * (placed: the first write is a zero of the frame's beginning, as crossed's, here to no volatile object's place)
 * nobj-with: --hosted --regs body --place-small=40
 * nobj-opts: -O2
 * nobj-volatile: plain w8 w8 r8 r8
 * nobj-volatile: unread w8 w8 r8
 * nobj-volatile: widths w1 w2 w4 w8 r1 r2 r4 r8
 * nobj-volatile: crossed w8 w4 w8 r4 r8 r4
 * nobj-volatile-ours: crossed w8 w8 w4 w8 r4 r8 r4
 * nobj-volatile: again w8 r8 w8 r8 r8 r8
 * nobj-volatile: looped w8 r8 w8 r8
 * nobj-volatile: through r4 w8 w4 r8 r8
 * nobj-volatile: shared w8 r8 w2 r8
 * nobj-volatile: placed w8 r8 w8 r8 w8 r8 w8 r8
 * nobj-volatile-ours: placed w8 w8 r8 w8 r8 w8 r8 w8 r8
 * nobj-mutant: frame-volatile
 */
#define SMALL
#include "hosted-volatile.c"
