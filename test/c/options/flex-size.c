/* kernel-1226: which last arrays are flexible members (-fstrict-flex-arrays=N) changes none of gcc -O0's object sizes, ci's.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct four { int n; char a[4]; }; struct one { int n; char a[1]; }; struct open { int n; char a[]; }; struct first { char a[4]; int n; };
#define P(p) printf ("%d %d %d %d\n", (int) __builtin_object_size (p, 0), (int) __builtin_object_size (p, 1), (int) __builtin_object_size (p, 2), (int) __builtin_object_size (p, 3))
void through (struct four *t, struct one *o, struct open *f, struct first *m) { P (t->a); P (&t->a[1]); P (o->a); P (f->a); P (m->a); P (&t->n); }
int main (void) { struct four t; struct one o; struct first m; static struct open f; through (&t, &o, &f, &m); P (t.a); P (o.a); P (m.a); return 0; }
