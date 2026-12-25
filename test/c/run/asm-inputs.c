/* the inputs of an empty asm template, evaluated once each, in order (cgo-alias-1224): calls, increments, an assignment, a memory operand's place, beside
   a read-write operand, in a loop and in a branch. cgo printed nothing for them (0 0 4 ...). gcc 15.2's lines, -O0 and -O2 alike.
   Control asm-inputs (cgo_faults): the inputs in the asm alone, as cgo read them. */
#include <stdio.h>
static int calls, seq;
static int next (void) { return ++calls; }
static int g (int k) { seq = seq * 10 + k; return k; }
static void one (void) { __asm__ ("" : : "r" (next ())); }
static void two (void) { __asm__ volatile ("" : : "r" (next ()), "r" (calls *= 10)); }
static int inc (int k) { __asm__ ("" : : "r" (k++)); return k; }
static int order (int n) { __asm__ ("" : : "r" (g (1)), "r" (n), "r" (g (n) + g (3)), "i" (7)); return seq; }
static long walk (int *a) { int *p = a; __asm__ ("" : : "m" (*p++), "m" (*p++)); return p - a; }
static int both (int x) { __asm__ ("" : "+r" (x) : "r" (calls -= 5)); return x + calls; }
static int also (int x) { __asm__ ("" : "+r" (x) : "r" (next ()) : "memory"); return x + calls; }
struct s { int m; int a[3]; };
static int member (struct s *p, int i) { __asm__ ("" : : "r" (p->a[i++]), "m" (p->a[i++]), "g" (p->m = i)); return p->m * 10 + i; }
static int loop (int n) { int k = 0; for (int i = 0; i < n; i++) { __asm__ ("" : : "r" (k += i)); if (k > 5) __asm__ ("" : : "r" (k -= 5)); } return k; }
static int cond (int c) { int a = 1, b = 2; __asm__ ("" : : "r" (c ? a++ : (b++, b++))); return a * 10 + b; }
static int none (int c) { __asm__ ("" : : "r" (sizeof (c++)), "r" ((char) c), "r" (&c)); return c; }
int main (void) {
  int a[4] = { 1, 2, 3, 4 }; struct s s = { 0, { 1, 2, 3 } };
  one (); printf ("%d\n", calls);
  two (); printf ("%d\n", calls);
  printf ("%d\n", inc (4));
  printf ("%d\n", order (2));
  printf ("%ld\n", walk (a));
  printf ("%d %d\n", both (1), also (2));
  printf ("%d\n", member (&s, 0));
  printf ("%d\n", loop (6));
  printf ("%d %d %d\n", cond (0), cond (1), none (3));
  return 0;
}
