/* Item 226's fix round (F8, the review's rv-c2rc-pair.c): a pair's TU (the module shape) with constructors and a destructor,
   its harness c2r-ctor-pair.main.c none: translate-pair's entries of the TU's (:cdtors). ci prints "main 23" and "down 23".
   Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
int level;
__attribute__ ((constructor (200))) static void up (void) { level = level * 10 + 2; }
__attribute__ ((constructor)) void up2 (void) { level = level * 10 + 3; }
__attribute__ ((destructor)) static void down (void) { printf ("down %d\n", level); }
int get (void) { return level; }
