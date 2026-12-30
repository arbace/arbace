/* kernel-1226: -fms-extensions: a qualified or aligned type alone as a member: _Alignas counts, an attribute written there does not, the
   type's own alignment does (gcc 15.2). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stddef.h>
typedef struct named { short s; } named; typedef struct named wide __attribute__((aligned(16))); struct al { short s; } __attribute__((aligned(16)));
struct a { char c; const _Alignas(16) named; }; struct b { char c; _Alignas(16) struct named; }; struct d { char c; wide; }; struct e { char c; _Alignas(long double) named; };
struct f { char c; struct named __attribute__((aligned(16))); }; struct g { char c; const named __attribute__((aligned(16))); }; struct h { char c; __attribute__((packed)) named; };
struct i { char c; struct al; }; struct j { char c; const wide; }; struct k { char c; _Alignas(16) const struct named; }; struct l { char c; _Alignas(16) wide; };
struct m { char c; named const volatile; int z; }; struct n { char c; _Atomic named; }; struct o { char c; __attribute__((aligned(16))) named; };
#define P(x) printf ("%d ", (int) sizeof (struct x))
int main (void) { P(a); P(b); P(d); P(e); P(f); P(g); P(h); P(i); P(j); P(k); P(l); P(m); P(n); P(o); puts (""); return 0; }
